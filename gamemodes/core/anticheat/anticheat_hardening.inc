/*
    Lapisan hardening anticheat:
    - Deteksi teleport / airbreak dengan budget jarak per state (anti lag-flood)
    - Deteksi speedhack on-foot (butuh streak agar tidak false-positive)
    - Deteksi rapid-fire (streak per senjata)
    - Skor kecurigaan bertingkat: warning -> kick
    - Log semua deteksi ke tabel anticheat_logs
    - Semua SetPlayerPos / SetVehiclePos dari script dianggap sah (immunity)

    Tidak ada anticheat server-side SA-MP yang 100% kebal bypass; modul ini
    menutup celah paling umum dan menyisakan audit trail untuk admin.
*/

#if defined _anticheat_hardening_included
	#endinput
#endif
#define _anticheat_hardening_included

// Didefinisikan di systems_natives.inc yang di-include setelah modul ini
forward Float:GetPlayerPacketLoss(playerid);

#define AC_HARD_SAMPLE_MS      500

// Budget jarak per detik + toleransi (meter) untuk deteksi teleport
#define AC_HARD_GRACE_H        12.0
#define AC_HARD_GRACE_V        15.0
#define AC_HARD_FOOT_H         40.0
#define AC_HARD_FOOT_V         90.0
#define AC_HARD_CAR_H          90.0
#define AC_HARD_BOAT_H         60.0
#define AC_HARD_PLANE_H       150.0

#define AC_HARD_SPEED_LIMIT    12.0
#define AC_HARD_SPEED_STREAK   3
#define AC_HARD_FIRE_STREAK    8

#define AC_POINT_MOVE          40
#define AC_POINT_SPEED         25
#define AC_POINT_FIRE          20
#define AC_SCORE_WARN          50
#define AC_SCORE_KICK         100
#define AC_IMMUNITY_SEC        3

new Float:ACHardX[MAX_PLAYERS];
new Float:ACHardY[MAX_PLAYERS];
new Float:ACHardZ[MAX_PLAYERS];
new ACHardTick[MAX_PLAYERS];
new ACHardScore[MAX_PLAYERS];
new bool:ACHardWarned[MAX_PLAYERS];
new ACHardSpeedStreak[MAX_PLAYERS];
new ACHardDecayTick[MAX_PLAYERS];
new ACHardAlertTick[MAX_PLAYERS];
new ACHardFireTick[MAX_PLAYERS];
new ACHardFireWeapon[MAX_PLAYERS];
new ACHardFireStreak[MAX_PLAYERS];
new ACHardLogTick[MAX_PLAYERS];

// Interval minimum antar tembakan (ms), 0 = tidak dicek
static const AC_FireMinMs[47] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	120, // 22 Colt 45
	120, // 23 Silenced
	250, // 24 Desert Eagle
	0,   // 25 Shotgun (multi-pellet, rawan false-positive)
	0,   // 26 Sawn-off
	0,   // 27 Combat Shotgun
	60,  // 28 Micro SMG
	70,  // 29 MP5
	80,  // 30 AK47
	80,  // 31 M4
	60,  // 32 Tec-9
	800, // 33 Rifle
	800, // 34 Sniper
	800, // 35 Rocket Launcher
	800, // 36 Heat Seeker
	25,  // 37 Flamethrower
	25,  // 38 Minigun
	1000,// 39 Satchel
	0,   // 40
	25,  // 41 Spraycan
	30,  // 42 Fire Extinguisher
	0,   // 43 Camera
	0,   // 44 Night Vision
	0,   // 45 Thermal
	0    // 46 Parachute
};

AC_EnsureLogTable()
{
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `anticheat_logs` (\
	`ID` int unsigned NOT NULL AUTO_INCREMENT,\
	`Player_ID` int NOT NULL DEFAULT 0,\
	`UCP` varchar(64) NOT NULL DEFAULT '',\
	`Char_Name` varchar(24) NOT NULL DEFAULT '',\
	`Type` varchar(32) NOT NULL DEFAULT '',\
	`Detail` varchar(160) NOT NULL DEFAULT '',\
	`Score` int NOT NULL DEFAULT 0,\
	`Created` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,\
	PRIMARY KEY (`ID`),\
	KEY `Player_ID` (`Player_ID`),\
	KEY `Created` (`Created`)\
	) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
	return 1;
}

AC_Log(playerid, const type[], const detail[])
{
	// batasi 1 baris log per detik per pemain agar tabel tidak banjir
	new tick = GetTickCount();
	if((tick - ACHardLogTick[playerid]) < 1000) return 0;
	ACHardLogTick[playerid] = tick;

	static query[512];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `anticheat_logs` (`Player_ID`, `UCP`, `Char_Name`, `Type`, `Detail`, `Score`) VALUES (%d, '%e', '%e', '%e', '%e', %d)",
		AccountData[playerid][pID], AccountData[playerid][pUCP], AccountData[playerid][pName], type, detail, ACHardScore[playerid]);
	mysql_pquery(g_SQL, query);
	return 1;
}

