/* ALPR - Automatic License Plate Recognition */

#define ALPR_MAX_RANGE      30.0
#define ALPR_MIN_DOT        0.55
#define ALPR_SCAN_TICKS     2
#define ALPR_TD_COUNT       28

#define ALPR_STAGE_IDLE     0
#define ALPR_STAGE_SCAN     1
#define ALPR_STAGE_DONE     2

new PlayerText:AlprTD[MAX_PLAYERS][ALPR_TD_COUNT];
new bool:pAlprActive[MAX_PLAYERS];
new pAlprTimer[MAX_PLAYERS] = {-1, ...};
new pAlprTarget[MAX_PLAYERS];
new pAlprStage[MAX_PLAYERS];
new pAlprScanTick[MAX_PLAYERS];
new pAlprOwner[MAX_PLAYERS][MAX_PLAYER_NAME + 1];

forward ALPR_Tick(playerid);
forward ALPR_OnOwnerLoaded(playerid, veh);

CreateALPRTD(playerid)
{
	AlprTD[playerid][0] = CreatePlayerTextDraw(playerid, 470.000, 190.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][0], 120.000, 60.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][0], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][0], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][0], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][0], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][0], 1);

	AlprTD[playerid][1] = CreatePlayerTextDraw(playerid, 451.000, 176.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][1], 40.000, 88.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][1], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][1], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][1], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][1], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][1], 1);

	AlprTD[playerid][2] = CreatePlayerTextDraw(playerid, 569.000, 176.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][2], 40.000, 88.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][2], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][2], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][2], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][2], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][2], 1);

	AlprTD[playerid][3] = CreatePlayerTextDraw(playerid, 470.000, 216.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][3], 35.000, 27.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][3], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][3], 0xB17AFFFF);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][3], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][3], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][3], 1);

	AlprTD[playerid][4] = CreatePlayerTextDraw(playerid, 512.000, 216.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][4], 35.000, 27.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][4], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][4], -16776961);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][4], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][4], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][4], 1);

	AlprTD[playerid][5] = CreatePlayerTextDraw(playerid, 554.000, 216.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][5], 35.000, 27.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][5], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][5], 16711935);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][5], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][5], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][5], 1);

	AlprTD[playerid][6] = CreatePlayerTextDraw(playerid, 487.500, 215.000, "-");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][6], 0.479, 3.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][6], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][6], 0xB17AFFFF);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][6], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][6], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][6], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][6], 3);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][6], 1);

	AlprTD[playerid][7] = CreatePlayerTextDraw(playerid, 529.500, 215.000, "-");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][7], 0.479, 3.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][7], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][7], -16776961);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][7], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][7], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][7], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][7], 3);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][7], 1);

	AlprTD[playerid][8] = CreatePlayerTextDraw(playerid, 571.500, 216.000, "-");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][8], 0.479, 3.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][8], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][8], 16711935);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][8], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][8], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][8], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][8], 3);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][8], 1);

	AlprTD[playerid][9] = CreatePlayerTextDraw(playerid, 487.500, 193.000, "Kode");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][9], 0.349, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][9], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][9], -1);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][9], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][9], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][9], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][9], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][9], 1);

	AlprTD[playerid][10] = CreatePlayerTextDraw(playerid, 529.500, 193.000, "Nomor");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][10], 0.349, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][10], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][10], -1);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][10], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][10], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][10], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][10], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][10], 1);

	AlprTD[playerid][11] = CreatePlayerTextDraw(playerid, 571.500, 193.000, "Seri");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][11], 0.349, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][11], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][11], -1);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][11], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][11], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][11], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][11], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][11], 1);

	AlprTD[playerid][12] = CreatePlayerTextDraw(playerid, 510.000, 275.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][12], 80.000, 70.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][12], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][12], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][12], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][12], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][12], 1);

	AlprTD[playerid][13] = CreatePlayerTextDraw(playerid, 499.000, 263.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][13], 25.000, 30.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][13], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][13], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][13], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][13], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][13], 1);

	AlprTD[playerid][14] = CreatePlayerTextDraw(playerid, 504.000, 275.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][14], 8.000, 70.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][14], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][14], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][14], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][14], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][14], 1);

	AlprTD[playerid][15] = CreatePlayerTextDraw(playerid, 510.000, 270.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][15], 80.000, 8.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][15], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][15], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][15], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][15], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][15], 1);

	AlprTD[playerid][16] = CreatePlayerTextDraw(playerid, 510.000, 342.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][16], 80.000, 8.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][16], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][16], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][16], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][16], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][16], 1);

	AlprTD[playerid][17] = CreatePlayerTextDraw(playerid, 573.000, 326.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][17], 25.000, 30.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][17], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][17], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][17], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][17], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][17], 1);

	AlprTD[playerid][18] = CreatePlayerTextDraw(playerid, 585.000, 275.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][18], 8.000, 70.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][18], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][18], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][18], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][18], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][18], 1);

	AlprTD[playerid][19] = CreatePlayerTextDraw(playerid, 573.000, 264.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][19], 25.000, 30.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][19], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][19], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][19], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][19], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][19], 1);

	AlprTD[playerid][20] = CreatePlayerTextDraw(playerid, 499.000, 326.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, AlprTD[playerid][20], 25.000, 30.000);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][20], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][20], 255);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][20], 0);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][20], 0);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][20], 255);
	PlayerTextDrawFont(playerid, AlprTD[playerid][20], 4);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][20], 1);

	AlprTD[playerid][21] = CreatePlayerTextDraw(playerid, 532.000, 261.000, "ALPR");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][21], 0.400, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][21], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][21], -1);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][21], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][21], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][21], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][21], 3);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][21], 1);

	AlprTD[playerid][22] = CreatePlayerTextDraw(playerid, 510.000, 281.000, "Model:");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][22], 0.250, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][22], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][22], -2686721);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][22], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][22], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][22], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][22], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][22], 1);

	AlprTD[playerid][23] = CreatePlayerTextDraw(playerid, 510.000, 300.000, "Owner:");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][23], 0.250, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][23], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][23], -2686721);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][23], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][23], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][23], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][23], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][23], 1);

	AlprTD[playerid][24] = CreatePlayerTextDraw(playerid, 510.000, 317.000, "Plat:");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][24], 0.250, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][24], 1);
	PlayerTextDrawColor(playerid, AlprTD[playerid][24], -2686721);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][24], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][24], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][24], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][24], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][24], 1);

	AlprTD[playerid][25] = CreatePlayerTextDraw(playerid, 550.000, 282.000, "-");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][25], 0.200, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][25], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][25], -1);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][25], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][25], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][25], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][25], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][25], 1);

	AlprTD[playerid][26] = CreatePlayerTextDraw(playerid, 550.000, 300.000, "-");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][26], 0.200, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][26], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][26], -1);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][26], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][26], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][26], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][26], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][26], 1);

	AlprTD[playerid][27] = CreatePlayerTextDraw(playerid, 550.000, 317.000, "-");
	PlayerTextDrawLetterSize(playerid, AlprTD[playerid][27], 0.200, 1.799);
	PlayerTextDrawAlignment(playerid, AlprTD[playerid][27], 2);
	PlayerTextDrawColor(playerid, AlprTD[playerid][27], -1);
	PlayerTextDrawSetShadow(playerid, AlprTD[playerid][27], 1);
	PlayerTextDrawSetOutline(playerid, AlprTD[playerid][27], 1);
	PlayerTextDrawBackgroundColor(playerid, AlprTD[playerid][27], 150);
	PlayerTextDrawFont(playerid, AlprTD[playerid][27], 1);
	PlayerTextDrawSetProportional(playerid, AlprTD[playerid][27], 1);
}

