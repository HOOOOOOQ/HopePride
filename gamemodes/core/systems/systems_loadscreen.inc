/* Spawn / loading screen setelah login - desain HopePride (versi index.html) */

#define LOAD_TD_COUNT        44

#define LOAD_TD_DIM          0
#define LOAD_TD_CARD_BORDER  1
#define LOAD_TD_CARD         2
#define LOAD_TD_LOGO_BOX     3
#define LOAD_TD_LOGO_TEXT    4
#define LOAD_TD_BRAND        5
#define LOAD_TD_BRAND_SUB    6
#define LOAD_TD_LIVE_BG      7
#define LOAD_TD_LIVE_DOT     8
#define LOAD_TD_LIVE_TEXT    9
#define LOAD_TD_DIVIDER      10
#define LOAD_TD_ITEM_BOX     11
#define LOAD_TD_ITEM_LABEL   15
#define LOAD_TD_ITEM_VALUE   19
#define LOAD_TD_CONN_LABEL   23
#define LOAD_TD_STATUS       24
#define LOAD_TD_PERCENT      25
#define LOAD_TD_BAR_BG       26
#define LOAD_TD_BAR_FILL     27
#define LOAD_TD_DOT1         28
#define LOAD_TD_DOT2         29
#define LOAD_TD_DOT3         30
#define LOAD_TD_DOT4         31
#define LOAD_TD_TIPS_LABEL   32
#define LOAD_TD_TIPS_TEXT    33
#define LOAD_TD_FOOT_BG      34
#define LOAD_TD_FOOT_LABEL   35
#define LOAD_TD_FOOT_VALUE   36
#define LOAD_TD_BOTTOM_BOX   37
#define LOAD_TD_BOTTOM_LABEL 39
#define LOAD_TD_BOTTOM_VALUE 41
#define LOAD_TD_WATERMARK    43

#define LOAD_SCREEN_TICK_MS  50
#define LOAD_SCREEN_BAR_W    352.0

#define LOAD_SERVER_NAME     "HopePride Roleplay"
#define LOAD_SERVER_IP       "play.hopepriderp.com"
#define LOAD_SERVER_DISCORD  "discord.gg/hopepriderp"

#define LOAD_COLOR_BG          0x080910F2
#define LOAD_COLOR_CARD        0x100F1DFF
#define LOAD_COLOR_CARD_LINE   0xA35CFF4D
#define LOAD_COLOR_ITEM        0xFFFFFF12
#define LOAD_COLOR_PURPLE      0xB17AFFFF
#define LOAD_COLOR_PURPLE_SOFT 0xC49AFFFF
#define LOAD_COLOR_MUTED       0x777F92FF
#define LOAD_COLOR_DIM         0x9994ACFF
#define LOAD_COLOR_LIGHT       0xE6E7F1FF
#define LOAD_COLOR_GREEN       0x55E6A8FF
#define LOAD_COLOR_TRACK       0x1E293BFF
#define LOAD_COLOR_DOT_OFF     0x334155FF
#define LOAD_COLOR_WHITE       0xFFFFFFFF

new PlayerText:LoadTD[MAX_PLAYERS][LOAD_TD_COUNT];
new bool:pLoadScreenActive[MAX_PLAYERS];
new LoadScreenTimer[MAX_PLAYERS] = {-1, ...};
new LoadScreenHideTimer[MAX_PLAYERS] = {-1, ...};
new pLoadScreenProgress[MAX_PLAYERS];
new pLoadScreenTick[MAX_PLAYERS];
new pLoadScreenTip[MAX_PLAYERS];

static const LoadScreenTips[][] =
{
	"Gunakan /help untuk melihat daftar perintah.",
	"Tekan Y untuk berinteraksi dengan objek di dekatmu.",
	"Jangan lupa makan dan minum agar karakter tetap sehat.",
	"Simpan uang di bank agar aman dari perampokan.",
	"Gunakan /stats untuk melihat kondisi karakter.",
	"Patuhi aturan server dan tetap In Character.",
	"Laporkan bug atau player nakal kepada admin.",
	"Jangan bagikan password akun kepada siapa pun.",
	"Simpan kendaraanmu di garasi agar tidak hilang.",
	"Gunakan emotes untuk roleplay yang lebih hidup."
};

