/*
 * Circuit Override - ATM hacking minigame
 * File script: logika puzzle, flow reward/fail, timer, hook, dan command.
 *
 * Variabel state (AH* board/user) dan define palette ada di
 * systems_atm_hack.inc yang meng-include file ini.
 */

#if defined _atm_hack_script_included
	#endinput
#endif
#define _atm_hack_script_included

#include <YSI_Coding\y_hooks>

/* ------------------------------------------------------------------ */
/* puzzle logic                                                        */
/* ------------------------------------------------------------------ */

AtmHack_GetMask(i)
{
	new m = AHMask[i];
	new r = AHRot[i];

	for(new k; k < r; k++) m = ((m << 1) | (m >> 3)) & 15;

	return m;
}

AtmHack_NewPuzzle()
{
	for(new i; i < AH_CELLS; i++)
	{
		AHMask[i] = 0;
		AHRot[i] = random(4);
	}

	for(new i; i < sizeof(AHPath) - 1; i++)
	{
		new a = AHPath[i];

		if(AHPath[i + 1] == a + 1)
		{
			AHMask[a] |= 2;
			AHMask[a + 1] |= 8;
		}
		else
		{
			AHMask[a] |= 4;
			AHMask[a + 4] |= 1;
		}
	}

	for(new i; i < AH_CELLS; i++)
	{
		if(AHMask[i] == 0) AHMask[i] = 1 << random(4);
	}

	new seen[AH_CELLS];

	AtmHack_Flood(seen);

	for(new tries; tries < 25 && seen[15]; tries++)
	{
		AHRot[random(AH_CELLS)] = random(4);
		AtmHack_Flood(seen);
	}

	if(seen[15]) AHRot[0] = (AHRot[0] + 1) % 4;
}

AtmHack_Flood(seen[])
{
	new queue[AH_CELLS];
	new head, tail;
	new idx, r, c;

	for(new i; i < AH_CELLS; i++) seen[i] = 0;

	seen[0] = 1;
	queue[tail++] = 0;

	while(head < tail)
	{
		idx = queue[head++];
		r = idx / 4;
		c = idx % 4;

		if(c < 3 && (AtmHack_GetMask(idx) & 2) && (AtmHack_GetMask(idx + 1) & 8) && !seen[idx + 1])
		{
			seen[idx + 1] = 1;
			queue[tail++] = idx + 1;
		}
		if(c > 0 && (AtmHack_GetMask(idx) & 8) && (AtmHack_GetMask(idx - 1) & 2) && !seen[idx - 1])
		{
			seen[idx - 1] = 1;
			queue[tail++] = idx - 1;
		}
		if(r < 3 && (AtmHack_GetMask(idx) & 4) && (AtmHack_GetMask(idx + 4) & 1) && !seen[idx + 4])
		{
			seen[idx + 4] = 1;
			queue[tail++] = idx + 4;
		}
		if(r > 0 && (AtmHack_GetMask(idx) & 1) && (AtmHack_GetMask(idx - 4) & 4) && !seen[idx - 4])
		{
			seen[idx - 4] = 1;
			queue[tail++] = idx - 4;
		}
	}
}

/* ------------------------------------------------------------------ */
/* flow                                                                */
/* ------------------------------------------------------------------ */

AtmHack_Reward(playerid)
{
	new amount = AH_REWARD_MIN + random(AH_REWARD_MAX - AH_REWARD_MIN);
	new str[160];
	new Float:x, Float:y, Float:z;

	GivePlayerMoneyEx(playerid, amount);
	GetPlayerPos(playerid, x, y, z);

	format(str, sizeof(str), "(ATM) Anda berhasil membobol mesin ATM dan membawa $%s.", FormatMoney(amount));
	SendClientMessageEx(playerid, Y_SERVER, str);

	format(str, sizeof(str), "SANEWS: Aktivitas pembobolan ATM terdeteksi di %s!", GetLocation(x, y, z));
	SendClientMessageToAll(Y_YELLOW, str);

	foreach(new i : LSPDDuty)
	{
		ShowFivemNotify(i, "SANEWS~n~ATM ALARM", "Aktivitas pembobolan ATM terdeteksi", "hud:radar_cash", 25);
	}

	AHActive = false;
	AHLocked = true;
	AHCloseAt = gettime() + 4;

	AtmHack_SetStatus("CONNECTED", AH_GREEN);
	AtmHack_SetMessage("NETWORK CONNECTED! Simulasi berhasil.");
	TextDrawSetString(AHStatValue[2], "100%");
	TextDrawSetString(AHProgLabelR, "16 / 16");
	TextDrawTextSize(AHProgFill, 336.0, 6.0);
	return 1;
}

AtmHack_Fail(playerid)
{
	AHAttempts--;
	if(AHAttempts < 0) AHAttempts = 0;

	new str[32];
	format(str, sizeof(str), "%d / %d", AHAttempts, AH_ATTEMPTS);
	TextDrawSetString(AHStatValue[1], str);

	AHActive = false;
	AHTime = 0;
	AtmHack_SetStatus("FAILED", AH_RED);
	TextDrawSetString(AHStatValue[0], "00:00");

	if(AHAttempts <= 0)
	{
		AtmHack_SetMessage("Kesempatan habis. Sistem mengunci mesin.");
		AHLocked = true;
		AHCloseAt = gettime() + 4;

		new Float:x, Float:y, Float:z;
		GetPlayerPos(playerid, x, y, z);

		SendClientMessageToAll(Y_YELLOW, sprintf("SANEWS: Upaya pembobolan ATM gagal di %s, pelaku melarikan diri.", GetLocation(x, y, z)));

		foreach(new i : LSPDDuty)
		{
			ShowFivemNotify(i, "SANEWS~n~ATM ALARM", "Percobaan pembobolan ATM gagal", "hud:radar_cash", 25);
		}
		return 1;
	}

	AtmHack_SetMessage("Waktu habis. Tekan RESET lalu START lagi.");
	AtmHack_NewPuzzle();
	TextDrawTextSize(AHProgFill, 0.5, 6.0);
	AtmHack_RenderBoard(playerid);
	return 1;
}

