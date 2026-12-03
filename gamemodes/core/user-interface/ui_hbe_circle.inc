/*
 * HBE Circle Bar
 *
 * Alternatif tampilan HBE: 5 bar horizontal di tengah bawah layar
 * (health, armor, hunger, thirst, stress). Tiap bar punya ikon,
 * angka nilai, dan fill yang lebarnya mengikuti persentase stat.
 * Dipilih lewat command /hbe (dialog 2 pilihan).
 *
 * Textdraw dibuat lazily saat pertama kali dipakai supaya pemain
 * yang tetap memakai HBE bawaan tidak menanggung 25 player TD.
 */

#if defined _INC_UI_HBE_CIRCLE
	#endinput
#endif
#define _INC_UI_HBE_CIRCLE

#define HBEC_STATS          5

#define HBEC_BAR_Y          426.0
#define HBEC_BAR_H          18.0
#define HBEC_FILL_Y         430.0
#define HBEC_FILL_H         10.0
#define HBEC_VALUE_Y        429.0

/* index textdraw */
#define HBEC_BAR_BASE       0
#define HBEC_FILL_BASE      5
#define HBEC_ICON_HEALTH    10
#define HBEC_ICON_ARMOR_A   11
#define HBEC_ICON_ARMOR_B   12
#define HBEC_ICON_ARMOR_C   13
#define HBEC_ICON_HUNGER_A  14
#define HBEC_ICON_HUNGER_B  15
#define HBEC_ICON_THIRST_A  16
#define HBEC_ICON_THIRST_B  17
#define HBEC_ICON_STRESS_A  18
#define HBEC_ICON_STRESS_B  19
#define HBEC_VALUE_BASE     20
#define HBEC_COUNT          (HBEC_VALUE_BASE + HBEC_STATS) /* 25 */

new PlayerText:PHBEC[MAX_PLAYERS][HBEC_COUNT];
new bool:HBEC_Created[MAX_PLAYERS];

/* geometri bar sesuai desain */
new const Float:HBEC_BarX[HBEC_STATS] = { 239.0, 273.0, 306.0, 340.0, 374.0 };
new const Float:HBEC_BarW[HBEC_STATS] = { 33.0, 32.0, 33.0, 33.0, 30.0 };
new const Float:HBEC_FillX[HBEC_STATS] = { 241.0, 275.0, 308.0, 342.0, 376.0 };
new const Float:HBEC_ValX[HBEC_STATS] = { 258.0, 291.0, 325.0, 359.0, 392.0 };

/* warna bar (0xRRGGBBAA) */
new const HBEC_BarColor[HBEC_STATS] =
{
	0xFF0000FF, /* health - merah */
	0xB0C4DEFF, /* armor  - biru muda */
	0xFF8C00FF, /* hunger - oranye */
	0x00FFFFFF, /* thirst - cyan */
	0x8A2BE2FF  /* stress - violet */
};

/* warna fill (versi lebih gelap dari bar, 0xRRGGBBAA) */
new const HBEC_FillColor[HBEC_STATS] =
{
	0x800000FF, /* health - maroon */
	0x708090FF, /* armor  - slate gray */
	0xB8860BFF, /* hunger - dark goldenrod */
	0x008080FF, /* thirst - teal */
	0x4B0082FF  /* stress - indigo */
};

#define HBEC_COL_VALUE      0xF5FFFAFF

/* ------------------------------------------------------------------ */
/* textdraw helper                                                     */
/* ------------------------------------------------------------------ */

PlayerText:HBEC_MakeBox(playerid, Float:x, Float:y, Float:w, Float:h, color)
{
	new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, td, w, h);
	PlayerTextDrawAlignment(playerid, td, 1);
	PlayerTextDrawColor(playerid, td, color);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawBackgroundColor(playerid, td, 255);
	PlayerTextDrawFont(playerid, td, 4);
	PlayerTextDrawSetProportional(playerid, td, 1);
	return td;
}

/* ------------------------------------------------------------------ */
/* creation                                                            */
/* ------------------------------------------------------------------ */