AC_HardResetPlayer(playerid)
{
	ACHardTick[playerid] = 0;
	ACHardScore[playerid] = 0;
	ACHardWarned[playerid] = false;
	ACHardSpeedStreak[playerid] = 0;
	ACHardDecayTick[playerid] = GetTickCount();
	ACHardAlertTick[playerid] = 0;
	ACHardFireTick[playerid] = 0;
	ACHardFireWeapon[playerid] = 0;
	ACHardFireStreak[playerid] = 0;
	ACHardLogTick[playerid] = 0;
	GetPlayerPos(playerid, ACHardX[playerid], ACHardY[playerid], ACHardZ[playerid]);
	return 1;
}

AC_HardSyncPos(playerid)
{
	GetPlayerPos(playerid, ACHardX[playerid], ACHardY[playerid], ACHardZ[playerid]);
	ACHardTick[playerid] = GetTickCount();
	return 1;
}

AC_AddScore(playerid, points, const type[], const detail[])
{
	if(!AC_Enabled() || !AccountData[playerid][IsLoggedIn])
		return 0;

	ACHardScore[playerid] += points;
	AC_Log(playerid, type, detail);

	new tick = GetTickCount();
	if(tick - ACHardAlertTick[playerid] >= 3000)
	{
		ACHardAlertTick[playerid] = tick;
		SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}%s (%s). "YELLOW"[Skor: %d/%d]", GetName(playerid), playerid, type, detail, ACHardScore[playerid], AC_SCORE_KICK);
	}

	if(ACHardScore[playerid] >= AC_SCORE_KICK)
	{
		SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}ditendang karena terdeteksi %s. "YELLOW"[Skor: %d]", GetName(playerid), playerid, type, ACHardScore[playerid]);
		SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena terdeteksi pelanggaran anticheat (skor %d).", ACHardScore[playerid]);
		return KickEx(playerid);
	}

	if(!ACHardWarned[playerid] && ACHardScore[playerid] >= AC_SCORE_WARN)
	{
		ACHardWarned[playerid] = true;
		SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Peringatan: terdeteksi %s. Hentikan atau Anda akan ditendang.", type);
	}
	return 1;
}

ptask AC_HardMovement[AC_HARD_SAMPLE_MS](playerid)
{
	if(!AC_Enabled())
		return 1;

	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
		return 1;

	new pstate = GetPlayerState(playerid);

	if(pstate == PLAYER_STATE_NONE || pstate == PLAYER_STATE_SPECTATING || pstate == PLAYER_STATE_WASTED)
		return 1;

	if(AccountData[playerid][pTortured] || AccountData[playerid][pInEvent])
		return 1;

	// admin dengan akses witch dianggap terpercaya
	if(AccountData[playerid][pAdmin] >= 1 && AccountData[playerid][pWitch])
		return 1;

	new tick = GetTickCount();

	if(ACHardTick[playerid] == 0)
	{
		ACHardDecayTick[playerid] = tick;
		AC_HardSyncPos(playerid);
		return 1;
	}

	// skor menurun perlahan agar pemain yang pernah melanggar tidak dihukum selamanya
	if(ACHardScore[playerid] > 0 && (tick - ACHardDecayTick[playerid]) >= 5000)
	{
		ACHardDecayTick[playerid] = tick;

		if(ACHardScore[playerid] >= 2) ACHardScore[playerid] -= 2;
		else ACHardScore[playerid] = 0;

		if(ACHardScore[playerid] < AC_SCORE_WARN) ACHardWarned[playerid] = false;
	}

	new elapsed = tick - ACHardTick[playerid];

	if(elapsed < 350)
		return 1;

	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);

	new Float:dx = floatabs(x - ACHardX[playerid]);
	new Float:dy = floatabs(y - ACHardY[playerid]);
	new Float:dz = floatabs(z - ACHardZ[playerid]);
	new Float:horiz = floatsqroot((dx * dx) + (dy * dy));
	new Float:secs = float(elapsed) / 1000.0;

	new bool:inVeh = bool:IsPlayerInAnyVehicle(playerid);
	new Float:maxh, Float:maxv;

	if(inVeh)
	{
		new vid = GetPlayerVehicleID(playerid);

		if(IsAPlane(vid) || IsAHelicopter(vid)) maxh = AC_HARD_PLANE_H;
		else if(IsABoat(vid)) maxh = AC_HARD_BOAT_H;
		else maxh = AC_HARD_CAR_H;

		maxv = maxh;
	}
	else
	{
		maxh = AC_HARD_FOOT_H;
		maxv = AC_HARD_FOOT_V;
	}

	new bool:immune = bool:(gettime() < Anticheat[playerid][acImmunity]);

	// pemain yang terlempar dari kendaraan cepat ikut bergerak cepat; jangan dianggap teleport
	new bool:fastAir = false;
	if(!inVeh && GetPlayerSpeed(playerid) > 90) fastAir = true;

	if(!immune)
	{
		if(!fastAir && (horiz > (maxh * secs) + AC_HARD_GRACE_H || dz > (maxv * secs) + AC_HARD_GRACE_V))
		{
			static detail[128];
			format(detail, sizeof(detail), "Pindah %.0fm (H %.0f / V %.0f) dalam %dms", floatsqroot((horiz * horiz) + (dz * dz)), horiz, dz, elapsed);
			AC_AddScore(playerid, AC_POINT_MOVE, "TeleportHack", detail);
			ACHardSpeedStreak[playerid] = 0;
		}
		else if(!inVeh && !fastAir)
		{
			// speedhack: kecepatan horizontal tinggi sambil tetap menapak
			new Float:speed = horiz / secs;

			if(speed > AC_HARD_SPEED_LIMIT && dz < 0.6)
			{
				ACHardSpeedStreak[playerid]++;

				if(ACHardSpeedStreak[playerid] >= AC_HARD_SPEED_STREAK)
				{
					ACHardSpeedStreak[playerid] = 0;

					static detail2[96];
					format(detail2, sizeof(detail2), "Kecepatan %.1f m/s (batas %.1f)", speed, AC_HARD_SPEED_LIMIT);
					AC_AddScore(playerid, AC_POINT_SPEED, "SpeedHack", detail2);
				}
			}
			else ACHardSpeedStreak[playerid] = 0;
		}
	}

	AC_HardSyncPos(playerid);
	return 1;
}

