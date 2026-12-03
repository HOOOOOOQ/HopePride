/*
 * Circuit Override - ATM hacking minigame
 * File textdraw: pembuatan, penampilan, penyembunyian, dan render board.
 *
 * Variabel state (AH* board/user) dan define palette ada di
 * systems_atm_hack.inc yang meng-include file ini lebih dulu.
 */

#if defined _atm_hack_td_included
	#endinput
#endif
#define _atm_hack_td_included

#include <YSI_Coding\y_hooks>

/* chrome */
new Text:AHPanel;
new Text:AHHead;
new Text:AHLogoBox;
new Text:AHLogoGlyph;
new Text:AHBrand;
new Text:AHBrandSub;
new Text:AHStatusPill;
new Text:AHStatus;
new Text:AHTitle;
new Text:AHSubtitle;
new Text:AHAtmId;
new Text:AHStatBox[3];
new Text:AHStatLabel[3];
new Text:AHStatValue[3];
new Text:AHGame;
new Text:AHGameTitle;
new Text:AHGameHint;
new Text:AHHelp;
new Text:AHProgBg;
new Text:AHProgFill;
new Text:AHProgLabelL;
new Text:AHProgLabelR;
new Text:AHMessage;
new Text:AHBtnStartBox;
new Text:AHBtnStartTxt;
new Text:AHBtnResetBox;
new Text:AHBtnResetTxt;
new Text:AHBtnCloseBox;
new Text:AHBtnCloseTxt;
new Text:AHFootL;
new Text:AHFootR;
new Text:AHStartLbl;
new Text:AHFinishLbl;

/* board */
new Text:AHCell[AH_CELLS];
new Text:AHHub[AH_CELLS];
new Text:AHArm[AH_CELLS][4];

/* ------------------------------------------------------------------ */
/* textdraw helpers                                                    */
/* ------------------------------------------------------------------ */

Text:AH_MakeBox(Float:x, Float:y, Float:w, Float:h, color)
{
	new Text:td = TextDrawCreate(x, y, "LD_SPAC:white");
	TextDrawTextSize(td, w, h);
	TextDrawAlignment(td, 1);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, 4);
	TextDrawSetProportional(td, 1);
	return td;
}

Text:AH_MakeText(Float:x, Float:y, const str[], color, font, Float:sx, Float:sy, align)
{
	new Text:td = TextDrawCreate(x, y, str);
	TextDrawLetterSize(td, sx, sy);
	TextDrawAlignment(td, align);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, font);
	TextDrawSetProportional(td, 1);
	return td;
}

/* ------------------------------------------------------------------ */
/* creation                                                            */
/* ------------------------------------------------------------------ */

