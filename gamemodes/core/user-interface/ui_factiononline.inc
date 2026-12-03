#if defined _INC_UI_FACTIONONLINE
	#endinput
#endif
#define _INC_UI_FACTIONONLINE

#define FACTIONONLINE_TD_COUNT  32
#define FACTIONONLINE_ROWS      4
#define FACTIONONLINE_COUNT_BASE 28

new PlayerText:FactionOnlineTD[MAX_PLAYERS][FACTIONONLINE_TD_COUNT];
new bool:FactionOnlineCreated[MAX_PLAYERS];
new bool:FactionOnlineOpen[MAX_PLAYERS];

new const FactionOnlineIDs[FACTIONONLINE_ROWS] =
{
	FACTION_LSPD,
	FACTION_LSFD,
	FACTION_PRINGSEWU,
	FACTION_SAGOV
};

FactionOnline_Ensure(playerid)
{
	if(FactionOnlineCreated[playerid]) return 1;

	FactionOnlineTD[playerid][0] = CreatePlayerTextDraw(playerid, 21.000, 198.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][0], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][0], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][0], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][0], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][0], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][0], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][0], 1);

	FactionOnlineTD[playerid][1] = CreatePlayerTextDraw(playerid, 21.000, 220.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][1], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][1], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][1], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][1], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][1], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][1], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][1], 1);

	FactionOnlineTD[playerid][2] = CreatePlayerTextDraw(playerid, 21.000, 243.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][2], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][2], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][2], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][2], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][2], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][2], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][2], 1);

	FactionOnlineTD[playerid][3] = CreatePlayerTextDraw(playerid, 21.000, 266.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][3], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][3], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][3], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][3], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][3], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][3], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][3], 1);

	FactionOnlineTD[playerid][4] = CreatePlayerTextDraw(playerid, 1.000, 288.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][4], 40.000, 13.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][4], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][4], 609470975);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][4], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][4], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][4], 1);

	FactionOnlineTD[playerid][5] = CreatePlayerTextDraw(playerid, 1.000, 183.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][5], 40.000, 13.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][5], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][5], 609470975);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][5], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][5], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][5], 1);

	FactionOnlineTD[playerid][6] = CreatePlayerTextDraw(playerid, 1.000, 198.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][6], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][6], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][6], -15428609);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][6], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][6], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][6], 1);

	FactionOnlineTD[playerid][7] = CreatePlayerTextDraw(playerid, 1.000, 220.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][7], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][7], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][7], 65535);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][7], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][7], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][7], 1);

	FactionOnlineTD[playerid][8] = CreatePlayerTextDraw(playerid, 1.000, 243.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][8], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][8], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][8], -2686721);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][8], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][8], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][8], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][8], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][8], 1);

	FactionOnlineTD[playerid][9] = CreatePlayerTextDraw(playerid, 1.000, 266.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][9], 20.000, 20.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][9], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][9], 1768516095);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][9], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][9], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][9], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][9], 1);

	FactionOnlineTD[playerid][10] = CreatePlayerTextDraw(playerid, 9.000, 203.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][10], 3.000, 10.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][10], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][10], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][10], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][10], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][10], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][10], 1);

	FactionOnlineTD[playerid][11] = CreatePlayerTextDraw(playerid, 6.000, 206.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][11], 9.000, 4.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][11], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][11], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][11], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][11], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][11], 1);

	FactionOnlineTD[playerid][12] = CreatePlayerTextDraw(playerid, 2.000, 220.000, "LD_BEAT:chit");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][12], 18.000, 18.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][12], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][12], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][12], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][12], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][12], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][12], 1);

	FactionOnlineTD[playerid][13] = CreatePlayerTextDraw(playerid, 5.000, 228.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][13], 12.000, 9.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][13], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][13], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][13], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][13], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][13], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][13], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][13], 1);

	FactionOnlineTD[playerid][14] = CreatePlayerTextDraw(playerid, 9.000, 223.000, "P");
	PlayerTextDrawLetterSize(playerid, FactionOnlineTD[playerid][14], 0.300, 1.500);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][14], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][14], 65535);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][14], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][14], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][14], 150);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][14], 1);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][14], 1);

	FactionOnlineTD[playerid][15] = CreatePlayerTextDraw(playerid, 10.000, 246.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][15], 2.000, 14.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][15], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][15], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][15], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][15], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][15], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][15], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][15], 1);

	FactionOnlineTD[playerid][16] = CreatePlayerTextDraw(playerid, 6.000, 251.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][16], 10.000, 3.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][16], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][16], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][16], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][16], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][16], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][16], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][16], 1);

	FactionOnlineTD[playerid][17] = CreatePlayerTextDraw(playerid, 14.000, 246.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][17], 2.000, 7.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][17], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][17], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][17], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][17], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][17], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][17], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][17], 1);

	FactionOnlineTD[playerid][18] = CreatePlayerTextDraw(playerid, 6.000, 246.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][18], 2.000, 7.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][18], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][18], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][18], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][18], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][18], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][18], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][18], 1);

	FactionOnlineTD[playerid][19] = CreatePlayerTextDraw(playerid, 6.000, 274.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][19], 10.000, 3.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][19], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][19], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][19], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][19], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][19], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][19], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][19], 1);

	FactionOnlineTD[playerid][20] = CreatePlayerTextDraw(playerid, 6.000, 271.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][20], 2.000, 9.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][20], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][20], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][20], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][20], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][20], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][20], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][20], 1);

	FactionOnlineTD[playerid][21] = CreatePlayerTextDraw(playerid, 14.000, 271.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][21], 2.000, 9.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][21], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][21], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][21], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][21], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][21], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][21], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][21], 1);

	FactionOnlineTD[playerid][22] = CreatePlayerTextDraw(playerid, 14.000, 271.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][22], 5.000, 3.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][22], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][22], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][22], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][22], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][22], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][22], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][22], 1);

	FactionOnlineTD[playerid][23] = CreatePlayerTextDraw(playerid, 14.000, 277.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][23], 5.000, 3.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][23], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][23], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][23], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][23], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][23], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][23], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][23], 1);

	FactionOnlineTD[playerid][24] = CreatePlayerTextDraw(playerid, 3.000, 277.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][24], 5.000, 3.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][24], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][24], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][24], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][24], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][24], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][24], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][24], 1);

	FactionOnlineTD[playerid][25] = CreatePlayerTextDraw(playerid, 3.000, 271.000, "LD_BUM:blkdot");
	PlayerTextDrawTextSize(playerid, FactionOnlineTD[playerid][25], 5.000, 3.000);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][25], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][25], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][25], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][25], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][25], 255);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][25], 4);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][25], 1);

	FactionOnlineTD[playerid][26] = CreatePlayerTextDraw(playerid, 4.000, 183.000, "FACTION");
	PlayerTextDrawLetterSize(playerid, FactionOnlineTD[playerid][26], 0.250, 1.199);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][26], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][26], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][26], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][26], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][26], 150);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][26], 1);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][26], 1);
	PlayerTextDrawSetSelectable(playerid, FactionOnlineTD[playerid][26], true);

	FactionOnlineTD[playerid][27] = CreatePlayerTextDraw(playerid, 6.000, 288.000, "ONLINE");
	PlayerTextDrawLetterSize(playerid, FactionOnlineTD[playerid][27], 0.250, 1.199);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][27], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][27], -1);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][27], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][27], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][27], 150);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][27], 1);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][27], 1);

	FactionOnlineTD[playerid][28] = CreatePlayerTextDraw(playerid, 28.000, 202.000, "0");
	PlayerTextDrawLetterSize(playerid, FactionOnlineTD[playerid][28], 0.250, 1.199);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][28], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][28], -15428609);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][28], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][28], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][28], 150);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][28], 1);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][28], 1);

	FactionOnlineTD[playerid][29] = CreatePlayerTextDraw(playerid, 28.000, 224.000, "0");
	PlayerTextDrawLetterSize(playerid, FactionOnlineTD[playerid][29], 0.250, 1.199);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][29], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][29], 65535);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][29], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][29], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][29], 150);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][29], 1);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][29], 1);

	FactionOnlineTD[playerid][30] = CreatePlayerTextDraw(playerid, 28.000, 247.000, "0");
	PlayerTextDrawLetterSize(playerid, FactionOnlineTD[playerid][30], 0.250, 1.199);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][30], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][30], -2686721);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][30], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][30], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][30], 150);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][30], 1);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][30], 1);

	FactionOnlineTD[playerid][31] = CreatePlayerTextDraw(playerid, 28.000, 270.000, "0");
	PlayerTextDrawLetterSize(playerid, FactionOnlineTD[playerid][31], 0.250, 1.199);
	PlayerTextDrawAlignment(playerid, FactionOnlineTD[playerid][31], 1);
	PlayerTextDrawColor(playerid, FactionOnlineTD[playerid][31], 1768516095);
	PlayerTextDrawSetShadow(playerid, FactionOnlineTD[playerid][31], 0);
	PlayerTextDrawSetOutline(playerid, FactionOnlineTD[playerid][31], 0);
	PlayerTextDrawBackgroundColor(playerid, FactionOnlineTD[playerid][31], 150);
	PlayerTextDrawFont(playerid, FactionOnlineTD[playerid][31], 1);
	PlayerTextDrawSetProportional(playerid, FactionOnlineTD[playerid][31], 1);

	FactionOnlineCreated[playerid] = true;
	return 1;
}