hook OnPlayerWeaponShot(playerid, weaponid, hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	if(!AC_Enabled() || weaponid < 22 || weaponid > 46)
		return 1;

	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
		return 1;

	if(AccountData[playerid][pInEvent] || AccountData[playerid][pTaser] || AccountData[playerid][pUseBeanbag])
		return 1;

	if(AccountData[playerid][pAdmin] >= 1 && AccountData[playerid][pWitch])
		return 1;

	// paket yang tertunda bisa membuat tembakan tampak beruntun
	if(GetPlayerPing(playerid) > 250 || GetPlayerPacketLoss(playerid) > 3.0)
		return 1;

	new minms = AC_FireMinMs[weaponid];

	if(minms <= 0)
		return 1;

	new tick = GetTickCount();

	if(ACHardFireWeapon[playerid] == weaponid && ACHardFireTick[playerid] != 0)
	{
		new diff = tick - ACHardFireTick[playerid];

		if(diff >= 0 && diff < minms)
		{
			ACHardFireStreak[playerid]++;

			if(ACHardFireStreak[playerid] >= AC_HARD_FIRE_STREAK)
			{
				ACHardFireStreak[playerid] = 0;

				static detail[96];
				format(detail, sizeof(detail), "%s: %dms (min %dms)", ReturnWeaponName(weaponid), diff, minms);
				AC_AddScore(playerid, AC_POINT_FIRE, "RapidFire", detail);
			}
		}
		else ACHardFireStreak[playerid] = 0;
	}
	else ACHardFireStreak[playerid] = 0;

	ACHardFireWeapon[playerid] = weaponid;
	ACHardFireTick[playerid] = tick;
	return 1;
}

hook OnPlayerConnect(playerid)
{
	AC_HardResetPlayer(playerid);
	return 1;
}

hook OnPlayerSpawn(playerid)
{
	AC_HardSyncPos(playerid);
	return 1;
}

YCMD:acscores(playerid, params[], help)
{
	#pragma unused help
	#pragma unused params

	if(AccountData[playerid][pAdmin] < 1)
		return SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda tidak memiliki wewenang untuk perintah tersebut!");

	new count;

	foreach(new i : Player)
	{
		if(!AccountData[i][IsLoggedIn] || ACHardScore[i] <= 0) continue;

		SendClientMessageEx(playerid, Y_RED, "[AntiCheat] %s(%i) {DBD7D2}skor kecurigaan: "YELLOW"%d/%d", GetName(i), i, ACHardScore[i], AC_SCORE_KICK);
		count++;
	}

	if(!count)
		SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Tidak ada pemain dengan skor kecurigaan.");

	return 1;
}

// Semua teleport yang dilakukan script dianggap sah.
forward AC_SetPlayerPos(playerid, Float:x, Float:y, Float:z);
public AC_SetPlayerPos(playerid, Float:x, Float:y, Float:z)
{
	Anticheat[playerid][acImmunity] = gettime() + AC_IMMUNITY_SEC;

	new ret = SetPlayerPos(playerid, x, y, z);
	AC_HardSyncPos(playerid);
	return ret;
}
#define SetPlayerPos AC_SetPlayerPos

forward AC_SetVehiclePos(vehicleid, Float:x, Float:y, Float:z);
public AC_SetVehiclePos(vehicleid, Float:x, Float:y, Float:z)
{
	foreach(new i : Player)
	{
		if(IsPlayerInVehicle(i, vehicleid))
			Anticheat[i][acImmunity] = gettime() + AC_IMMUNITY_SEC;
	}

#if defined _ALS_SetVehiclePos
	return EVF_SetVehiclePos(vehicleid, x, y, z);
#else
	return SetVehiclePos(vehicleid, x, y, z);
#endif
}

#if defined _ALS_SetVehiclePos
	#undef SetVehiclePos
#endif
#define SetVehiclePos AC_SetVehiclePos