forward LoadScreen_Tick(playerid);
forward LoadScreen_Hide(playerid);

LoadTD_Box(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
	LoadTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, LoadTD[playerid][index], w, h);
	PlayerTextDrawAlignment(playerid, LoadTD[playerid][index], 1);
	PlayerTextDrawColor(playerid, LoadTD[playerid][index], color);
	PlayerTextDrawSetShadow(playerid, LoadTD[playerid][index], 0);
	PlayerTextDrawSetOutline(playerid, LoadTD[playerid][index], 0);
	PlayerTextDrawBackgroundColor(playerid, LoadTD[playerid][index], 255);
	PlayerTextDrawFont(playerid, LoadTD[playerid][index], 4);
	PlayerTextDrawSetProportional(playerid, LoadTD[playerid][index], 1);
}

LoadTD_Text(playerid, index, Float:x, Float:y, const str[], color, font, Float:sx, Float:sy, align)
{
	LoadTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, str);
	PlayerTextDrawLetterSize(playerid, LoadTD[playerid][index], sx, sy);
	PlayerTextDrawAlignment(playerid, LoadTD[playerid][index], align);
	PlayerTextDrawColor(playerid, LoadTD[playerid][index], color);
	PlayerTextDrawSetShadow(playerid, LoadTD[playerid][index], 0);
	PlayerTextDrawSetOutline(playerid, LoadTD[playerid][index], 0);
	PlayerTextDrawBackgroundColor(playerid, LoadTD[playerid][index], 255);
	PlayerTextDrawFont(playerid, LoadTD[playerid][index], font);
	PlayerTextDrawSetProportional(playerid, LoadTD[playerid][index], 1);
}