CreateHBECircleTD(playerid)
{
	if(HBEC_Created[playerid]) return 1;

	/* 0..4 - background bar */
	for(new s; s < HBEC_STATS; s++)
	{
		PHBEC[playerid][HBEC_BAR_BASE + s] =
			HBEC_MakeBox(playerid, HBEC_BarX[s], HBEC_BAR_Y, HBEC_BarW[s], HBEC_BAR_H, HBEC_BarColor[s]);
	}

	/* 5..9 - box isi bar */
	for(new s; s < HBEC_STATS; s++)
	{
		PHBEC[playerid][HBEC_FILL_BASE + s] =
			HBEC_MakeBox(playerid, HBEC_FillX[s], HBEC_FILL_Y, 14.0, HBEC_FILL_H, HBEC_FillColor[s]);
	}

	/* 10 - ikon health */
	PHBEC[playerid][HBEC_ICON_HEALTH] = CreatePlayerTextDraw(playerid, 245.000, 432.000, "HUD:radar_girlfriend");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 4.000, 6.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 0x800000FF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_HEALTH], 1);

	/* 11..13 - ikon armor */
	PHBEC[playerid][HBEC_ICON_ARMOR_A] = CreatePlayerTextDraw(playerid, 280.000, 433.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 3.000, 5.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 0xFFFFFFFF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_A], 1);

	PHBEC[playerid][HBEC_ICON_ARMOR_B] = CreatePlayerTextDraw(playerid, 278.000, 432.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 3.000, 5.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 0xFFFFFFFF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_B], 1);

	PHBEC[playerid][HBEC_ICON_ARMOR_C] = CreatePlayerTextDraw(playerid, 282.000, 432.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 3.000, 5.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 0xFFFFFFFF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_ARMOR_C], 1);

	/* 14..15 - ikon hunger */
	PHBEC[playerid][HBEC_ICON_HUNGER_A] = CreatePlayerTextDraw(playerid, 306.000, 416.000, ".");
	PlayerTextDrawLetterSize(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 2.299, 2.500);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 0xFF8C00FF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 150);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 1);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_A], 1);

	PHBEC[playerid][HBEC_ICON_HUNGER_B] = CreatePlayerTextDraw(playerid, 306.000, 419.000, ".");
	PlayerTextDrawLetterSize(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 2.299, 2.500);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 0xFF8C00FF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 150);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 1);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_HUNGER_B], 1);

	/* 16..17 - ikon thirst */
	PHBEC[playerid][HBEC_ICON_THIRST_A] = CreatePlayerTextDraw(playerid, 347.000, 433.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 4.000, 6.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 0x00FFFFFF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_THIRST_A], 1);

	PHBEC[playerid][HBEC_ICON_THIRST_B] = CreatePlayerTextDraw(playerid, 348.000, 431.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 1.000, 4.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 0x00FFFFFF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_THIRST_B], 1);

	/* 18..19 - ikon stress */
	PHBEC[playerid][HBEC_ICON_STRESS_A] = CreatePlayerTextDraw(playerid, 378.000, 434.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 10.000, 6.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 0x8A2BE2FF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_STRESS_A], 1);

	PHBEC[playerid][HBEC_ICON_STRESS_B] = CreatePlayerTextDraw(playerid, 381.000, 431.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 4.000, 4.000);
	PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 1);
	PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 0x8A2BE2FF);
	PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 0);
	PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 0);
	PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 255);
	PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 4);
	PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_ICON_STRESS_B], 1);

	/* 20..24 - angka nilai */
	for(new s; s < HBEC_STATS; s++)
	{
		PHBEC[playerid][HBEC_VALUE_BASE + s] = CreatePlayerTextDraw(playerid, HBEC_ValX[s], HBEC_VALUE_Y, "100");
		PlayerTextDrawLetterSize(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], 0.200, 1.200);
		PlayerTextDrawAlignment(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], 1);
		PlayerTextDrawColor(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], HBEC_COL_VALUE);
		PlayerTextDrawSetShadow(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], 0);
		PlayerTextDrawSetOutline(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], 0);
		PlayerTextDrawBackgroundColor(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], 150);
		PlayerTextDrawFont(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], 1);
		PlayerTextDrawSetProportional(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], 1);
	}

	HBEC_Created[playerid] = true;
	return 1;
}

HBECircle_Ensure(playerid)
{
	if(!HBEC_Created[playerid]) CreateHBECircleTD(playerid);
	return 1;
}

/* ------------------------------------------------------------------ */
/* visibility                                                          */
/* ------------------------------------------------------------------ */

