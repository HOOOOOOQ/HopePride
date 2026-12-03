// ============================================================
//  Dynamic Billiards (port dari DynamicBilliard by HydraX)
//  Catatan: file ini di-include SETELAH systems_billiard.inc,
//  jadi <physics>, YSI, dan helper stok billiard bisa dipakai.
//  Bola dibuat hanya saat meja dipakai agar aman terhadap
//  limit objek native dan tidak muncul di world lain.
// ============================================================

#define BT_MAX_TABLES       (32)
#define BT_BALL_COUNT       (16)
#define BT_TABLE_HEIGHT     (1.0)
#define BT_POCKET_RADIUS    (0.10)
#define BT_PLAY_RANGE       (3.0)

enum e_BT_TABLE
{
	bool:BT_EXISTS,
	BT_DBID,
	BT_BALLS[BT_BALL_COUNT],
	BT_WALLS[4],
	BT_INTERIOR,
	BT_WORLD,
	bool:BT_USED,
	bool:BT_SPAWNED,
	BT_P1,
	BT_P2,
	BT_LAST,
	Float:BT_X,
	Float:BT_Y,
	Float:BT_Z
};

new BT_Table[BT_MAX_TABLES][e_BT_TABLE];
new STREAMER_TAG_OBJECT:BT_TableObject[BT_MAX_TABLES];
new STREAMER_TAG_3D_TEXT_LABEL:BT_TableLabel[BT_MAX_TABLES];
new STREAMER_TAG_OBJECT:BT_CueObject[MAX_PLAYERS];

new bool:BT_Playing[MAX_PLAYERS];
new BT_PlayerTable[MAX_PLAYERS] = {-1, ...};
new bool:BT_Aiming[MAX_PLAYERS];
new bool:BT_Charging[MAX_PLAYERS];
new BT_AimTimerId[MAX_PLAYERS] = {-1, ...};
new Float:BT_AimAngle[MAX_PLAYERS][2];
new Float:BT_Power[MAX_PLAYERS];
new BT_PowerDir[MAX_PLAYERS];
new BT_AimerOfTable[BT_MAX_TABLES] = {-1, ...};
new BT_EditingTable[MAX_PLAYERS] = {-1, ...};
new PlayerText:BT_TD[MAX_PLAYERS][4];
new bool:BT_TDReady[MAX_PLAYERS];

new const BT_BallModels[BT_BALL_COUNT] =
{
	3003, 3002, 3100, 3101, 3102, 3103, 3104, 3105,
	3106, 2995, 2996, 2997, 2998, 2999, 3000, 3001
};

new const Float:BT_BallOX[BT_BALL_COUNT] =
{
	0.500, -0.300, -0.525, -0.375, -0.600, -0.525, -0.600, -0.450,
	-0.450, -0.375, -0.450, -0.525, -0.600, -0.600, -0.600, -0.525
};

new const Float:BT_BallOY[BT_BALL_COUNT] =
{
	0.000, 0.000, -0.040, 0.044, 0.079, 0.118, -0.157, -0.079,
	0.000, -0.044, 0.079, -0.118, -0.079, 0.000, 0.157, 0.040
};

forward BT_AimTimer(playerid);
forward BT_OnTableCheck();
forward BT_OnTablesLoaded();
forward BT_OnTableCreated(slot);

// ============================================================
//  LOAD / DATABASE
// ============================================================

BilliardDynamic_Load()
{
	mysql_tquery(g_SQL, "CREATE TABLE IF NOT EXISTS `billiard_tables` (`id` INT(11) NOT NULL AUTO_INCREMENT, `posx` FLOAT NOT NULL DEFAULT 0, `posy` FLOAT NOT NULL DEFAULT 0, `posz` FLOAT NOT NULL DEFAULT 0, `interior` INT(11) NOT NULL DEFAULT 0, `world` INT(11) NOT NULL DEFAULT 0, PRIMARY KEY (`id`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4", "BT_OnTableCheck", "");
	return 1;
}

public BT_OnTableCheck()
{
	mysql_tquery(g_SQL, "SELECT `id`, `posx`, `posy`, `posz`, `interior`, `world` FROM `billiard_tables` ORDER BY `id` ASC", "BT_OnTablesLoaded", "");
	return 1;
}

public BT_OnTablesLoaded()
{
	new rows = cache_num_rows();

	for(new i, slot; i < rows && slot < BT_MAX_TABLES; i++)
	{
		new id, interior, world;
		new Float:x, Float:y, Float:z;

		if(!cache_get_value_name_int(i, "id", id)) continue;
		if(!cache_get_value_name_float(i, "posx", x)) continue;
		if(!cache_get_value_name_float(i, "posy", y)) continue;
		if(!cache_get_value_name_float(i, "posz", z)) continue;

		cache_get_value_name_int(i, "interior", interior);
		cache_get_value_name_int(i, "world", world);

		BT_ResetTableState(slot);
		BT_Table[slot][BT_EXISTS] = true;
		BT_Table[slot][BT_DBID] = id;
		BT_Table[slot][BT_X] = x;
		BT_Table[slot][BT_Y] = y;
		BT_Table[slot][BT_Z] = z;
		BT_Table[slot][BT_INTERIOR] = interior;
		BT_Table[slot][BT_WORLD] = world;
		BT_CreateTableObject(slot);
		BT_CreateWalls(slot);
		slot++;
	}

	printf("[Billiard] %d meja dimuat.", rows);
	return 1;
}

public BT_OnTableCreated(slot)
{
	if(slot < 0 || slot >= BT_MAX_TABLES) return 1;
	if(!BT_Table[slot][BT_EXISTS]) return 1;
	BT_Table[slot][BT_DBID] = cache_insert_id();
	return 1;
}

// ============================================================
//  TABLE
// ============================================================