CreateAtmHackTD()
{
	/* frame */
	AHPanel = AH_MakeBox(140.0, 52.0, 360.0, 386.0, AH_BG);
	AHHead = AH_MakeBox(140.0, 52.0, 360.0, 34.0, AH_HEAD);
	AHLogoBox = AH_MakeBox(148.0, 60.0, 20.0, 20.0, AH_ACCENT);
	AHLogoGlyph = AH_MakeText(158.0, 64.0, "S", AH_WHITE, 2, 0.20, 0.85, 2);
	AHBrand = AH_MakeText(174.0, 59.0, "STARLINE RP", AH_TEXT, 2, 0.105, 0.44, 1);
	AHBrandSub = AH_MakeText(174.0, 68.0, "CIRCUIT OVERRIDE SYSTEM", AH_MUTED, 1, 0.088, 0.42, 1);

	AHStatusPill = AH_MakeBox(430.0, 60.0, 62.0, 14.0, 0x382B1DFF);
	AHStatus = AH_MakeText(461.0, 63.5, "STANDBY", AH_YELLOW, 1, 0.090, 0.42, 2);

	AHTitle = AH_MakeText(152.0, 92.0, "NETWORK BYPASS", AH_TEXT, 2, 0.26, 0.95, 1);
	AHSubtitle = AH_MakeText(152.0, 106.0, "Hubungkan jalur energi menuju terminal utama.", AH_MUTED, 1, 0.095, 0.44, 1);
	AHAtmId = AH_MakeText(488.0, 94.0, "ATM-000 / SECURE", AH_MUTED, 1, 0.088, 0.42, 3);

	for(new i; i < 3; i++)
	{
		AHStatBox[i] = AH_MakeBox(152.0 + i * 114.0, 116.0, 106.0, 34.0, AH_CARD);
	}

	AHStatLabel[0] = AH_MakeText(160.0, 121.0, "TIME LEFT", AH_MUTED, 1, 0.088, 0.42, 1);
	AHStatLabel[1] = AH_MakeText(274.0, 121.0, "ATTEMPTS", AH_MUTED, 1, 0.088, 0.42, 1);
	AHStatLabel[2] = AH_MakeText(388.0, 121.0, "CONNECTION", AH_MUTED, 1, 0.088, 0.42, 1);

	AHStatValue[0] = AH_MakeText(160.0, 131.0, "00:45", AH_RED, 2, 0.24, 0.88, 1);
	AHStatValue[1] = AH_MakeText(274.0, 131.0, "3 / 3", AH_TEXT, 2, 0.24, 0.88, 1);
	AHStatValue[2] = AH_MakeText(388.0, 131.0, "0%", AH_TEXT, 2, 0.24, 0.88, 1);

	/* game area */
	AHGame = AH_MakeBox(152.0, 158.0, 336.0, 206.0, AH_GAME);
	AHGameTitle = AH_MakeText(160.0, 164.0, "CIRCUIT BOARD", AH_TEXT, 2, 0.085, 0.38, 1);
	AHGameHint = AH_MakeText(480.0, 166.0, "CLICK TO ROTATE", AH_MUTED, 1, 0.082, 0.38, 3);
	AHHelp = AH_MakeText(320.0, 351.0, "Putar setiap jalur untuk membentuk koneksi START -> FINISH.", AH_DIM, 1, 0.085, 0.40, 2);

	/* board: cell box lalu arm lalu hub supaya tumpukan benar */
	for(new i; i < AH_CELLS; i++)
	{
		new Float:cx = AH_BOARD_X + (i % 4) * AH_CELL_STEP;
		new Float:cy = AH_BOARD_Y + (i / 4) * AH_CELL_STEP;

		AHCell[i] = AH_MakeBox(cx, cy, AH_CELL_SIZE, AH_CELL_SIZE, AH_CELLBG);
		TextDrawSetSelectable(AHCell[i], true);

		AHArm[i][0] = AH_MakeBox(cx + 17.5, cy + 2.0, 3.0, 15.0, AH_PIPE);
		AHArm[i][1] = AH_MakeBox(cx + 21.0, cy + 17.5, 15.0, 3.0, AH_PIPE);
		AHArm[i][2] = AH_MakeBox(cx + 17.5, cy + 21.0, 3.0, 15.0, AH_PIPE);
		AHArm[i][3] = AH_MakeBox(cx + 2.0, cy + 17.5, 15.0, 3.0, AH_PIPE);

		AHHub[i] = AH_MakeBox(cx + 16.0, cy + 16.0, 6.0, 6.0, AH_HUB);
	}

	AHStartLbl = AH_MakeText(AH_BOARD_X + 3.0, AH_BOARD_Y + 2.0, "START", AH_GREEN, 1, 0.075, 0.34, 1);
	AHFinishLbl = AH_MakeText(365.0 + 35.0, 309.0 + 2.0, "FINISH", AH_YELLOW, 1, 0.075, 0.34, 3);

	/* progress */
	AHProgBg = AH_MakeBox(152.0, 372.0, 336.0, 6.0, 0x263247FF);
	AHProgFill = AH_MakeBox(152.0, 372.0, 0.5, 6.0, AH_PATH);
	AHProgLabelL = AH_MakeText(152.0, 381.0, "NETWORK CONNECTION", AH_MUTED, 1, 0.082, 0.38, 1);
	AHProgLabelR = AH_MakeText(488.0, 381.0, "0 / 16", AH_MUTED, 1, 0.082, 0.38, 3);

	AHMessage = AH_MakeText(320.0, 390.0, "Tekan START SYSTEM untuk memulai puzzle.", AH_MUTED, 1, 0.090, 0.42, 2);

	/* buttons */
	AHBtnStartBox = AH_MakeBox(152.0, 400.0, 210.0, 16.0, AH_ACCENT);
	TextDrawSetSelectable(AHBtnStartBox, true);
	AHBtnStartTxt = AH_MakeText(257.0, 404.5, "START SYSTEM", AH_WHITE, 1, 0.080, 0.38, 2);

	AHBtnResetBox = AH_MakeBox(370.0, 400.0, 66.0, 16.0, 0x253148FF);
	TextDrawSetSelectable(AHBtnResetBox, true);
	AHBtnResetTxt = AH_MakeText(403.0, 404.5, "RESET", AH_TEXT, 1, 0.090, 0.42, 2);

	AHBtnCloseBox = AH_MakeBox(442.0, 400.0, 46.0, 16.0, 0x2A1B22FF);
	TextDrawSetSelectable(AHBtnCloseBox, true);
	AHBtnCloseTxt = AH_MakeText(465.0, 404.5, "TUTUP", AH_RED, 1, 0.082, 0.38, 2);

	/* footer */
	AHFootL = AH_MakeText(152.0, 424.0, "STARLINE SECURITY TECHNOLOGY", AH_DIM, 1, 0.082, 0.38, 1);
	AHFootR = AH_MakeText(488.0, 424.0, "ROLEPLAY MINIGAME", AH_DIM, 1, 0.082, 0.38, 3);

	AHPieces = 1;
	SetTimer("AtmHack_Tick", 1000, true);
	return 1;
}