CreateLoadScreenTD(playerid)
{
	/* latar belakang */
	LoadTD_Box(playerid, LOAD_TD_DIM, 0.0, 0.0, 640.0, 480.0, LOAD_COLOR_BG);

	/* kartu utama */
	LoadTD_Box(playerid, LOAD_TD_CARD_BORDER, 128.0, 62.0, 384.0, 286.0, LOAD_COLOR_CARD_LINE);
	LoadTD_Box(playerid, LOAD_TD_CARD, 130.0, 64.0, 380.0, 282.0, LOAD_COLOR_CARD);

	/* header */
	LoadTD_Box(playerid, LOAD_TD_LOGO_BOX, 144.0, 78.0, 44.0, 44.0, LOAD_COLOR_PURPLE);
	LoadTD_Text(playerid, LOAD_TD_LOGO_TEXT, 166.0, 90.0, "N", LOAD_COLOR_WHITE, 2, 0.300, 1.300, 2);
	LoadTD_Text(playerid, LOAD_TD_BRAND, 198.0, 80.0, "HOPEPRIDE {B17AFF}RP", LOAD_COLOR_WHITE, 2, 0.200, 0.900, 1);
	LoadTD_Text(playerid, LOAD_TD_BRAND_SUB, 198.0, 98.0, "ROLEPLAY COMMUNITY", LOAD_COLOR_MUTED, 1, 0.085, 0.450, 1);

	LoadTD_Box(playerid, LOAD_TD_LIVE_BG, 446.0, 84.0, 50.0, 14.0, 0x153328FF);
	LoadTD_Box(playerid, LOAD_TD_LIVE_DOT, 452.0, 89.0, 3.0, 3.0, LOAD_COLOR_GREEN);
	LoadTD_Text(playerid, LOAD_TD_LIVE_TEXT, 458.0, 87.0, "ONLINE", LOAD_COLOR_GREEN, 1, 0.075, 0.400, 1);

	LoadTD_Box(playerid, LOAD_TD_DIVIDER, 144.0, 132.0, 352.0, 1.0, LOAD_COLOR_CARD_LINE);

	/* info grid 2x2 */
	LoadTD_Box(playerid, LOAD_TD_ITEM_BOX + 0, 144.0, 140.0, 172.0, 42.0, LOAD_COLOR_ITEM);
	LoadTD_Box(playerid, LOAD_TD_ITEM_BOX + 1, 324.0, 140.0, 172.0, 42.0, LOAD_COLOR_ITEM);
	LoadTD_Box(playerid, LOAD_TD_ITEM_BOX + 2, 144.0, 188.0, 172.0, 42.0, LOAD_COLOR_ITEM);
	LoadTD_Box(playerid, LOAD_TD_ITEM_BOX + 3, 324.0, 188.0, 172.0, 42.0, LOAD_COLOR_ITEM);

	LoadTD_Text(playerid, LOAD_TD_ITEM_LABEL + 0, 154.0, 148.0, "SERVER NAME", LOAD_COLOR_MUTED, 1, 0.070, 0.400, 1);
	LoadTD_Text(playerid, LOAD_TD_ITEM_LABEL + 1, 334.0, 148.0, "PLAYERS ONLINE", LOAD_COLOR_MUTED, 1, 0.070, 0.400, 1);
	LoadTD_Text(playerid, LOAD_TD_ITEM_LABEL + 2, 154.0, 196.0, "CHARACTER NAME", LOAD_COLOR_MUTED, 1, 0.070, 0.400, 1);
	LoadTD_Text(playerid, LOAD_TD_ITEM_LABEL + 3, 334.0, 196.0, "PLAYER ID", LOAD_COLOR_MUTED, 1, 0.070, 0.400, 1);

	LoadTD_Text(playerid, LOAD_TD_ITEM_VALUE + 0, 154.0, 161.0, LOAD_SERVER_NAME, LOAD_COLOR_LIGHT, 1, 0.110, 0.650, 1);
	LoadTD_Text(playerid, LOAD_TD_ITEM_VALUE + 1, 334.0, 161.0, "0 / 0", LOAD_COLOR_PURPLE_SOFT, 1, 0.110, 0.650, 1);
	LoadTD_Text(playerid, LOAD_TD_ITEM_VALUE + 2, 154.0, 209.0, "-", LOAD_COLOR_LIGHT, 1, 0.110, 0.650, 1);
	LoadTD_Text(playerid, LOAD_TD_ITEM_VALUE + 3, 334.0, 209.0, "#000", LOAD_COLOR_PURPLE_SOFT, 1, 0.110, 0.650, 1);

	/* progress */
	LoadTD_Text(playerid, LOAD_TD_CONN_LABEL, 144.0, 240.0, "CONNECTING TO SERVER", LOAD_COLOR_MUTED, 1, 0.070, 0.400, 1);
	LoadTD_Text(playerid, LOAD_TD_STATUS, 144.0, 250.0, "Menyiapkan karakter...", LOAD_COLOR_LIGHT, 1, 0.090, 0.520, 1);
	LoadTD_Text(playerid, LOAD_TD_PERCENT, 496.0, 238.0, "0%", LOAD_COLOR_PURPLE_SOFT, 2, 0.200, 1.050, 3);

	LoadTD_Box(playerid, LOAD_TD_BAR_BG, 144.0, 268.0, LOAD_SCREEN_BAR_W, 6.0, LOAD_COLOR_TRACK);
	LoadTD_Box(playerid, LOAD_TD_BAR_FILL, 144.0, 268.0, 0.0, 6.0, LOAD_COLOR_PURPLE);

	LoadTD_Box(playerid, LOAD_TD_DOT1, 146.0, 279.0, 5.0, 5.0, LOAD_COLOR_DOT_OFF);
	LoadTD_Box(playerid, LOAD_TD_DOT2, 156.0, 279.0, 5.0, 5.0, LOAD_COLOR_DOT_OFF);
	LoadTD_Box(playerid, LOAD_TD_DOT3, 166.0, 279.0, 5.0, 5.0, LOAD_COLOR_DOT_OFF);
	LoadTD_Box(playerid, LOAD_TD_DOT4, 176.0, 279.0, 5.0, 5.0, LOAD_COLOR_DOT_OFF);

	LoadTD_Text(playerid, LOAD_TD_TIPS_LABEL, 144.0, 290.0, "TIPS", LOAD_COLOR_PURPLE_SOFT, 1, 0.070, 0.400, 1);
	LoadTD_Text(playerid, LOAD_TD_TIPS_TEXT, 168.0, 290.0, "-", LOAD_COLOR_DIM, 1, 0.080, 0.460, 1);

	/* footer koneksi */
	LoadTD_Box(playerid, LOAD_TD_FOOT_BG, 144.0, 306.0, 352.0, 26.0, 0xA45CFF14);
	LoadTD_Text(playerid, LOAD_TD_FOOT_LABEL, 154.0, 314.0, "SERVER CONNECTION", LOAD_COLOR_DIM, 1, 0.070, 0.400, 1);
	LoadTD_Text(playerid, LOAD_TD_FOOT_VALUE, 486.0, 313.0, "CONNECTED", LOAD_COLOR_PURPLE_SOFT, 1, 0.080, 0.440, 3);

	/* kartu IP + community */
	LoadTD_Box(playerid, LOAD_TD_BOTTOM_BOX + 0, 144.0, 354.0, 172.0, 30.0, 0x10111BDD);
	LoadTD_Box(playerid, LOAD_TD_BOTTOM_BOX + 1, 324.0, 354.0, 172.0, 30.0, 0x10111BDD);

	LoadTD_Text(playerid, LOAD_TD_BOTTOM_LABEL + 0, 154.0, 359.0, "SERVER IP", LOAD_COLOR_MUTED, 1, 0.065, 0.380, 1);
	LoadTD_Text(playerid, LOAD_TD_BOTTOM_LABEL + 1, 334.0, 359.0, "COMMUNITY", LOAD_COLOR_MUTED, 1, 0.065, 0.380, 1);

	LoadTD_Text(playerid, LOAD_TD_BOTTOM_VALUE + 0, 154.0, 370.0, LOAD_SERVER_IP, LOAD_COLOR_WHITE, 1, 0.080, 0.440, 1);
	LoadTD_Text(playerid, LOAD_TD_BOTTOM_VALUE + 1, 334.0, 370.0, LOAD_SERVER_DISCORD, LOAD_COLOR_WHITE, 1, 0.080, 0.440, 1);

	LoadTD_Text(playerid, LOAD_TD_WATERMARK, 496.0, 392.0, "HOPEPRIDE ROLEPLAY 2026", LOAD_COLOR_MUTED, 1, 0.065, 0.380, 3);
}

