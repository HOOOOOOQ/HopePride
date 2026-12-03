/*
    Master switch anticheat.

    Default: AKTIF setiap server start (lebih aman bila lupa menyalakan
    kembali setelah maintenance). Status hanya disimpan di memori.

    Pemakaian di modul lain:
        if(!AC_Enabled()) return 1;
*/

#if defined _anticheat_control_included
	#endinput
#endif
#define _anticheat_control_included

#define AC_TOGGLE_LEVEL 5

new bool:g_AntiCheatEnabled = true;

AC_Enabled()
{
	return g_AntiCheatEnabled;
}

AC_ResetTracking()
{
	foreach(new i : Player)
	{
		GetPlayerPos(i, Anticheat[i][acPos][0], Anticheat[i][acPos][1], Anticheat[i][acPos][2]);
		Anticheat[i][acAirbreakTime] = 0;
		Anticheat[i][acImmunity] = gettime() + 5;
		AC_HardResetPlayer(i);
	}
	return 1;
}

AC_SetEnabled(bool:enabled, adminid = INVALID_PLAYER_ID)
{
	if(g_AntiCheatEnabled == enabled)
		return 0;

	g_AntiCheatEnabled = enabled;

	// Hindari false-positive teleport setelah anticheat dinyalakan kembali
	if(enabled) AC_ResetTracking();

	static string[144];

	if(adminid == INVALID_PLAYER_ID)
	{
		if(enabled) format(string, sizeof(string), "[AntiCheat] {DBD7D2}Sistem anticheat global diaktifkan.");
		else format(string, sizeof(string), "[AntiCheat] {DBD7D2}Sistem anticheat global dimatikan.");
	}
	else
	{
		if(enabled)
		{
			format(string, sizeof(string), "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}mengaktifkan sistem anticheat global.", GetName(adminid), adminid);
			SendClientMessageEx(adminid, Y_RED, "[AntiCheat] {DBD7D2}Sistem anticheat global "GREEN"diaktifkan.");
			printf("[AntiCheat] %s(%i) mengaktifkan anticheat global.", GetName(adminid), adminid);
		}
		else
		{
			format(string, sizeof(string), "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}mematikan sistem anticheat global.", GetName(adminid), adminid);
			SendClientMessageEx(adminid, Y_RED, "[AntiCheat] {DBD7D2}Sistem anticheat global "YELLOW"dimatikan.");
			printf("[AntiCheat] %s(%i) mematikan anticheat global.", GetName(adminid), adminid);
		}
	}

	SendStaffMessage(Y_RED, string);
	return 1;
}

YCMD:anticheat(playerid, params[], help)
{
	#pragma unused help

	if(AccountData[playerid][pAdmin] < AC_TOGGLE_LEVEL)
		return SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda tidak memiliki wewenang untuk perintah tersebut!");

	if(AccountData[playerid][pAdminDuty] == false)
		return SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda sedang tidak onduty admin!");

	if(isnull(params))
	{
		if(AC_Enabled())
			SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anticheat global: "GREEN"AKTIF{DBD7D2}. Gunakan /anticheat on atau /anticheat off.");
		else
			SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anticheat global: "YELLOW"NONAKTIF{DBD7D2}. Gunakan /anticheat on atau /anticheat off.");
		return 1;
	}

	if(!strcmp(params, "on", true))
	{
		if(!AC_SetEnabled(true, playerid))
			SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anticheat sudah dalam keadaan "GREEN"AKTIF{DBD7D2}.");
		return 1;
	}

	if(!strcmp(params, "off", true))
	{
		if(!AC_SetEnabled(false, playerid))
			SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anticheat sudah dalam keadaan "YELLOW"NONAKTIF{DBD7D2}.");
		return 1;
	}

	SendClientMessage(playerid, Y_RED, "Usage: /anticheat [on/off]");
	return 1;
}

YCMD:ac(playerid, params[], help) = anticheat;