AtmHack_RenderBoard(playerid)
{
	new seen[AH_CELLS];
	new mask, count;
	new str[32];

	AtmHack_Flood(seen);

	for(new i; i < AH_CELLS; i++)
	{
		if(seen[i]) count++;

		mask = AtmHack_GetMask(i);

		for(new b; b < 4; b++)
		{
			if(mask & (1 << b))
			{
				TextDrawColor(AHArm[i][b], seen[i] ? AH_PATH : AH_PIPE);
				TextDrawShowForPlayer(playerid, AHArm[i][b]);
			}
			else
			{
				TextDrawHideForPlayer(playerid, AHArm[i][b]);
			}
		}

		TextDrawColor(AHHub[i], seen[i] ? AH_HUB : 0x1B2840FF);
	}

	format(str, sizeof(str), "%d%%", count * 100 / AH_CELLS);
	TextDrawSetString(AHStatValue[2], str);

	format(str, sizeof(str), "%d / %d", count, AH_CELLS);
	TextDrawSetString(AHProgLabelR, str);

	TextDrawTextSize(AHProgFill, (count == 0) ? 0.5 : 336.0 * float(count) / float(AH_CELLS), 6.0);

	return 1;
}

/* ------------------------------------------------------------------ */
/* ui state                                                            */
/* ------------------------------------------------------------------ */

AtmHack_SetStatus(const label[], color)
{
	TextDrawSetString(AHStatus, label);
	TextDrawColor(AHStatus, color);
}

AtmHack_SetMessage(const msg[])
{
	TextDrawSetString(AHMessage, msg);
}

AtmHack_Close(playerid)
{
	TextDrawHideForPlayer(playerid, AHPanel);
	TextDrawHideForPlayer(playerid, AHHead);
	TextDrawHideForPlayer(playerid, AHLogoBox);
	TextDrawHideForPlayer(playerid, AHLogoGlyph);
	TextDrawHideForPlayer(playerid, AHBrand);
	TextDrawHideForPlayer(playerid, AHBrandSub);
	TextDrawHideForPlayer(playerid, AHStatusPill);
	TextDrawHideForPlayer(playerid, AHStatus);
	TextDrawHideForPlayer(playerid, AHTitle);
	TextDrawHideForPlayer(playerid, AHSubtitle);
	TextDrawHideForPlayer(playerid, AHAtmId);
	TextDrawHideForPlayer(playerid, AHGame);
	TextDrawHideForPlayer(playerid, AHGameTitle);
	TextDrawHideForPlayer(playerid, AHGameHint);
	TextDrawHideForPlayer(playerid, AHHelp);
	TextDrawHideForPlayer(playerid, AHProgBg);
	TextDrawHideForPlayer(playerid, AHProgFill);
	TextDrawHideForPlayer(playerid, AHProgLabelL);
	TextDrawHideForPlayer(playerid, AHProgLabelR);
	TextDrawHideForPlayer(playerid, AHMessage);
	TextDrawHideForPlayer(playerid, AHBtnStartBox);
	TextDrawHideForPlayer(playerid, AHBtnStartTxt);
	TextDrawHideForPlayer(playerid, AHBtnResetBox);
	TextDrawHideForPlayer(playerid, AHBtnResetTxt);
	TextDrawHideForPlayer(playerid, AHBtnCloseBox);
	TextDrawHideForPlayer(playerid, AHBtnCloseTxt);
	TextDrawHideForPlayer(playerid, AHFootL);
	TextDrawHideForPlayer(playerid, AHFootR);
	TextDrawHideForPlayer(playerid, AHStartLbl);
	TextDrawHideForPlayer(playerid, AHFinishLbl);

	for(new i; i < 3; i++)
	{
		TextDrawHideForPlayer(playerid, AHStatBox[i]);
		TextDrawHideForPlayer(playerid, AHStatLabel[i]);
		TextDrawHideForPlayer(playerid, AHStatValue[i]);
	}

	for(new i; i < AH_CELLS; i++)
	{
		TextDrawHideForPlayer(playerid, AHCell[i]);
		TextDrawHideForPlayer(playerid, AHHub[i]);

		for(new b; b < 4; b++) TextDrawHideForPlayer(playerid, AHArm[i][b]);
	}

	ShowHBETD(playerid);
	ShowRadioVoiceInfoTD(playerid);
	ShowServerNameTD(playerid);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) ShowSpeedoTD(playerid);

	CancelSelectTextDraw(playerid);

	AHUser = INVALID_PLAYER_ID;
	AHActive = false;
	AHLocked = false;
	AHTime = 0;
	AHAttempts = AH_ATTEMPTS;
	AHCloseAt = 0;
	return 1;
}