UpdateLoadScreen(playerid)
{
	new string[64];
	new Float:fillWidth = (float(pLoadScreenProgress[playerid]) / 100.0) * LOAD_SCREEN_BAR_W;

	PlayerTextDrawTextSize(playerid, LoadTD[playerid][LOAD_TD_BAR_FILL], fillWidth, 6.0);

	format(string, sizeof(string), "%d%%", pLoadScreenProgress[playerid]);
	PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_PERCENT], string);

	PlayerTextDrawColor(playerid, LoadTD[playerid][LOAD_TD_DOT1], (pLoadScreenProgress[playerid] >= 25) ? LOAD_COLOR_PURPLE : LOAD_COLOR_DOT_OFF);
	PlayerTextDrawColor(playerid, LoadTD[playerid][LOAD_TD_DOT2], (pLoadScreenProgress[playerid] >= 50) ? LOAD_COLOR_PURPLE : LOAD_COLOR_DOT_OFF);
	PlayerTextDrawColor(playerid, LoadTD[playerid][LOAD_TD_DOT3], (pLoadScreenProgress[playerid] >= 75) ? LOAD_COLOR_PURPLE : LOAD_COLOR_DOT_OFF);
	PlayerTextDrawColor(playerid, LoadTD[playerid][LOAD_TD_DOT4], (pLoadScreenProgress[playerid] >= 100) ? LOAD_COLOR_PURPLE : LOAD_COLOR_DOT_OFF);

	if(pLoadScreenProgress[playerid] >= 100)
	{
		PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_STATUS], "Selesai! Selamat datang.");
		PlayerTextDrawColor(playerid, LoadTD[playerid][LOAD_TD_PERCENT], LOAD_COLOR_GREEN);
	}
	else if(pLoadScreenProgress[playerid] >= 75)
	{
		PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_STATUS], "Menyiapkan dunia...");
	}
	else if(pLoadScreenProgress[playerid] >= 50)
	{
		PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_STATUS], "Menyinkronkan inventori...");
	}
	else if(pLoadScreenProgress[playerid] >= 25)
	{
		PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_STATUS], "Memuat data akun...");
	}
	else
	{
		PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_STATUS], "Menyiapkan karakter...");
		PlayerTextDrawColor(playerid, LoadTD[playerid][LOAD_TD_PERCENT], LOAD_COLOR_PURPLE_SOFT);
	}
}

