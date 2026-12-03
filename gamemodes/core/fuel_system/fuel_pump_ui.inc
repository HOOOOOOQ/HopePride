/*
 * Gas Pump Panel
 *
 * Panel textdraw ala FiveM saat pemain menekan Y di SPBU statis.
 * Menampilkan isi tangki, estimasi biaya, pilihan ISI PENUH / 20 L /
 * BATAL, dan progress isi berjalan.
 *
 * Logika pengisian (tick +2%, $7/liter, pajak $20 saat penuh) tetap
 * memakai timer lama; modul ini hanya UI + target berhenti.
 */

#if defined _INC_FUEL_PUMP_UI
	#endinput
#endif
#define _INC_FUEL_PUMP_UI

#define FP_PRICE_PER_LITER 7
#define FP_FULL_TAX        20

#define FP_C_PANEL     0x0A1119F0
#define FP_C_ACCENT    0x00C9A7FF
#define FP_C_CARD      0x18232EFF
#define FP_C_TRACK     0x101A24FF
#define FP_C_TEXT      0xEAF2F8FF
#define FP_C_MUTED     0x8A9BB0FF
#define FP_C_DIM       0x5A6B80FF
#define FP_C_DIV       0x223241FF
#define FP_C_DARKTXT   0x07120FFF

#define FPG_BG         0
#define FPG_ACCENT     1
#define FPG_TITLE      2
#define FPG_SUB        3
#define FPG_DIV        4
#define FPG_LBL_TANK   5
#define FPG_TRACK      6
#define FPG_LBL_LEFT   7
#define FPG_LBL_COST   8
#define FPG_LBL_RATE   9
#define FPG_FULL_BG    10
#define FPG_FULL_TXT   11
#define FPG_PART_BG    12
#define FPG_PART_TXT   13
#define FPG_CANCEL_BG  14
#define FPG_CANCEL_TXT 15
#define FPG_HINT       16
#define FPG_COUNT      17

#define FPP_FUEL       0
#define FPP_FILL       1
#define FPP_LEFT       2
#define FPP_COST       3
#define FPP_STATUS     4
#define FPP_COUNT      5

new Text:FPG[FPG_COUNT];
new PlayerText:FPP[MAX_PLAYERS][FPP_COUNT];
new bool:FP_GlobalCreated;
new bool:FP_TDCreated[MAX_PLAYERS];

new bool:FP_Open[MAX_PLAYERS];
new bool:FP_Filling[MAX_PLAYERS];
new FP_Pump[MAX_PLAYERS];
new FP_Veh[MAX_PLAYERS];
new FP_Target[MAX_PLAYERS];

Text:FP_MakeBox(Float:x, Float:y, Float:w, Float:h, color)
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

Text:FP_MakeText(const text[], Float:x, Float:y, Float:sx, Float:sy, color, font, align = 1, outline = 0)
{
	new Text:td = TextDrawCreate(x, y, text);
	TextDrawLetterSize(td, sx, sy);
	TextDrawAlignment(td, align);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, outline);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, font);
	TextDrawSetProportional(td, 1);
	return td;
}

PlayerText:FP_MakePBox(playerid, Float:x, Float:y, Float:w, Float:h, color)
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

PlayerText:FP_MakePText(playerid, const text[], Float:x, Float:y, Float:sx, Float:sy, color, font, align = 1, outline = 0)
{
	new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, text);
	PlayerTextDrawLetterSize(playerid, td, sx, sy);
	PlayerTextDrawAlignment(playerid, td, align);
	PlayerTextDrawColor(playerid, td, color);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, outline);
	PlayerTextDrawBackgroundColor(playerid, td, 255);
	PlayerTextDrawFont(playerid, td, font);
	PlayerTextDrawSetProportional(playerid, td, 1);
	return td;
}