AtmHack_Show(playerid, atmtype)
{
	AHUser = playerid;
	AHActive = false;
	AHLocked = false;
	AHTime = AH_TIME;
	AHAttempts = AH_ATTEMPTS;
	AHCloseAt = 0;

	AtmHack_NewPuzzle();

	HideHBETD(playerid);
	HideRadioVoiceInfoTD(playerid);
	HideServerNameTD(playerid);
	HideSpeedoTD(playerid);

	/* chrome */
	TextDrawShowForPlayer(playerid, AHPanel);
	TextDrawShowForPlayer(playerid, AHHead);
	TextDrawShowForPlayer(playerid, AHLogoBox);
	TextDrawShowForPlayer(playerid, AHLogoGlyph);
	TextDrawShowForPlayer(playerid, AHBrand);
	TextDrawShowForPlayer(playerid, AHBrandSub);
	TextDrawShowForPlayer(playerid, AHStatusPill);
	TextDrawShowForPlayer(playerid, AHStatus);
	TextDrawShowForPlayer(playerid, AHTitle);
	TextDrawShowForPlayer(playerid, AHSubtitle);
	TextDrawShowForPlayer(playerid, AHAtmId);
	TextDrawShowForPlayer(playerid, AHGame);
	TextDrawShowForPlayer(playerid, AHGameTitle);
	TextDrawShowForPlayer(playerid, AHGameHint);
	TextDrawShowForPlayer(playerid, AHHelp);
	TextDrawShowForPlayer(playerid, AHProgBg);
	TextDrawShowForPlayer(playerid, AHProgFill);
	TextDrawShowForPlayer(playerid, AHProgLabelL);
	TextDrawShowForPlayer(playerid, AHProgLabelR);
	TextDrawShowForPlayer(playerid, AHMessage);
	TextDrawShowForPlayer(playerid, AHBtnStartBox);
	TextDrawShowForPlayer(playerid, AHBtnStartTxt);
	TextDrawShowForPlayer(playerid, AHBtnResetBox);
	TextDrawShowForPlayer(playerid, AHBtnResetTxt);
	TextDrawShowForPlayer(playerid, AHBtnCloseBox);
	TextDrawShowForPlayer(playerid, AHBtnCloseTxt);
	TextDrawShowForPlayer(playerid, AHFootL);
	TextDrawShowForPlayer(playerid, AHFootR);
	TextDrawShowForPlayer(playerid, AHStartLbl);
	TextDrawShowForPlayer(playerid, AHFinishLbl);

	for(new i; i < 3; i++)
	{
		TextDrawShowForPlayer(playerid, AHStatBox[i]);
		TextDrawShowForPlayer(playerid, AHStatLabel[i]);
		TextDrawShowForPlayer(playerid, AHStatValue[i]);
	}

	for(new i; i < AH_CELLS; i++)
	{
		TextDrawShowForPlayer(playerid, AHCell[i]);
		TextDrawShowForPlayer(playerid, AHHub[i]);
	}

	AtmHack_SetStatus("STANDBY", AH_YELLOW);
	TextDrawSetString(AHStatValue[0], "00:45");
	TextDrawSetString(AHStatValue[1], "3 / 3");

	if(atmtype < 0) TextDrawSetString(AHAtmId, "BANK POINT / SECURE");
	else
	{
		new str[32];
		format(str, sizeof(str), "ATM-%03d / SECURE", atmtype);
		TextDrawSetString(AHAtmId, str);
	}

	AtmHack_SetMessage("Tekan START SYSTEM untuk memulai puzzle.");
	AtmHack_RenderBoard(playerid);

	SelectTextDraw(playerid, 0x806AFFAA);
	return 1;
}