ShowALPRUI(playerid)
{
	for(new i = 0; i < ALPR_TD_COUNT; i++)
		PlayerTextDrawShow(playerid, AlprTD[playerid][i]);
}

HideALPRUI(playerid)
{
	for(new i = 0; i < ALPR_TD_COUNT; i++)
		PlayerTextDrawHide(playerid, AlprTD[playerid][i]);
}

ALPR_ResetTD(playerid)
{
	PlayerTextDrawSetString(playerid, AlprTD[playerid][6], "-");
	PlayerTextDrawSetString(playerid, AlprTD[playerid][7], "-");
	PlayerTextDrawSetString(playerid, AlprTD[playerid][8], "-");
	PlayerTextDrawSetString(playerid, AlprTD[playerid][25], "Menunggu kendaraan...");
	PlayerTextDrawSetString(playerid, AlprTD[playerid][26], "-");
	PlayerTextDrawSetString(playerid, AlprTD[playerid][27], "-");
}

ALPR_SetPlate(playerid, const plate[])
{
	new part[3][16];
	new idx, len;

	for(new i = 0, n = strlen(plate); i <= n; i++)
	{
		new c = plate[i];

		if(c == ' ' || c == '-' || c == '_' || c == EOS)
		{
			if(len > 0)
			{
				part[idx][len] = EOS;
				idx++;
				len = 0;
				if(idx >= 3) break;
			}
			if(c == EOS) break;
			continue;
		}

		if(len < 15) part[idx][len++] = c;
	}

	new seg[3][16] = {"-", "-", "-"};

	if(idx == 1)
	{
		format(seg[1], 16, "%s", part[0]);
	}
	else if(idx == 2)
	{
		format(seg[1], 16, "%s", part[0]);
		format(seg[2], 16, "%s", part[1]);
	}
	else if(idx >= 3)
	{
		format(seg[0], 16, "%s", part[0]);
		format(seg[1], 16, "%s", part[1]);
		format(seg[2], 16, "%s", part[2]);
	}

	PlayerTextDrawSetString(playerid, AlprTD[playerid][6], seg[0]);
	PlayerTextDrawSetString(playerid, AlprTD[playerid][7], seg[1]);
	PlayerTextDrawSetString(playerid, AlprTD[playerid][8], seg[2]);
}