FuelPump_CreateGlobalTD()
{
	if(FP_GlobalCreated) return 1;

	FPG[FPG_BG] = FP_MakeBox(190.0, 130.0, 260.0, 244.0, FP_C_PANEL);
	FPG[FPG_ACCENT] = FP_MakeBox(190.0, 130.0, 260.0, 3.0, FP_C_ACCENT);

	FPG[FPG_TITLE] = FP_MakeText("GAS PUMP", 204.0, 140.0, 0.34, 1.30, FP_C_ACCENT, 2);
	FPG[FPG_SUB] = FP_MakeText("HOPEPRIDE ROLEPLAY  /  SPBU", 204.0, 160.0, 0.115, 0.58, FP_C_DIM, 1);

	FPG[FPG_DIV] = FP_MakeBox(204.0, 174.0, 232.0, 1.0, FP_C_DIV);

	FPG[FPG_LBL_TANK] = FP_MakeText("ISI TANGKI", 204.0, 184.0, 0.13, 0.62, FP_C_MUTED, 1);
	FPG[FPG_TRACK] = FP_MakeBox(204.0, 222.0, 232.0, 10.0, FP_C_TRACK);

	FPG[FPG_LBL_LEFT] = FP_MakeText("SISA TANGKI", 204.0, 242.0, 0.13, 0.62, FP_C_MUTED, 1);
	FPG[FPG_LBL_COST] = FP_MakeText("BIAYA", 204.0, 260.0, 0.13, 0.62, FP_C_MUTED, 1);
	FPG[FPG_LBL_RATE] = FP_MakeText("HARGA / LITER  $7.00", 204.0, 278.0, 0.13, 0.62, FP_C_DIM, 1);

	FPG[FPG_FULL_BG] = FP_MakeBox(204.0, 296.0, 140.0, 30.0, FP_C_ACCENT);
	TextDrawSetSelectable(FPG[FPG_FULL_BG], 1);
	FPG[FPG_FULL_TXT] = FP_MakeText("ISI PENUH", 274.0, 303.0, 0.22, 1.05, FP_C_DARKTXT, 2);

	FPG[FPG_PART_BG] = FP_MakeBox(350.0, 296.0, 86.0, 30.0, FP_C_CARD);
	TextDrawSetSelectable(FPG[FPG_PART_BG], 1);
	FPG[FPG_PART_TXT] = FP_MakeText("20 L", 393.0, 303.0, 0.22, 1.05, FP_C_ACCENT, 2);

	FPG[FPG_CANCEL_BG] = FP_MakeBox(204.0, 332.0, 232.0, 26.0, FP_C_CARD);
	TextDrawSetSelectable(FPG[FPG_CANCEL_BG], 1);
	FPG[FPG_CANCEL_TXT] = FP_MakeText("BATAL", 320.0, 338.0, 0.18, 0.90, FP_C_MUTED, 2);

	FPG[FPG_HINT] = FP_MakeText("BATAL / ESC untuk berhenti mengisi", 204.0, 362.0, 0.10, 0.50, FP_C_DIM, 1);

	FP_GlobalCreated = true;
	return 1;
}

FuelPump_CreatePlayerTD(playerid)
{
	FPP[playerid][FPP_FUEL] = FP_MakePText(playerid, "0 / 100", 204.0, 196.0, 0.48, 1.75, FP_C_TEXT, 2);
	FPP[playerid][FPP_FILL] = FP_MakePBox(playerid, 204.0, 222.0, 0.0, 10.0, FP_C_ACCENT);
	FPP[playerid][FPP_LEFT] = FP_MakePText(playerid, "0 L", 436.0, 242.0, 0.23, 0.95, FP_C_TEXT, 2, 3);
	FPP[playerid][FPP_COST] = FP_MakePText(playerid, "$0", 436.0, 260.0, 0.23, 0.95, FP_C_TEXT, 2, 3);
	FPP[playerid][FPP_STATUS] = FP_MakePText(playerid, "MENGISI BBM...", 320.0, 303.0, 0.22, 1.05, FP_C_ACCENT, 2, 2);

	FP_TDCreated[playerid] = true;
	return 1;
}