FactionOnline_Show(playerid)
{
	FactionOnline_Ensure(playerid);

	for(new i; i < FACTIONONLINE_TD_COUNT; i++)
		PlayerTextDrawShow(playerid, FactionOnlineTD[playerid][i]);

	FactionOnlineOpen[playerid] = true;
	FactionOnline_RefreshAll();
	ShowTDN(playerid, NOTIFICATION_INFO, "Klik judul FACTION atau tekan ESC untuk menutup panel.");
	return 1;
}

FactionOnline_Hide(playerid)
{
	if(FactionOnlineCreated[playerid])
	{
		for(new i; i < FACTIONONLINE_TD_COUNT; i++)
			PlayerTextDrawHide(playerid, FactionOnlineTD[playerid][i]);
	}

	FactionOnlineOpen[playerid] = false;
	CancelSelectTextDraw(playerid);
	return 1;
}

FactionOnline_Reset(playerid)
{
	FactionOnlineOpen[playerid] = false;
	FactionOnlineCreated[playerid] = false;

	for(new i; i < FACTIONONLINE_TD_COUNT; i++)
		FactionOnlineTD[playerid][i] = PlayerText:INVALID_PLAYER_TEXT_DRAW;

	return 1;
}

FactionOnline_RefreshAll()
{
	new counts[FACTIONONLINE_ROWS], value[16];

	foreach(new i : Player)
	{
		if(!AccountData[i][IsLoggedIn] || !AccountData[i][pSpawned]) continue;

		for(new row; row < FACTIONONLINE_ROWS; row++)
		{
			if(AccountData[i][pFaction] == FactionOnlineIDs[row]) counts[row]++;
		}
	}

	foreach(new i : Player)
	{
		if(!FactionOnlineOpen[i] || !FactionOnlineCreated[i]) continue;

		for(new row; row < FACTIONONLINE_ROWS; row++)
		{
			format(value, sizeof(value), "%d", counts[row]);
			PlayerTextDrawSetString(i, FactionOnlineTD[i][FACTIONONLINE_COUNT_BASE + row], value);
		}
	}
	return 1;
}

FactionOnline_OnClickPlayerTD(playerid, PlayerText:playertextid)
{
	if(!FactionOnlineOpen[playerid]) return 0;

	if(playertextid == INVALID_PLAYER_TEXT_DRAW || playertextid == FactionOnlineTD[playerid][26])
	{
		FactionOnline_Hide(playerid);
		return 1;
	}
	return 0;
}