ALPR_FindTarget(playerid)
{
	new Float:px, Float:py, Float:pz;
	GetPlayerPos(playerid, px, py, pz);

	new Float:cx, Float:cy, Float:cz;
	GetPlayerCameraFrontVector(playerid, cx, cy, cz);

	if(cx == 0.0 && cy == 0.0)
	{
		new Float:ang;
		GetPlayerFacingAngle(playerid, ang);
		cx = -floatsin(ang, degrees);
		cy = floatcos(ang, degrees);
	}

	new best = -1;
	new Float:bestDist = ALPR_MAX_RANGE;

	foreach(new i : PvtVehicles)
	{
		new veh = PlayerVehicle[i][pVehPhysic];
		if(veh == INVALID_VEHICLE_ID || !IsValidVehicle(veh)) continue;
		if(GetVehicleVirtualWorld(veh) != GetPlayerVirtualWorld(playerid)) continue;

		new Float:vx, Float:vy, Float:vz;
		GetVehiclePos(veh, vx, vy, vz);

		new Float:dx = vx - px;
		new Float:dy = vy - py;
		new Float:dz = vz - pz;

		new Float:dist = floatsqroot(dx * dx + dy * dy);
		if(dist < 1.0 || dist > bestDist) continue;
		if(floatabs(dz) > 6.0) continue;

		if(((dx / dist) * cx) + ((dy / dist) * cy) < ALPR_MIN_DOT) continue;

		best = i;
		bestDist = dist;
	}
	return best;
}