stock BT_ResetTableState(btid)
{
	BT_Table[btid][BT_DBID] = 0;
	BT_Table[btid][BT_EXISTS] = false;
	BT_Table[btid][BT_USED] = false;
	BT_Table[btid][BT_SPAWNED] = false;
	BT_Table[btid][BT_P1] = -1;
	BT_Table[btid][BT_P2] = -1;
	BT_Table[btid][BT_LAST] = -1;
	BT_Table[btid][BT_INTERIOR] = 0;
	BT_Table[btid][BT_WORLD] = 0;
	BT_Table[btid][BT_X] = 0.0;
	BT_Table[btid][BT_Y] = 0.0;
	BT_Table[btid][BT_Z] = 0.0;
	for(new i; i < BT_BALL_COUNT; i++) BT_Table[btid][BT_BALLS][i] = INVALID_OBJECT_ID;
	for(new i; i < 4; i++) BT_Table[btid][BT_WALLS][i] = -1;

	if(IsValidDynamic3DTextLabel(BT_TableLabel[btid]))
		DestroyDynamic3DTextLabel(BT_TableLabel[btid]);
	BT_TableLabel[btid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
	return 1;
}

stock BT_FindFreeSlot()
{
	for(new i; i < BT_MAX_TABLES; i++)
		if(!BT_Table[i][BT_EXISTS]) return i;
	return -1;
}

stock BT_CreateTableLabel(btid)
{
	if(IsValidDynamic3DTextLabel(BT_TableLabel[btid]))
		DestroyDynamic3DTextLabel(BT_TableLabel[btid]);

	static text[176];
	format(text, sizeof(text), "{00C0FF}Billiard{FFFFFF}\n/playpool solo {808080}- main sendiri\n/playpool multiplayer [id] {808080}- berdua");

	BT_TableLabel[btid] = CreateDynamic3DTextLabel(text, 0xFFFFFFFF,
		BT_Table[btid][BT_X], BT_Table[btid][BT_Y], BT_Table[btid][BT_Z] + 0.55,
		8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0,
		BT_Table[btid][BT_WORLD], BT_Table[btid][BT_INTERIOR], -1, 15.0, -1, 0);
	return 1;
}

stock BT_CreateTableObject(btid)
{
	if(IsValidDynamicObject(BT_TableObject[btid]))
		DestroyDynamicObject(BT_TableObject[btid]);

	BT_TableObject[btid] = CreateDynamicObject(2964, BT_Table[btid][BT_X], BT_Table[btid][BT_Y], BT_Table[btid][BT_Z] - BT_TABLE_HEIGHT, 0.0, 0.0, 0.0, BT_Table[btid][BT_WORLD], BT_Table[btid][BT_INTERIOR]);
	BT_CreateTableLabel(btid);
	return 1;
}

stock BT_CreateWalls(btid)
{
	new Float:x = BT_Table[btid][BT_X];
	new Float:y = BT_Table[btid][BT_Y];

	BT_Table[btid][BT_WALLS][0] = PHY_CreateWall(x - 1.000, y - 0.500, x - 1.000, y + 0.500, 0.6, FLOAT_NEG_INFINITY);
	BT_Table[btid][BT_WALLS][1] = PHY_CreateWall(x - 1.000, y + 0.500, x + 1.000, y + 0.500, 0.6, FLOAT_NEG_INFINITY);
	BT_Table[btid][BT_WALLS][2] = PHY_CreateWall(x + 1.000, y + 0.500, x + 1.000, y - 0.500, 0.6, FLOAT_NEG_INFINITY);
	BT_Table[btid][BT_WALLS][3] = PHY_CreateWall(x + 1.000, y - 0.500, x - 1.000, y - 0.500, 0.6, FLOAT_NEG_INFINITY);
	return 1;
}

stock BT_DestroyTableWalls(btid)
{
	for(new i; i < 4; i++)
	{
		if(BT_Table[btid][BT_WALLS][i] >= 0)
			PHY_DestroyWall(BT_Table[btid][BT_WALLS][i]);
		BT_Table[btid][BT_WALLS][i] = -1;
	}
	return 1;
}

stock BT_GetNearestTable(playerid, Float:range)
{
	new best = -1;
	new Float:bestdist = range;
	new Float:px, Float:py, Float:pz;

	GetPlayerPos(playerid, px, py, pz);
	for(new i; i < BT_MAX_TABLES; i++)
	{
		if(!BT_Table[i][BT_EXISTS]) continue;
		if(BT_Table[i][BT_WORLD] != GetPlayerVirtualWorld(playerid)) continue;
		if(BT_Table[i][BT_INTERIOR] != GetPlayerInterior(playerid)) continue;

		new Float:dist = GetPointDistanceToPoint(px, py, BT_Table[i][BT_X], BT_Table[i][BT_Y]);
		if(dist <= bestdist)
		{
			bestdist = dist;
			best = i;
		}
	}
	return best;
}

// ============================================================
//  BALLS
// ============================================================

stock BT_SpawnBalls(btid)
{
	if(BT_Table[btid][BT_SPAWNED]) return 1;

	new Float:bz = BT_Table[btid][BT_Z] - 0.045;

	for(new i; i < BT_BALL_COUNT; i++)
	{
		new obj = CreateObject(BT_BallModels[i], BT_Table[btid][BT_X] + BT_BallOX[i], BT_Table[btid][BT_Y] + BT_BallOY[i], bz, 0.0, 0.0, 0.0);
		BT_Table[btid][BT_BALLS][i] = obj;

		if(IsValidObject(obj))
		{
			PHY_InitObject(obj, 3003, _, _, PHY_MODE_2D);
			PHY_SetObjectFriction(obj, 0.08);
			PHY_RollObject(obj);
			PHY_SetObjectWorld(obj, BT_Table[btid][BT_WORLD]);
		}
	}
	BT_Table[btid][BT_SPAWNED] = true;
	return 1;
}

stock BT_DestroyBalls(btid)
{
	if(!BT_Table[btid][BT_SPAWNED]) return 1;

	for(new i; i < BT_BALL_COUNT; i++)
	{
		if(IsValidObject(BT_Table[btid][BT_BALLS][i]))
		{
			PHY_DeleteObject(BT_Table[btid][BT_BALLS][i]);
			DestroyObject(BT_Table[btid][BT_BALLS][i]);
		}
		BT_Table[btid][BT_BALLS][i] = INVALID_OBJECT_ID;
	}
	BT_Table[btid][BT_SPAWNED] = false;
	return 1;
}

stock BT_InitBallObject(btid, obj)
{
	if(!IsValidObject(obj)) return 0;
	PHY_InitObject(obj, 3003, _, _, PHY_MODE_2D);
	PHY_SetObjectFriction(obj, 0.08);
	PHY_RollObject(obj);
	PHY_SetObjectWorld(obj, BT_Table[btid][BT_WORLD]);
	return 1;
}

stock BT_RespawnCue(btid)
{
	new old = BT_Table[btid][BT_BALLS][0];
	if(IsValidObject(old))
	{
		PHY_DeleteObject(old);
		DestroyObject(old);
	}

	new Float:bz = BT_Table[btid][BT_Z] - 0.045;
	new obj = CreateObject(3003, BT_Table[btid][BT_X] + 0.500, BT_Table[btid][BT_Y], bz, 0.0, 0.0, 0.0);
	BT_Table[btid][BT_BALLS][0] = obj;
	BT_InitBallObject(btid, obj);
	return 1;
}

stock BT_CountBalls(btid)
{
	new count;
	for(new i; i < BT_BALL_COUNT; i++)
		if(IsValidObject(BT_Table[btid][BT_BALLS][i])) count++;
	return count;
}

stock BT_PointInSphere(Float:x, Float:y, Float:z, Float:cx, Float:cy, Float:cz, Float:radius)
{
	new Float:dx = x - cx;
	new Float:dy = y - cy;
	new Float:dz = z - cz;
	return (dx * dx + dy * dy + dz * dz) < (radius * radius);
}

stock BT_IsInPocket(btid, objectid)
{
	new Float:x, Float:y, Float:z;
	GetObjectPos(objectid, x, y, z);

	new Float:cx = BT_Table[btid][BT_X];
	new Float:cy = BT_Table[btid][BT_Y];
	new Float:cz = BT_Table[btid][BT_Z] - 0.045;

	if(BT_PointInSphere(x, y, z, cx + 0.955, cy + 0.510, cz, BT_POCKET_RADIUS)) return 1;
	if(BT_PointInSphere(x, y, z, cx + 0.955, cy - 0.510, cz, BT_POCKET_RADIUS)) return 1;
	if(BT_PointInSphere(x, y, z, cx + 0.000, cy + 0.550, cz, BT_POCKET_RADIUS)) return 1;
	if(BT_PointInSphere(x, y, z, cx + 0.000, cy - 0.550, cz, BT_POCKET_RADIUS)) return 1;
	if(BT_PointInSphere(x, y, z, cx - 0.955, cy + 0.510, cz, BT_POCKET_RADIUS)) return 1;
	if(BT_PointInSphere(x, y, z, cx - 0.955, cy - 0.510, cz, BT_POCKET_RADIUS)) return 1;

	return 0;
}

stock BT_PocketBall(btid, index)
{
	new obj = BT_Table[btid][BT_BALLS][index];
	new playerid = BT_Table[btid][BT_LAST];

	BT_PlaySound(btid, 31803 + random(3));

	if(index == 0)
	{
		BT_RespawnCue(btid);
		BT_SendTable(btid, "Bola putih masuk lubang dan dikembalikan ke posisi awal.");
		return 1;
	}

	if(IsValidObject(obj))
	{
		PHY_DeleteObject(obj);
		DestroyObject(obj);
	}
	BT_Table[btid][BT_BALLS][index] = INVALID_OBJECT_ID;

	new string[144];
	if(playerid != -1 && IsPlayerConnected(playerid))
		format(string, sizeof(string), "%s memasukkan bola nomor %d.", GetName(playerid), index);
	else
		format(string, sizeof(string), "Bola nomor %d masuk lubang.", index);
	BT_SendTable(btid, string);

	if(BT_CountBalls(btid) <= 1)
		BT_SendTable(btid, "Semua bola habis. Gunakan /leavepooltable lalu /playpool untuk mengulang.");

	return 1;
}

// ============================================================
//  PLAYER / GAME
// ============================================================

stock BT_SendTable(btid, const message[])
{
	foreach(new i : Player)
	{
		if(BT_Playing[i] && BT_PlayerTable[i] == btid)
			SendClientMessage(i, COL_ORANGE, message);
	}
	return 1;
}

stock BT_PlaySound(btid, soundid)
{
	foreach(new i : Player)
	{
		if(BT_Playing[i] && BT_PlayerTable[i] == btid)
			PlayerPlaySound(i, soundid, 0.0, 0.0, 0.0);
	}
	return 1;
}

stock BT_JoinSolo(playerid)
{
	if(BT_Playing[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah bermain billiard."), 0;
	if(PlayingPool[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang bermain billiard di bar."), 0;

	new btid = BT_GetNearestTable(playerid, BT_PLAY_RANGE);
	if(btid == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada meja billiard di dekat Anda."), 0;
	if(BT_Table[btid][BT_USED])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Meja billiard ini sedang dipakai."), 0;

	BT_Table[btid][BT_USED] = true;
	BT_Table[btid][BT_P1] = playerid;
	BT_Table[btid][BT_P2] = -1;
	BT_Table[btid][BT_LAST] = -1;

	BT_Playing[playerid] = true;
	BT_PlayerTable[playerid] = btid;

	GivePlayerWeaponEx(playerid, 7, 1, WEAPON_TYPE_PLAYER);
	SetPlayerArmedWeapon(playerid, 7);
	BT_SpawnBalls(btid);
	PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);

	ShowTDN(playerid, NOTIFICATION_INFO, "Mode solo dimulai.");
	SendClientMessage(playerid, COL_ORANGE, "Dekati bola putih, tekan tombol handbrake untuk membidik.");
	SendClientMessage(playerid, COL_ORANGE, "Tahan tombol tembak untuk mengatur power, lepas untuk memukul. /leavepooltable untuk keluar.");
	return 1;
}

stock BT_JoinMulti(playerid, targetid)
{
	if(targetid == playerid || !IsPlayerConnected(targetid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak tersedia."), 0;
	if(BT_Playing[playerid] || BT_Playing[targetid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Salah satu pemain sudah bermain billiard."), 0;
	if(PlayingPool[playerid] || PlayingPool[targetid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Salah satu pemain sedang bermain billiard di bar."), 0;

	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	if(GetPlayerDistanceFromPoint(targetid, x, y, z) > 5.0)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut terlalu jauh."), 0;

	new btid = BT_GetNearestTable(playerid, BT_PLAY_RANGE);
	if(btid == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada meja billiard di dekat Anda."), 0;
	if(BT_Table[btid][BT_USED])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Meja billiard ini sedang dipakai."), 0;

	BT_Table[btid][BT_USED] = true;
	BT_Table[btid][BT_P1] = playerid;
	BT_Table[btid][BT_P2] = targetid;
	BT_Table[btid][BT_LAST] = -1;

	BT_Playing[playerid] = true;
	BT_Playing[targetid] = true;
	BT_PlayerTable[playerid] = btid;
	BT_PlayerTable[targetid] = btid;

	GivePlayerWeaponEx(playerid, 7, 1, WEAPON_TYPE_PLAYER);
	GivePlayerWeaponEx(targetid, 7, 1, WEAPON_TYPE_PLAYER);
	SetPlayerArmedWeapon(playerid, 7);
	SetPlayerArmedWeapon(targetid, 7);
	BT_SpawnBalls(btid);
	PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
	PlayerPlaySound(targetid, 1085, 0.0, 0.0, 0.0);

	ShowTDN(playerid, NOTIFICATION_INFO, "Mode multiplayer dimulai.");
	ShowTDN(targetid, NOTIFICATION_INFO, "Anda diajak bermain billiard oleh pemain lain.");
	SendClientMessage(playerid, COL_ORANGE, "Dekati bola putih, tekan tombol handbrake untuk membidik.");
	SendClientMessage(targetid, COL_ORANGE, "Dekati bola putih, tekan tombol handbrake untuk membidik.");
	return 1;
}

stock BT_LeaveTable(playerid, bool:notify)
{
	new btid = BT_PlayerTable[playerid];

	if(btid < 0 || btid >= BT_MAX_TABLES || !BT_Table[btid][BT_EXISTS])
	{
		BT_Playing[playerid] = false;
		BT_PlayerTable[playerid] = -1;
		return 0;
	}

	if(BT_Aiming[playerid]) BT_StopAim(playerid, false);

	new other = (BT_Table[btid][BT_P1] == playerid) ? BT_Table[btid][BT_P2] : BT_Table[btid][BT_P1];

	BT_Playing[playerid] = false;
	BT_PlayerTable[playerid] = -1;

	if(IsPlayerConnected(playerid))
	{
		SetPlayerArmedWeapon(playerid, 0);
		ResetWeapon(playerid, 7);
	}

	BT_Table[btid][BT_USED] = false;
	BT_Table[btid][BT_P1] = -1;
	BT_Table[btid][BT_P2] = -1;
	BT_Table[btid][BT_LAST] = -1;
	BT_DestroyBalls(btid);

	if(other != -1 && other != playerid && IsPlayerConnected(other))
	{
		if(BT_Aiming[other]) BT_StopAim(other, false);
		BT_Playing[other] = false;
		BT_PlayerTable[other] = -1;
		SetPlayerArmedWeapon(other, 0);
		ResetWeapon(other, 7);
		ShowTDN(other, NOTIFICATION_INFO, "Pemain lain keluar, permainan billiard dihentikan.");
	}

	if(notify)
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda keluar dari permainan billiard.");
	return 1;
}

stock BT_ForceLeaveTable(btid)
{
	new p1 = BT_Table[btid][BT_P1];
	new p2 = BT_Table[btid][BT_P2];

	if(p1 != -1 && IsPlayerConnected(p1) && BT_PlayerTable[p1] == btid)
		BT_LeaveTable(p1, false);
	if(p2 != -1 && IsPlayerConnected(p2) && BT_PlayerTable[p2] == btid)
		BT_LeaveTable(p2, false);
	return 1;
}

stock BT_SaveTablePos(btid)
{
	if(BT_Table[btid][BT_DBID] <= 0) return 0;

	static query[224];
	mysql_format(g_SQL, query, sizeof(query),
		"UPDATE `billiard_tables` SET `posx` = %f, `posy` = %f, `posz` = %f, `interior` = %d, `world` = %d WHERE `id` = %d",
		BT_Table[btid][BT_X], BT_Table[btid][BT_Y], BT_Table[btid][BT_Z],
		BT_Table[btid][BT_INTERIOR], BT_Table[btid][BT_WORLD], BT_Table[btid][BT_DBID]);
	mysql_pquery(g_SQL, query);
	return 1;
}

// Geser tinggi permukaan meja (cm). Dinding physics bersifat 2D jadi tidak perlu dibuat ulang.
stock BT_LiftTable(btid, Float:cm)
{
	if(btid < 0 || btid >= BT_MAX_TABLES || !BT_Table[btid][BT_EXISTS]) return 0;

	BT_ForceLeaveTable(btid);
	BT_DestroyBalls(btid);

	BT_Table[btid][BT_Z] += cm / 100.0;

	if(IsValidDynamicObject(BT_TableObject[btid]))
		SetDynamicObjectPos(BT_TableObject[btid], BT_Table[btid][BT_X], BT_Table[btid][BT_Y], BT_Table[btid][BT_Z] - BT_TABLE_HEIGHT);

	BT_CreateTableLabel(btid);
	BT_SaveTablePos(btid);
	return 1;
}

stock BT_EnsureTD(playerid)
{
	if(BT_TDReady[playerid]) return 1;

	BT_TD[playerid][0] = CreatePlayerTextDraw(playerid, 505.000000, 260.000000, "~n~~n~");
	PlayerTextDrawBackgroundColor(playerid, BT_TD[playerid][0], 255);
	PlayerTextDrawFont(playerid, BT_TD[playerid][0], 1);
	PlayerTextDrawLetterSize(playerid, BT_TD[playerid][0], 0.500000, 0.439999);
	PlayerTextDrawColor(playerid, BT_TD[playerid][0], -1);
	PlayerTextDrawSetOutline(playerid, BT_TD[playerid][0], 0);
	PlayerTextDrawSetProportional(playerid, BT_TD[playerid][0], 1);
	PlayerTextDrawSetShadow(playerid, BT_TD[playerid][0], 1);
	PlayerTextDrawUseBox(playerid, BT_TD[playerid][0], 1);
	PlayerTextDrawBoxColor(playerid, BT_TD[playerid][0], 255);
	PlayerTextDrawTextSize(playerid, BT_TD[playerid][0], 569.000000, -10.000000);

	BT_TD[playerid][1] = CreatePlayerTextDraw(playerid, 506.000000, 261.000000, "~n~~n~");
	PlayerTextDrawBackgroundColor(playerid, BT_TD[playerid][1], 255);
	PlayerTextDrawFont(playerid, BT_TD[playerid][1], 1);
	PlayerTextDrawLetterSize(playerid, BT_TD[playerid][1], 0.500000, 0.300000);
	PlayerTextDrawColor(playerid, BT_TD[playerid][1], -1);
	PlayerTextDrawSetOutline(playerid, BT_TD[playerid][1], 0);
	PlayerTextDrawSetProportional(playerid, BT_TD[playerid][1], 1);
	PlayerTextDrawSetShadow(playerid, BT_TD[playerid][1], 1);
	PlayerTextDrawUseBox(playerid, BT_TD[playerid][1], 1);
	PlayerTextDrawBoxColor(playerid, BT_TD[playerid][1], 911303167);
	PlayerTextDrawTextSize(playerid, BT_TD[playerid][1], 568.000000, 0.000000);

	BT_TD[playerid][2] = CreatePlayerTextDraw(playerid, 506.000000, 261.000000, "~n~~n~");
	PlayerTextDrawBackgroundColor(playerid, BT_TD[playerid][2], 255);
	PlayerTextDrawFont(playerid, BT_TD[playerid][2], 1);
	PlayerTextDrawLetterSize(playerid, BT_TD[playerid][2], 0.500000, 0.300000);
	PlayerTextDrawColor(playerid, BT_TD[playerid][2], -1);
	PlayerTextDrawSetOutline(playerid, BT_TD[playerid][2], 0);
	PlayerTextDrawSetProportional(playerid, BT_TD[playerid][2], 1);
	PlayerTextDrawSetShadow(playerid, BT_TD[playerid][2], 1);
	PlayerTextDrawUseBox(playerid, BT_TD[playerid][2], 1);
	PlayerTextDrawBoxColor(playerid, BT_TD[playerid][2], -1949699841);
	PlayerTextDrawTextSize(playerid, BT_TD[playerid][2], 501.000000, 0.000000);

	BT_TD[playerid][3] = CreatePlayerTextDraw(playerid, 503.000000, 240.000000, "Power");
	PlayerTextDrawBackgroundColor(playerid, BT_TD[playerid][3], 255);
	PlayerTextDrawFont(playerid, BT_TD[playerid][3], 2);
	PlayerTextDrawLetterSize(playerid, BT_TD[playerid][3], 0.280000, 1.699999);
	PlayerTextDrawColor(playerid, BT_TD[playerid][3], -1);
	PlayerTextDrawSetOutline(playerid, BT_TD[playerid][3], 1);
	PlayerTextDrawSetProportional(playerid, BT_TD[playerid][3], 1);

	BT_TDReady[playerid] = true;
	return 1;
}

stock BT_ShowTD(playerid)
{
	if(!BT_TDReady[playerid]) return 0;
	for(new i; i < 4; i++) PlayerTextDrawShow(playerid, BT_TD[playerid][i]);
	return 1;
}

stock BT_HideTD(playerid)
{
	if(!BT_TDReady[playerid]) return 0;
	for(new i; i < 4; i++) PlayerTextDrawHide(playerid, BT_TD[playerid][i]);
	return 1;
}

stock BT_UpdatePowerBar(playerid)
{
	if(!BT_TDReady[playerid]) return 0;
	PlayerTextDrawTextSize(playerid, BT_TD[playerid][2], 501.0 + ((67.0 * BT_Power[playerid]) / 100.0), 0.0);
	PlayerTextDrawShow(playerid, BT_TD[playerid][2]);
	return 1;
}

stock BT_UpdateCamera(playerid)
{
	new btid = BT_PlayerTable[playerid];
	if(btid < 0 || btid >= BT_MAX_TABLES) return 0;

	new ball = BT_Table[btid][BT_BALLS][0];
	if(!IsValidObject(ball)) return 0;

	new Float:xa, Float:ya, Float:za;
	new Float:x, Float:y;
	new Float:X, Float:Y, Float:Z;
	new Float:dist;

	GetObjectPos(ball, xa, ya, za);
	GetPlayerPos(playerid, X, Y, Z);
	dist = GetPointDistanceToPoint(X, Y, xa, ya);

	new Float:rot = BT_AimAngle[playerid][0];

	GetXYBehindObjectInAngle(ball, rot, x, y, 0.675);
	SetPlayerCameraPos(playerid, x, y, za + 0.28);
	SetPlayerCameraLookAt(playerid, xa, ya, za + 0.170);

	GetXYInFrontOfPos(xa, ya, rot + 180.0, x, y, 0.085);
	if(IsValidDynamicObject(BT_CueObject[playerid]))
	{
		SetDynamicObjectPos(BT_CueObject[playerid], x, y, za);
		SetDynamicObjectRot(BT_CueObject[playerid], 7.0, 0.0, rot + 180.0);
	}
	else
	{
		BT_CueObject[playerid] = CreateDynamicObject(3004, x, y, za, 7.0, 0.0, rot + 180.0, BT_Table[btid][BT_WORLD], BT_Table[btid][BT_INTERIOR]);
	}

	GetXYInFrontOfPos(xa, ya, rot + 180.0, X, Y, dist);
	SetPlayerPos(playerid, X, Y, Z);
	SetPlayerFacingAngle(playerid, rot);
	return 1;
}

stock BT_StartAim(playerid)
{
	if(!BT_Playing[playerid]) return 0;

	new btid = BT_PlayerTable[playerid];
	if(btid < 0 || btid >= BT_MAX_TABLES || !BT_Table[btid][BT_EXISTS] || !BT_Table[btid][BT_SPAWNED])
		return 0;

	if(BT_AimerOfTable[btid] != -1 && BT_AimerOfTable[btid] != playerid)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain lain sedang membidik di meja ini.");
		return 0;
	}

	new ball = BT_Table[btid][BT_BALLS][0];
	if(!IsValidObject(ball))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Bola putih sedang tidak tersedia.");
		return 0;
	}

	new Float:xa, Float:ya, Float:za;
	new Float:X, Float:Y, Float:Z;
	GetObjectPos(ball, xa, ya, za);
	GetPlayerPos(playerid, X, Y, Z);

	if(!Is2DPointInRangeOfPoint(X, Y, xa, ya, 1.5))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Dekati bola putih untuk membidik.");
		return 0;
	}

	BT_EnsureTD(playerid);
	TogglePlayerControllable(playerid, 0);

	new Float:rot;
	GetAngleToXY(xa, ya, X, Y, rot);
	SetPlayerFacingAngle(playerid, rot);

	BT_AimAngle[playerid][0] = rot;
	BT_AimAngle[playerid][1] = rot;
	SetPlayerArmedWeapon(playerid, 0);

	BT_AimerOfTable[btid] = playerid;
	BT_Aiming[playerid] = true;
	BT_Charging[playerid] = false;
	BT_Power[playerid] = 1.0;
	BT_PowerDir[playerid] = 0;

	BT_UpdateCamera(playerid);
	BT_UpdatePowerBar(playerid);
	ApplyAnimation(playerid, "POOL", "POOL_Med_Start", 50.0, 0, 0, 0, 1, 1, 1);
	BT_ShowTD(playerid);

	BT_AimTimerId[playerid] = SetTimerEx("BT_AimTimer", 21, true, "i", playerid);
	return 1;
}

stock BT_StopAim(playerid, bool:giveCue)
{
	if(!BT_Aiming[playerid]) return 0;

	if(BT_AimTimerId[playerid] != -1)
	{
		KillTimer(BT_AimTimerId[playerid]);
		BT_AimTimerId[playerid] = -1;
	}

	if(IsValidDynamicObject(BT_CueObject[playerid]))
	{
		DestroyDynamicObject(BT_CueObject[playerid]);
		BT_CueObject[playerid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
	}

	new btid = BT_PlayerTable[playerid];
	if(btid >= 0 && btid < BT_MAX_TABLES && BT_AimerOfTable[btid] == playerid)
		BT_AimerOfTable[btid] = -1;

	BT_Aiming[playerid] = false;
	BT_Charging[playerid] = false;
	BT_HideTD(playerid);

	if(IsPlayerConnected(playerid))
	{
		TogglePlayerControllable(playerid, 1);
		ApplyAnimation(playerid, "CARRY", "crry_prtial", 1.0, 0, 0, 0, 0, 0, 1);
		SetCameraBehindPlayer(playerid);
		if(giveCue) GivePlayerWeaponEx(playerid, 7, 1, WEAPON_TYPE_PLAYER);
	}
	return 1;
}

stock BT_Shoot(playerid)
{
	new btid = BT_PlayerTable[playerid];
	if(btid < 0 || btid >= BT_MAX_TABLES) return 0;

	new ball = BT_Table[btid][BT_BALLS][0];
	if(!IsValidObject(ball))
	{
		BT_StopAim(playerid, true);
		return 0;
	}

	new Float:speed = 0.4 + (BT_Power[playerid] * 2.0) / 100.0;
	new Float:angle = BT_AimAngle[playerid][0];

	ApplyAnimation(playerid, "POOL", "POOL_Med_Shot", 3.0, 0, 0, 0, 0, 0, 1);
	PHY_SetObjectVelocity(ball, speed * floatsin(-angle, degrees), speed * floatcos(-angle, degrees));

	BT_Table[btid][BT_LAST] = playerid;
	BT_PlaySound(btid, 31810);
	BT_StopAim(playerid, true);
	return 1;
}

public BT_AimTimer(playerid)
{
	if(!BT_Playing[playerid] || !BT_Aiming[playerid] || !IsPlayerConnected(playerid)
		|| GetPlayerState(playerid) == PLAYER_STATE_WASTED || GetPlayerState(playerid) == PLAYER_STATE_NONE)
	{
		BT_StopAim(playerid, false);
		return 0;
	}

	new btid = BT_PlayerTable[playerid];
	if(btid < 0 || btid >= BT_MAX_TABLES || !BT_Table[btid][BT_SPAWNED] || !IsValidObject(BT_Table[btid][BT_BALLS][0]))
	{
		BT_StopAim(playerid, true);
		return 0;
	}

	new keys, ud, lr;
	GetPlayerKeys(playerid, keys, ud, lr);

	if(keys & KEY_FIRE)
	{
		BT_Charging[playerid] = true;
		if(BT_PowerDir[playerid]) BT_Power[playerid] -= 2.0;
		else BT_Power[playerid] += 2.0;

		if(BT_Power[playerid] <= 0.0)
		{
			BT_PowerDir[playerid] = 0;
			BT_Power[playerid] = 2.0;
		}
		else if(BT_Power[playerid] > 100.0)
		{
			BT_PowerDir[playerid] = 1;
			BT_Power[playerid] = 98.0;
		}
		BT_UpdatePowerBar(playerid);
		return 1;
	}

	if(BT_Charging[playerid])
	{
		BT_Shoot(playerid);
		return 1;
	}

	if(lr)
	{
		new Float:newrot = BT_AimAngle[playerid][0] + (lr > 0 ? 0.9 : -0.9);
		if(AngleInRangeOfAngle(BT_AimAngle[playerid][1], newrot, 30.0))
		{
			BT_AimAngle[playerid][0] = newrot;
			BT_UpdateCamera(playerid);
		}
	}
	return 1;
}

// ============================================================
//  DISPATCH (dipanggil dari systems_billiard.inc)
// ============================================================

stock BT_OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(!BT_Playing[playerid]) return 0;

	if(IsKeyJustUp(KEY_HANDBRAKE, newkeys, oldkeys))
	{
		if(BT_Aiming[playerid]) BT_StopAim(playerid, true);
		else BT_StartAim(playerid);
	}
	return 1;
}

stock BT_OnObjectUpdate(objectid)
{
	for(new t; t < BT_MAX_TABLES; t++)
	{
		if(!BT_Table[t][BT_SPAWNED]) continue;

		for(new b; b < BT_BALL_COUNT; b++)
		{
			if(BT_Table[t][BT_BALLS][b] != objectid) continue;

			if(!PHY_IsObjectMoving(objectid)) return 1;
			if(BT_IsInPocket(t, objectid)) BT_PocketBall(t, b);
			return 1;
		}
	}
	return 1;
}

stock BT_OnObjectCollideWithObject(object1, object2)
{
	for(new t; t < BT_MAX_TABLES; t++)
	{
		if(!BT_Table[t][BT_SPAWNED]) continue;

		for(new b; b < BT_BALL_COUNT; b++)
		{
			if(BT_Table[t][BT_BALLS][b] == object1 || BT_Table[t][BT_BALLS][b] == object2)
			{
				BT_PlaySound(t, 31800 + random(3));
				return 1;
			}
		}
	}
	return 1;
}

stock BT_OnObjectCollideWithWall(objectid, wallid)
{
	for(new t; t < BT_MAX_TABLES; t++)
	{
		if(!BT_Table[t][BT_SPAWNED]) continue;

		new bool:ownWall = false;
		for(new w; w < 4; w++)
		{
			if(BT_Table[t][BT_WALLS][w] == wallid)
			{
				ownWall = true;
				break;
			}
		}
		if(!ownWall) continue;

		for(new b; b < BT_BALL_COUNT; b++)
		{
			if(BT_Table[t][BT_BALLS][b] == objectid)
			{
				BT_PlaySound(t, 31808);
				return 1;
			}
		}
	}
	return 1;
}

stock BT_OnPlayerDisconnect(playerid)
{
	if(BT_Playing[playerid]) BT_LeaveTable(playerid, false);

	BT_PlayerTable[playerid] = -1;
	BT_Aiming[playerid] = false;
	BT_Charging[playerid] = false;
	BT_AimTimerId[playerid] = -1;
	BT_TDReady[playerid] = false;
	BT_EditingTable[playerid] = -1;
	return 1;
}

stock BT_OnPlayerDeath(playerid)
{
	BT_EditingTable[playerid] = -1;
	if(BT_Playing[playerid]) BT_LeaveTable(playerid, false);
	return 1;
}

stock BT_OnPlayerSpawn(playerid)
{
	if(BT_Playing[playerid]) BT_LeaveTable(playerid, false);
	return 1;
}

hook OnPlayerEditDynObject(playerid, STREAMER_TAG_OBJECT: objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
	new btid = BT_EditingTable[playerid];
	if(btid < 0 || btid >= BT_MAX_TABLES) return 0;
	if(objectid != BT_TableObject[btid]) return 0;

	if(response == EDIT_RESPONSE_FINAL)
	{
		BT_Table[btid][BT_X] = x;
		BT_Table[btid][BT_Y] = y;
		BT_Table[btid][BT_Z] = z + BT_TABLE_HEIGHT;
		BT_Table[btid][BT_INTERIOR] = GetPlayerInterior(playerid);
		BT_Table[btid][BT_WORLD] = GetPlayerVirtualWorld(playerid);

		SetDynamicObjectPos(objectid, x, y, z);
		SetDynamicObjectRot(objectid, 0.0, 0.0, 0.0);

		BT_DestroyTableWalls(btid);
		BT_CreateWalls(btid);
		BT_CreateTableLabel(btid);
		BT_SaveTablePos(btid);

		BT_EditingTable[playerid] = -1;
		ShowTDN(playerid, NOTIFICATION_SUCCESS, "Posisi meja billiard berhasil disimpan.");
	}
	else if(response == EDIT_RESPONSE_CANCEL)
	{
		SetDynamicObjectPos(objectid, BT_Table[btid][BT_X], BT_Table[btid][BT_Y], BT_Table[btid][BT_Z] - BT_TABLE_HEIGHT);
		SetDynamicObjectRot(objectid, 0.0, 0.0, 0.0);

		BT_EditingTable[playerid] = -1;
		ShowTDN(playerid, NOTIFICATION_INFO, "Edit posisi meja dibatalkan.");
	}
	return 0;
}

// ============================================================
//  COMMANDS
// ============================================================

YCMD:apool(playerid, params[], help)
{
	if(AccountData[playerid][pAdmin] < 7)
		return PermissionError(playerid);

	new option[16];
	if(sscanf(params, "s[16]", option))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Gunakan /apool [create|remove|move|lift|goto|list].");

	if(!strcmp(option, "create", true))
	{
		new slot = BT_FindFreeSlot();
		if(slot == -1)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Slot meja billiard penuh (maksimal 32).");

		new Float:px, Float:py, Float:pz, Float:pa;
		new Float:x, Float:y;
		GetPlayerPos(playerid, px, py, pz);
		GetPlayerFacingAngle(playerid, pa);
		GetXYInFrontOfPos(px, py, pa, x, y, 1.5);

		BT_ResetTableState(slot);
		BT_Table[slot][BT_EXISTS] = true;
		BT_Table[slot][BT_X] = x;
		BT_Table[slot][BT_Y] = y;
		BT_Table[slot][BT_Z] = pz + BT_TABLE_HEIGHT;
		BT_Table[slot][BT_INTERIOR] = GetPlayerInterior(playerid);
		BT_Table[slot][BT_WORLD] = GetPlayerVirtualWorld(playerid);

		BT_CreateTableObject(slot);
		BT_CreateWalls(slot);

		new query[256];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `billiard_tables` (`posx`, `posy`, `posz`, `interior`, `world`) VALUES (%f, %f, %f, %d, %d)", BT_Table[slot][BT_X], BT_Table[slot][BT_Y], BT_Table[slot][BT_Z], BT_Table[slot][BT_INTERIOR], BT_Table[slot][BT_WORLD]);
		mysql_tquery(g_SQL, query, "BT_OnTableCreated", "i", slot);

		ShowTDN(playerid, NOTIFICATION_INFO, "Meja billiard berhasil dibuat.");
		return 1;
	}

	if(!strcmp(option, "remove", true))
	{
		new btid = BT_GetNearestTable(playerid, 4.0);
		if(btid == -1)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada meja billiard di dekat Anda.");

		new p1 = BT_Table[btid][BT_P1];
		new p2 = BT_Table[btid][BT_P2];

		if(BT_Table[btid][BT_USED])
		{
			if(p1 != -1 && IsPlayerConnected(p1))
			{
				BT_LeaveTable(p1, false);
				ShowTDN(p1, NOTIFICATION_ERROR, "Meja billiard yang Anda pakai dihapus oleh admin.");
			}
			if(p2 != -1 && IsPlayerConnected(p2) && BT_Playing[p2])
			{
				BT_LeaveTable(p2, false);
				ShowTDN(p2, NOTIFICATION_ERROR, "Meja billiard yang Anda pakai dihapus oleh admin.");
			}
		}

		BT_DestroyBalls(btid);
		BT_DestroyTableWalls(btid);

		if(IsValidDynamicObject(BT_TableObject[btid]))
			DestroyDynamicObject(BT_TableObject[btid]);
		BT_TableObject[btid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;

		if(BT_Table[btid][BT_DBID] > 0)
		{
			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `billiard_tables` WHERE `id` = %d", BT_Table[btid][BT_DBID]);
			mysql_tquery(g_SQL, query);
		}

		BT_ResetTableState(btid);
		ShowTDN(playerid, NOTIFICATION_INFO, "Meja billiard dihapus.");
		return 1;
	}

	if(!strcmp(option, "move", true))
	{
		new btid = BT_GetNearestTable(playerid, 10.0);
		if(btid == -1)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada meja billiard di dekat Anda.");

		if(BT_EditingTable[playerid] != -1)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang dalam mode edit meja. Tekan Save atau Cancel dulu.");

		BT_ForceLeaveTable(btid);
		BT_DestroyBalls(btid);

		BT_EditingTable[playerid] = btid;
		EditDynamicObject(playerid, BT_TableObject[btid]);
		ShowTDN(playerid, NOTIFICATION_INFO, "Geser meja dengan menu editor, lalu tekan Save untuk menyimpan posisi.");
		return 1;
	}

	if(!strcmp(option, "lift", true))
	{
		new Float:cm;
		if(sscanf(params, "s[16]f", option, cm))
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Gunakan /apool lift [cm], contoh: /apool lift -10 untuk turun 10 cm.");

		new btid = BT_GetNearestTable(playerid, 10.0);
		if(btid == -1)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada meja billiard di dekat Anda.");

		BT_LiftTable(btid, cm);
		ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Tinggi meja digeser %.0f cm.", cm));
		return 1;
	}

	if(!strcmp(option, "goto", true))
	{
		new id;
		if(sscanf(params, "s[16]i", option, id))
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Gunakan /apool goto [id].");

		for(new t; t < BT_MAX_TABLES; t++)
		{
			if(!BT_Table[t][BT_EXISTS] || BT_Table[t][BT_DBID] != id) continue;

			new Float:floorz = BT_Table[t][BT_Z] - BT_TABLE_HEIGHT;
			SetPlayerPos(playerid, BT_Table[t][BT_X], BT_Table[t][BT_Y] - 1.5, floorz + 0.1);
			SetPlayerVirtualWorld(playerid, BT_Table[t][BT_WORLD]);
			SetPlayerInterior(playerid, BT_Table[t][BT_INTERIOR]);
			ShowTDN(playerid, NOTIFICATION_INFO, "Berpindah ke meja billiard.");
			return 1;
		}
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Meja billiard dengan ID tersebut tidak ditemukan.");
	}

	if(!strcmp(option, "list", true))
	{
		new count, string[128];
		for(new t; t < BT_MAX_TABLES; t++)
		{
			if(!BT_Table[t][BT_EXISTS]) continue;
			format(string, sizeof(string), "Meja ID %d - (%.2f, %.2f, %.2f) world %d interior %d%s", BT_Table[t][BT_DBID], BT_Table[t][BT_X], BT_Table[t][BT_Y], BT_Table[t][BT_Z], BT_Table[t][BT_WORLD], BT_Table[t][BT_INTERIOR], BT_Table[t][BT_USED] ? " [dipakai]" : "");
			SendClientMessage(playerid, COL_ORANGE, string);
			count++;
		}
		if(!count)
			ShowTDN(playerid, NOTIFICATION_INFO, "Belum ada meja billiard.");
		return 1;
	}

	ShowTDN(playerid, NOTIFICATION_ERROR, "Opsi tidak dikenal. Gunakan /apool [create|remove|move|lift|goto|list].");
	return 1;
}

YCMD:playpool(playerid, params[], help)
{
	new option[16];
	if(sscanf(params, "s[16]", option))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Gunakan /playpool solo atau /playpool multiplayer [id].");

	if(!strcmp(option, "solo", true))
		return BT_JoinSolo(playerid);

	if(!strcmp(option, "multiplayer", true) || !strcmp(option, "multi", true))
	{
		new targetid = INVALID_PLAYER_ID;
		new targetstr[16];

		if(!sscanf(params, "s[16]s[16]", option, targetstr))
		{
			new id = strval(targetstr);
			if(id < 0 || id >= MAX_PLAYERS || !IsPlayerConnected(id) || id == playerid)
				return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Pemain ID %s tidak ditemukan.", targetstr));
			if(BT_Playing[id] || PlayingPool[id])
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sedang bermain billiard.");

			targetid = id;
		}
		else
		{
			new Float:px, Float:py, Float:pz, Float:tx, Float:ty, Float:tz;
			new Float:best = 5.0;
			GetPlayerPos(playerid, px, py, pz);

			foreach(new i : Player)
			{
				if(i == playerid || BT_Playing[i] || PlayingPool[i]) continue;
				GetPlayerPos(i, tx, ty, tz);
				new Float:dist = GetPointDistanceToPoint(px, py, tx, ty);
				if(dist <= best)
				{
					best = dist;
					targetid = i;
				}
			}

			if(targetid == INVALID_PLAYER_ID)
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain lain di dekat Anda. Contoh: /playpool multiplayer 3");
		}

		return BT_JoinMulti(playerid, targetid);
	}

	ShowTDN(playerid, NOTIFICATION_ERROR, "Opsi tidak dikenal. Gunakan solo atau multiplayer.");
	return 1;
}

YCMD:leavepooltable(playerid, params[], help)
{
	if(!BT_Playing[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak sedang bermain billiard.");

	BT_LeaveTable(playerid, true);
	return 1;
}