FuelPump_Refresh(playerid, vehid)
{
	if(!FP_TDCreated[playerid]) return 1;

	new fuel = 0;
	if(IsValidVehicle(vehid)) fuel = VehicleCore[vehid][vCoreFuel];
	if(fuel < 0) fuel = 0;
	if(fuel > 100) fuel = 100;

	new str[32], value[24];
	format(str, sizeof(str), "%d / 100", fuel);
	PlayerTextDrawSetString(playerid, FPP[playerid][FPP_FUEL], str);

	PlayerTextDrawTextSize(playerid, FPP[playerid][FPP_FILL], fuel * 2.32, 10.0);

	new remaining = 100 - fuel;
	format(value, sizeof(value), "%d L", remaining);
	PlayerTextDrawSetString(playerid, FPP[playerid][FPP_LEFT], value);

	new cost;
	if(FP_Filling[playerid])
		cost = AccountData[playerid][pRefuelingPrice];
	else
		cost = remaining * FP_PRICE_PER_LITER + FP_FULL_TAX;

	format(value, sizeof(value), "$%s", FormatMoney(cost));
	PlayerTextDrawSetString(playerid, FPP[playerid][FPP_COST], value);

	PlayerTextDrawShow(playerid, FPP[playerid][FPP_FUEL]);
	PlayerTextDrawShow(playerid, FPP[playerid][FPP_FILL]);
	PlayerTextDrawShow(playerid, FPP[playerid][FPP_LEFT]);
	PlayerTextDrawShow(playerid, FPP[playerid][FPP_COST]);
	return 1;
}

FuelPump_SetButtons(playerid, bool:visible)
{
	if(visible)
	{
		TextDrawShowForPlayer(playerid, FPG[FPG_FULL_BG]);
		TextDrawShowForPlayer(playerid, FPG[FPG_FULL_TXT]);
		TextDrawShowForPlayer(playerid, FPG[FPG_PART_BG]);
		TextDrawShowForPlayer(playerid, FPG[FPG_PART_TXT]);
		PlayerTextDrawHide(playerid, FPP[playerid][FPP_STATUS]);
	}
	else
	{
		TextDrawHideForPlayer(playerid, FPG[FPG_FULL_BG]);
		TextDrawHideForPlayer(playerid, FPG[FPG_FULL_TXT]);
		TextDrawHideForPlayer(playerid, FPG[FPG_PART_BG]);
		TextDrawHideForPlayer(playerid, FPG[FPG_PART_TXT]);
		PlayerTextDrawShow(playerid, FPP[playerid][FPP_STATUS]);
	}
	return 1;
}

FuelPump_Show(playerid, pumpid, vehid)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return 0;
	if(AccountData[playerid][pDuringRefueling]) return 0;
	if(FP_Open[playerid]) return 0;
	if(vehid == INVALID_VEHICLE_ID) return 0;

	FuelPump_CreateGlobalTD();
	if(!FP_TDCreated[playerid]) FuelPump_CreatePlayerTD(playerid);

	FP_Open[playerid] = true;
	FP_Filling[playerid] = false;
	FP_Pump[playerid] = pumpid;
	FP_Veh[playerid] = vehid;
	FP_Target[playerid] = 100;

	for(new i; i < FPG_COUNT; i++)
		TextDrawShowForPlayer(playerid, FPG[i]);

	FuelPump_Refresh(playerid, vehid);
	FuelPump_SetButtons(playerid, true);

	SelectTextDraw(playerid, FP_C_ACCENT);
	return 1;
}

FuelPump_Hide(playerid)
{
	if(!FP_Open[playerid]) return 1;

	FP_Open[playerid] = false;
	FP_Filling[playerid] = false;
	FP_Target[playerid] = 100;

	if(FP_GlobalCreated)
	{
		for(new i; i < FPG_COUNT; i++)
			TextDrawHideForPlayer(playerid, FPG[i]);
	}
	if(FP_TDCreated[playerid])
	{
		for(new i; i < FPP_COUNT; i++)
			PlayerTextDrawHide(playerid, FPP[playerid][i]);
	}

	CancelSelectTextDraw(playerid);
	return 1;
}