HBECircle_Show(playerid)
{
	HBECircle_Ensure(playerid);

	for(new i; i < HBEC_COUNT; i++)
		PlayerTextDrawShow(playerid, PHBEC[playerid][i]);

	return 1;
}

HBECircle_Hide(playerid)
{
	if(!HBEC_Created[playerid]) return 1;

	for(new i; i < HBEC_COUNT; i++)
		PlayerTextDrawHide(playerid, PHBEC[playerid][i]);

	return 1;
}

HBECircle_Update(playerid)
{
	if(HBEStyle[playerid] != HBE_STYLE_CIRCLE) return 1;
	if(!HBEC_Created[playerid]) return 1;
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return 1;

	new Float:health, Float:armor;
	GetPlayerHealth(playerid, health);
	GetPlayerArmour(playerid, armor);

	new values[HBEC_STATS];
	values[0] = floatround(health);
	values[1] = floatround(armor);
	values[2] = AccountData[playerid][pHunger];
	values[3] = AccountData[playerid][pThirst];
	values[4] = AccountData[playerid][pStress];

	new str[8];
	for(new s; s < HBEC_STATS; s++)
	{
		new amount = values[s];
		if(amount < 0) amount = 0;
		if(amount > 100) amount = 100;

		format(str, sizeof(str), "%d", amount);
		PlayerTextDrawSetString(playerid, PHBEC[playerid][HBEC_VALUE_BASE + s], str);
	}

	if(!HBETDHidden[playerid])
	{
		for(new i; i < HBEC_COUNT; i++)
			PlayerTextDrawShow(playerid, PHBEC[playerid][i]);
	}
	return 1;
}

/* ------------------------------------------------------------------ */
/* style switch                                                        */
/* ------------------------------------------------------------------ */

HBEStyle_Set(playerid, style)
{
	if(style != HBE_STYLE_DEFAULT && style != HBE_STYLE_CIRCLE && style != HBE_STYLE_AGUSSAMP && style != HBE_STYLE_HOPEPRIDE) return 0;

	if(style == HBE_STYLE_CIRCLE) HBECircle_Ensure(playerid);
	if(style == HBE_STYLE_AGUSSAMP) HBEA_Ensure(playerid);
	if(style == HBE_STYLE_HOPEPRIDE) HBEN_Ensure(playerid);

	for(new i; i < 20; i++)
		TextDrawHideForPlayer(playerid, HBE[i]);

	for(new i; i < 10; i++)
		PlayerTextDrawHide(playerid, PHBE[playerid][i]);

	HBECircle_Hide(playerid);
	HBEA_Hide(playerid);
	HBEN_Hide(playerid);

	HBEStyle[playerid] = style;

	if(!HBETDHidden[playerid])
	{
		ShowHBETD(playerid);

		if(style == HBE_STYLE_CIRCLE)
			HBECircle_Update(playerid);
		if(style == HBE_STYLE_AGUSSAMP)
			HBEA_Update(playerid);
	}
	return 1;
}

/* ------------------------------------------------------------------ */
/* command & dialog                                                    */
/* ------------------------------------------------------------------ */

YCMD:hbe(playerid, params[], help)
{
	#pragma unused params, help

	if(!AccountData[playerid][IsLoggedIn])
		return 1;

	Dialog_Show(playerid, "HBEStyleMenu", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Tampilan HBE",
		"HBE bawaan server\nHBE circle bar\nHBE AgusSamp (panel mini)\nHBE HopePride", "Pilih", "Batal");
	return 1;
}

Dialog:HBEStyleMenu(playerid, response, listitem, inputtext[])
{
	#pragma unused inputtext

	if(!response) return 1;

	switch(listitem)
	{
		case 0:
		{
			HBEStyle_Set(playerid, HBE_STYLE_DEFAULT);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tampilan HBE diganti ke HBE bawaan server.");
		}
		case 1:
		{
			HBEStyle_Set(playerid, HBE_STYLE_CIRCLE);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tampilan HBE diganti ke HBE circle bar.");
		}
		case 2:
		{
			HBEStyle_Set(playerid, HBE_STYLE_AGUSSAMP);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tampilan HBE diganti ke HBE AgusSamp.");
		}
		case 3:
		{
			HBEStyle_Set(playerid, HBE_STYLE_HOPEPRIDE);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tampilan HBE diganti ke HBE HopePride.");
		}
	}
	return 1;
}