/* ------------------------------------------------------------------ */
/* timer                                                               */
/* ------------------------------------------------------------------ */

public AtmHack_Tick()
{
	if(AHUser == INVALID_PLAYER_ID) return 1;

	if(AHCloseAt && gettime() >= AHCloseAt)
	{
		AtmHack_Close(AHUser);
		return 1;
	}

	if(!AHActive) return 1;

	AHTime--;

	if(AHTime <= 0)
	{
		AtmHack_Fail(AHUser);
		return 1;
	}

	new str[16];
	format(str, sizeof(str), "00:%02d", AHTime);
	TextDrawSetString(AHStatValue[0], str);
	return 1;
}

/* ------------------------------------------------------------------ */
/* click handling                                                      */
/* ------------------------------------------------------------------ */

hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	if(AHUser != playerid) return 0;

	if(clickedid == Text:INVALID_TEXT_DRAW)
	{
		AtmHack_Close(playerid);
		return 1;
	}

	if(clickedid == AHBtnCloseBox)
	{
		AtmHack_Close(playerid);
		return 1;
	}

	if(clickedid == AHBtnResetBox)
	{
		if(AHLocked)
		{
			AtmHack_SetMessage("Mesin terkunci, sesi ini akan ditutup.");
			return 1;
		}

		AHActive = false;
		AHTime = AH_TIME;
		AHAttempts = AH_ATTEMPTS;
		AHCloseAt = 0;

		AtmHack_NewPuzzle();
		AtmHack_SetStatus("STANDBY", AH_YELLOW);
		AtmHack_SetMessage("Puzzle diacak ulang. Tekan START untuk bermain.");
		TextDrawSetString(AHStatValue[0], "00:45");
		TextDrawSetString(AHStatValue[1], "3 / 3");
		TextDrawTextSize(AHProgFill, 0.5, 6.0);
		AtmHack_RenderBoard(playerid);
		return 1;
	}

	if(clickedid == AHBtnStartBox)
	{
		if(AHLocked)
		{
			AtmHack_SetMessage("Mesin terkunci, sesi ini akan ditutup.");
			return 1;
		}

		if(AHActive)
		{
			AtmHack_SetMessage("System sedang berjalan, putar jalurnya!");
			return 1;
		}
		if(AHAttempts <= 0)
		{
			AtmHack_SetMessage("Kesempatan habis. Silakan reset.");
			return 1;
		}

		new seen[AH_CELLS];

		AtmHack_Flood(seen);
		if(seen[15])
		{
			AtmHack_NewPuzzle();
			AtmHack_RenderBoard(playerid);
		}

		AHAttempts--;
		AHActive = true;
		AHTime = AH_TIME;
		AHCloseAt = 0;

		new str[32];
		format(str, sizeof(str), "%d / %d", AHAttempts, AH_ATTEMPTS);
		TextDrawSetString(AHStatValue[1], str);
		TextDrawSetString(AHStatValue[0], "00:45");

		AtmHack_SetStatus("SYSTEM ACTIVE", AH_YELLOW);
		AtmHack_SetMessage("Sambungkan START menuju FINISH!");
		return 1;
	}

	for(new i; i < AH_CELLS; i++)
	{
		if(clickedid != AHCell[i]) continue;

		if(!AHActive)
		{
			AtmHack_SetMessage("Tekan START SYSTEM untuk memulai puzzle.");
			return 1;
		}

		AHRot[i] = (AHRot[i] + 1) % 4;
		AtmHack_RenderBoard(playerid);
		PlayerPlaySound(playerid, 1053, 0.0, 0.0, 0.0);

		new seen[AH_CELLS];

		AtmHack_Flood(seen);
		if(seen[15]) AtmHack_Reward(playerid);
		return 1;
	}

	return 0;
}

hook OnPlayerDeath(playerid, killerid, reason)
{
	if(AHUser == playerid) AtmHack_Close(playerid);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(AHUser == playerid)
	{
		AHUser = INVALID_PLAYER_ID;
		AHActive = false;
		AHTime = 0;
		AHAttempts = AH_ATTEMPTS;
		AHCloseAt = 0;
	}
	return 1;
}

/* ------------------------------------------------------------------ */
/* command                                                             */
/* ------------------------------------------------------------------ */

YCMD:bobolatm(playerid, params[], help)
{
	if(!AHPieces)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Sistem ATM belum siap, hubungi administrator.");
		return 1;
	}

	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum siap untuk melakukan ini.");

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Turun dari kendaraan terlebih dahulu.");

	if(AHUser == playerid) return 1;

	if(AHUser != INVALID_PLAYER_ID)
		return ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Terminal ini sedang dipakai oleh %s (%d).", AccountData[AHUser][pName], AHUser));

	new atmid = Atm_Nearest(playerid);
	new bankid = BankPoint_Nearest(playerid);

	if(atmid == -1 && bankid == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dekat mesin ATM atau bank.");

	if(AHCooldown[playerid] > gettime())
		return ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Terminal masih terkunci, tunggu %d detik.", AHCooldown[playerid] - gettime()));

	if(AccountData[playerid][pKnockdown] || AccountData[playerid][pCuffed])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak bisa mengakses terminal saat ini.");

	AHCooldown[playerid] = gettime() + AH_COOLDOWN;
	AtmHack_Show(playerid, atmid);
	return 1;
}

YCMD:hackatm(playerid, params[], help) = bobolatm;