FuelPump_Start(playerid, target)
{
	new pumpid = FP_Pump[playerid];
	new vehid = FP_Veh[playerid];

	if(vehid == INVALID_VEHICLE_ID || !IsValidVehicle(vehid))
		return FuelPump_Hide(playerid);

	if(GetEngineStatus(vehid))
	{
		FuelPump_Hide(playerid);
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mematikan mesin terlebih dahulu!");
	}
	if(AccountData[playerid][pHoldingFuelCan])
	{
		FuelPump_Hide(playerid);
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Simpan jerigen terlebih dahulu!");
	}
	if(AccountData[playerid][pMoney] < 1)
	{
		FuelPump_Hide(playerid);
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	}
	if(VehicleCore[vehid][vCoreFuel] >= 100)
	{
		FuelPump_Hide(playerid);
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Bahan bakar kendaraan anda masih penuh!");
	}

	if(target <= VehicleCore[vehid][vCoreFuel]) target = 100;
	if(target > 100) target = 100;

	new gplstr[128];
	FP_Target[playerid] = target;
	FP_Filling[playerid] = true;
	AccountData[playerid][pDuringRefueling] = true;
	ApplyAnimation(playerid, "CAMERA", "camstnd_lkabt", 4.33, true, false, false, false, 0, true);

	format(gplstr, sizeof(gplstr), "Tekan "GREEN"Y "WHITE"untuk membatalkan mengisi bahan bakar\nHarga: "DARKGREEN"$%s", FormatMoney(AccountData[playerid][pRefuelingPrice]));
	UpdateDynamic3DTextLabelText(g_GasPumpLabel[playerid][pumpid], Y_WHITE, gplstr);

	format(gplstr, sizeof(gplstr), "%d persen", VehicleCore[vehid][vCoreFuel]);
	if(DestroyDynamic3DTextLabel(g_GasProgressLabel[playerid]))
		g_GasProgressLabel[playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
	g_GasProgressLabel[playerid] = CreateDynamic3DTextLabel(gplstr, Y_WHITE, 0.0, 0.0, 1.10, 5.0, INVALID_PLAYER_ID, vehid, 0, 0, 0, playerid, 5.0, -1, 0);
	Streamer_Update(playerid, STREAMER_TYPE_3D_TEXT_LABEL);

	AccountData[playerid][pInGas] = pumpid;
	AccountData[playerid][pTempVehID] = vehid;
	pRefuelingTimer[playerid] = true;

	PlayerPlaySound(playerid, 4203, 0.0, 0.0, 0.0);

	FuelPump_SetButtons(playerid, false);
	FuelPump_Refresh(playerid, vehid);
	return 1;
}

ptask FuelPumpWatch[250](playerid)
{
	if(!FP_Open[playerid]) return 1;

	if(FP_Filling[playerid])
	{
		if(!AccountData[playerid][pDuringRefueling])
		{
			FuelPump_Hide(playerid);
			return 1;
		}

		new vid = AccountData[playerid][pTempVehID];
		if(IsValidVehicle(vid))
		{
			/* target 100 dibiarkan selesai lewat timer (termasuk pajak) */
			if(FP_Target[playerid] < 100 && VehicleCore[vid][vCoreFuel] >= FP_Target[playerid])
				AccountData[playerid][pDuringRefueling] = false;

			FuelPump_Refresh(playerid, vid);
		}
		return 1;
	}

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || GasPump_Nearest(playerid) == -1)
		FuelPump_Hide(playerid);
	return 1;
}

hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	if(!FP_Open[playerid]) return 0;

	if(clickedid == INVALID_TEXT_DRAW)
	{
		if(FP_Filling[playerid])
			AccountData[playerid][pDuringRefueling] = false;

		FuelPump_Hide(playerid);
		return 1;
	}

	if(clickedid == FPG[FPG_FULL_BG])
	{
		FuelPump_Start(playerid, 100);
		return 1;
	}
	if(clickedid == FPG[FPG_PART_BG])
	{
		new vehid = FP_Veh[playerid];
		new target = 100;
		if(IsValidVehicle(vehid)) target = VehicleCore[vehid][vCoreFuel] + 20;
		FuelPump_Start(playerid, target);
		return 1;
	}
	if(clickedid == FPG[FPG_CANCEL_BG])
	{
		if(FP_Filling[playerid])
			AccountData[playerid][pDuringRefueling] = false;
		FuelPump_Hide(playerid);
		return 1;
	}
	return 0;
}

hook OnPlayerConnect(playerid)
{
	FP_Open[playerid] = false;
	FP_Filling[playerid] = false;
	FP_TDCreated[playerid] = false;
	FP_Pump[playerid] = -1;
	FP_Veh[playerid] = INVALID_VEHICLE_ID;
	FP_Target[playerid] = 100;
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	#pragma unused reason
	FP_Open[playerid] = false;
	FP_Filling[playerid] = false;
	FP_Pump[playerid] = -1;
	FP_Veh[playerid] = INVALID_VEHICLE_ID;
	return 1;
}