ShowLoadScreen(playerid)
{
	if(pLoadScreenActive[playerid]) HideLoadScreen(playerid);

	pLoadScreenActive[playerid]   = true;
	pLoadScreenProgress[playerid] = 0;
	pLoadScreenTick[playerid]     = 0;
	pLoadScreenTip[playerid]      = random(sizeof(LoadScreenTips));

	new name[MAX_PLAYER_NAME + 1], players[24], playeridstring[16];
	format(name, sizeof(name), "%s", AccountData[playerid][pName]);
	format(players, sizeof(players), "%d / %d", Iter_Count(Player), GetMaxPlayers());
	format(playeridstring, sizeof(playeridstring), "#%03d", playerid);

	PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_ITEM_VALUE + 2], name);
	PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_ITEM_VALUE + 1], players);
	PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_ITEM_VALUE + 3], playeridstring);
	PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_TIPS_TEXT], LoadScreenTips[pLoadScreenTip[playerid]]);
	PlayerTextDrawColor(playerid, LoadTD[playerid][LOAD_TD_PERCENT], LOAD_COLOR_PURPLE_SOFT);

	UpdateLoadScreen(playerid);

	for(new i = 0; i < LOAD_TD_COUNT; i++)
		PlayerTextDrawShow(playerid, LoadTD[playerid][i]);

	LoadScreenTimer[playerid] = SetTimerEx("LoadScreen_Tick", LOAD_SCREEN_TICK_MS, true, "i", playerid);
	PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
	return 1;
}

HideLoadScreen(playerid)
{
	if(LoadScreenTimer[playerid] != -1)
	{
		KillTimer(LoadScreenTimer[playerid]);
		LoadScreenTimer[playerid] = -1;
	}

	if(LoadScreenHideTimer[playerid] != -1)
	{
		KillTimer(LoadScreenHideTimer[playerid]);
		LoadScreenHideTimer[playerid] = -1;
	}

	if(pLoadScreenActive[playerid])
	{
		for(new i = 0; i < LOAD_TD_COUNT; i++)
			PlayerTextDrawHide(playerid, LoadTD[playerid][i]);

		pLoadScreenActive[playerid] = false;
	}
	return 1;
}

public LoadScreen_Tick(playerid)
{
	if(!pLoadScreenActive[playerid] || !IsPlayerConnected(playerid))
	{
		HideLoadScreen(playerid);
		return 0;
	}

	pLoadScreenTick[playerid]++;

	new step;
	if(pLoadScreenTick[playerid] < 10)
	{
		step = 0; // tahan di 0 sebentar sebelum mulai naik
	}
	else
	{
		step = 1;
		if(pLoadScreenTick[playerid] % 17 == 0) step = 0; // jeda pendek sesekali
	}

	pLoadScreenProgress[playerid] += step;
	if(pLoadScreenProgress[playerid] > 100) pLoadScreenProgress[playerid] = 100;
	if(pLoadScreenTick[playerid] > 140) pLoadScreenProgress[playerid] = 100;

	if(pLoadScreenTick[playerid] % 40 == 0 && pLoadScreenProgress[playerid] < 100)
	{
		pLoadScreenTip[playerid]++;
		if(pLoadScreenTip[playerid] >= sizeof(LoadScreenTips)) pLoadScreenTip[playerid] = 0;
		PlayerTextDrawSetString(playerid, LoadTD[playerid][LOAD_TD_TIPS_TEXT], LoadScreenTips[pLoadScreenTip[playerid]]);
	}

	UpdateLoadScreen(playerid);

	if(pLoadScreenProgress[playerid] >= 100)
	{
		KillTimer(LoadScreenTimer[playerid]);
		LoadScreenTimer[playerid] = -1;

		LoadScreenHideTimer[playerid] = SetTimerEx("LoadScreen_Hide", 900, false, "i", playerid);
		PlayerPlaySound(playerid, 1057, 0.0, 0.0, 0.0);
	}
	return 1;
}

public LoadScreen_Hide(playerid)
{
	LoadScreenHideTimer[playerid] = -1;
	HideLoadScreen(playerid);
	return 1;
}