ALPR_ShowResult(playerid, target)
{
	new veh = PlayerVehicle[target][pVehPhysic];
	if(veh == INVALID_VEHICLE_ID || !IsValidVehicle(veh)) return 0;

	PlayerTextDrawSetString(playerid, AlprTD[playerid][25], GetVehicleModelName(PlayerVehicle[target][pVehModelID]));
	PlayerTextDrawSetString(playerid, AlprTD[playerid][27], PlayerVehicle[target][pVehPlate]);
	ALPR_SetPlate(playerid, PlayerVehicle[target][pVehPlate]);

	new ownerid = GetVehicleOwnerID(target);

	if(ownerid != INVALID_PLAYER_ID)
	{
		format(pAlprOwner[playerid], MAX_PLAYER_NAME + 1, "%s", GetPlayerRoleplayName(ownerid));
		PlayerTextDrawSetString(playerid, AlprTD[playerid][26], pAlprOwner[playerid]);
	}
	else if(PlayerVehicle[target][pVehOwnerID] > 0)
	{
		PlayerTextDrawSetString(playerid, AlprTD[playerid][26], "Memuat...");

		new query[160];
		mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_Name` FROM `player_characters` WHERE `pID` = %d LIMIT 1", PlayerVehicle[target][pVehOwnerID]);
		mysql_tquery(g_SQL, query, "ALPR_OnOwnerLoaded", "ii", playerid, veh);
	}
	else
	{
		format(pAlprOwner[playerid], MAX_PLAYER_NAME + 1, "Tidak terdaftar");
		PlayerTextDrawSetString(playerid, AlprTD[playerid][26], pAlprOwner[playerid]);
	}

	new msg[144];
	format(msg, sizeof(msg), "ALPR: plat %s terdeteksi.", PlayerVehicle[target][pVehPlate]);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, msg);
	PlayerPlaySound(playerid, 1057, 0.0, 0.0, 0.0);
	return 1;
}

public ALPR_OnOwnerLoaded(playerid, veh)
{
	if(!pAlprActive[playerid] || !IsPlayerConnected(playerid)) return 0;
	if(pAlprTarget[playerid] != veh) return 0;

	if(cache_num_rows() > 0)
		cache_get_value_name(0, "Char_Name", pAlprOwner[playerid], MAX_PLAYER_NAME + 1);
	else
		format(pAlprOwner[playerid], MAX_PLAYER_NAME + 1, "Tidak ditemukan");

	PlayerTextDrawSetString(playerid, AlprTD[playerid][26], pAlprOwner[playerid]);
	return 1;
}

ALPR_Start(playerid)
{
	if(pAlprActive[playerid]) return 0;

	pAlprActive[playerid]    = true;
	pAlprTarget[playerid]    = 0;
	pAlprStage[playerid]     = ALPR_STAGE_IDLE;
	pAlprScanTick[playerid]  = 0;
	pAlprOwner[playerid][0]  = EOS;

	ALPR_ResetTD(playerid);
	ShowALPRUI(playerid);

	pAlprTimer[playerid] = SetTimerEx("ALPR_Tick", 1000, true, "i", playerid);
	ShowTDN(playerid, NOTIFICATION_INFO, "ALPR aktif. Arahkan kamera ke kendaraan untuk memindai.");
	return 1;
}

ALPR_Stop(playerid)
{
	if(!pAlprActive[playerid]) return 0;

	pAlprActive[playerid] = false;

	if(pAlprTimer[playerid] != -1)
	{
		KillTimer(pAlprTimer[playerid]);
		pAlprTimer[playerid] = -1;
	}

	HideALPRUI(playerid);

	pAlprTarget[playerid]   = 0;
	pAlprStage[playerid]    = ALPR_STAGE_IDLE;
	pAlprScanTick[playerid] = 0;
	return 1;
}

public ALPR_Tick(playerid)
{
	if(!pAlprActive[playerid] || !IsPlayerConnected(playerid))
	{
		ALPR_Stop(playerid);
		return 0;
	}

	if(AccountData[playerid][pFaction] != FACTION_LSPD)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "ALPR hanya dapat digunakan oleh Kepolisian.");
		ALPR_Stop(playerid);
		return 0;
	}

	new target = ALPR_FindTarget(playerid);

	if(target == -1)
	{
		if(pAlprStage[playerid] != ALPR_STAGE_IDLE)
		{
			ALPR_ResetTD(playerid);
			pAlprStage[playerid]    = ALPR_STAGE_IDLE;
			pAlprScanTick[playerid] = 0;
			pAlprTarget[playerid]   = 0;
		}
		return 1;
	}

	new veh = PlayerVehicle[target][pVehPhysic];

	if(pAlprTarget[playerid] != veh)
	{
		pAlprTarget[playerid]   = veh;
		pAlprStage[playerid]    = ALPR_STAGE_SCAN;
		pAlprScanTick[playerid] = 0;

		ALPR_ResetTD(playerid);
		PlayerTextDrawSetString(playerid, AlprTD[playerid][25], "Memindai...");
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		return 1;
	}

	if(pAlprStage[playerid] == ALPR_STAGE_SCAN)
	{
		pAlprScanTick[playerid]++;

		if(pAlprScanTick[playerid] >= ALPR_SCAN_TICKS)
		{
			pAlprStage[playerid] = ALPR_STAGE_DONE;
			ALPR_ShowResult(playerid, target);
		}
	}
	return 1;
}

YCMD:alpr(playerid, params[], help)
{
	if(help) return SendClientMessage(playerid, X11_WHITE, "/alpr - Aktifkan atau matikan kamera ALPR (Kepolisian).");

	if(AccountData[playerid][pFaction] != FACTION_LSPD)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "ALPR hanya dapat digunakan oleh Kepolisian!");

	if(!AccountData[playerid][pSpawned])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum spawn!");

	if(pAlprActive[playerid])
	{
		ALPR_Stop(playerid);
		return ShowTDN(playerid, NOTIFICATION_INFO, "ALPR dimatikan.");
	}

	ALPR_Start(playerid);
	return 1;
}

hook OnPlayerDeath(playerid, killerid, reason)
{
	if(pAlprActive[playerid]) ALPR_Stop(playerid);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(pAlprActive[playerid]) ALPR_Stop(playerid);
	return 1;
}
