forward TaxiHUD_CloseCursor(playerid);
forward TaxiHUD_Update(playerid);

#define TAXI_TD_MAX             42
#define TAXI_TD_PICKUP          33
#define TAXI_TD_COMPLETE        36
#define TAXI_SELECT_COLOR       0x00E2CCFF

new PlayerText:TaxiTD[MAX_PLAYERS][TAXI_TD_MAX];
new TaxiHUDShown[MAX_PLAYERS];
new TaxiHUDCursor[MAX_PLAYERS];
new TaxiHUDOrder[MAX_PLAYERS];
new TaxiTripStarted[MAX_PLAYERS];
new TaxiTripStartedAt[MAX_PLAYERS];
new Float:TaxiTripDistance[MAX_PLAYERS];
new Float:TaxiLastPos[MAX_PLAYERS][3];

CreateTaxiHUD(playerid)
{
    TaxiHUDShown[playerid] = false;
    TaxiHUDCursor[playerid] = false;
    TaxiHUDOrder[playerid] = INVALID_PLAYER_ID;
    TaxiTripStarted[playerid] = false;
    TaxiTripStartedAt[playerid] = 0;
    TaxiTripDistance[playerid] = 0.0;
    TaxiLastPos[playerid][0] = 0.0;
    TaxiLastPos[playerid][1] = 0.0;
    TaxiLastPos[playerid][2] = 0.0;

    TaxiTD[playerid][0] = CreatePlayerTextDraw(playerid, 498.0, 141.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][0], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][0], 130.0, 166.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][0], 0x05090AF0);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][0], 0);

    TaxiTD[playerid][1] = CreatePlayerTextDraw(playerid, 498.0, 141.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][1], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][1], 130.0, 0.8);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][1], 0x00E0CC8C);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][1], 0);

    TaxiTD[playerid][2] = CreatePlayerTextDraw(playerid, 498.0, 306.2, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][2], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][2], 130.0, 0.8);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][2], 0x00E0CC8C);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][2], 0);

    TaxiTD[playerid][3] = CreatePlayerTextDraw(playerid, 498.0, 141.8, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][3], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][3], 0.7, 164.4);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][3], 0x00E0CC8C);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][3], 0);

    TaxiTD[playerid][4] = CreatePlayerTextDraw(playerid, 627.3, 141.8, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][4], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][4], 0.7, 164.4);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][4], 0x00E0CC8C);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][4], 0);

    TaxiTD[playerid][5] = CreatePlayerTextDraw(playerid, 498.7, 141.8, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][5], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][5], 128.6, 17.2);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][5], 0x082723FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][5], 0);

    TaxiTD[playerid][6] = CreatePlayerTextDraw(playerid, 498.7, 159.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][6], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][6], 128.6, 0.8);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][6], 0x17423EFF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][6], 0);

    TaxiTD[playerid][7] = CreatePlayerTextDraw(playerid, 504.0, 145.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][7], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][7], 10.0, 11.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][7], 0x00DCCAFF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][7], 0);

    TaxiTD[playerid][8] = CreatePlayerTextDraw(playerid, 509.0, 146.0, "T");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][8], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][8], 0.22, 0.95);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][8], 2);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][8], 0x00221EFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][8], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][8], 0x000000FF);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][8], 10.0, 100.0);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][8], 0);

    TaxiTD[playerid][9] = CreatePlayerTextDraw(playerid, 518.0, 146.8, "TAXI SERVICE");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][9], 2);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][9], 0.145, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][9], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][9], 0xDFFBF7FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][9], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][9], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][9], 0);

    TaxiTD[playerid][10] = CreatePlayerTextDraw(playerid, 582.0, 145.5, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][10], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][10], 41.0, 10.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][10], 0x466C28FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][10], 0);

    TaxiTD[playerid][11] = CreatePlayerTextDraw(playerid, 582.7, 146.2, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][11], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][11], 39.6, 8.6);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][11], 0x182713FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][11], 0);

    TaxiTD[playerid][12] = CreatePlayerTextDraw(playerid, 584.5, 148.0, "LD_BEAT:chit");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][12], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][12], 4.0, 5.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][12], 0xB8FF55FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][12], 0);

    TaxiTD[playerid][13] = CreatePlayerTextDraw(playerid, 605.5, 147.3, "ON DUTY");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][13], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][13], 0.145, 0.7);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][13], 2);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][13], 0xB8FF55FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][13], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][13], 0x000000FF);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][13], 10.0, 100.0);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][13], 0);

    TaxiTD[playerid][14] = CreatePlayerTextDraw(playerid, 505.0, 164.0, "CURRENT FARE");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][14], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][14], 0.14, 0.65);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][14], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][14], 0x8DA1A2FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][14], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][14], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][14], 0);

    TaxiTD[playerid][15] = CreatePlayerTextDraw(playerid, 505.0, 171.0, "$0");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][15], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][15], 0.45, 1.9);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][15], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][15], 0x00E2CCFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][15], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][15], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][15], 0);

    TaxiTD[playerid][16] = CreatePlayerTextDraw(playerid, 621.0, 180.0, "USD");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][16], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][16], 0.15, 0.7);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][16], 3);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][16], 0x8DA1A2FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][16], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][16], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][16], 0);

    TaxiTD[playerid][17] = CreatePlayerTextDraw(playerid, 505.0, 193.0, "Passenger");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][17], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][17], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][17], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][17], 0x8DA1A2FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][17], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][17], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][17], 0);

    TaxiTD[playerid][18] = CreatePlayerTextDraw(playerid, 505.0, 204.0, "Distance");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][18], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][18], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][18], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][18], 0x8DA1A2FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][18], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][18], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][18], 0);

    TaxiTD[playerid][19] = CreatePlayerTextDraw(playerid, 505.0, 215.0, "ETA");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][19], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][19], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][19], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][19], 0x8DA1A2FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][19], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][19], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][19], 0);

    TaxiTD[playerid][20] = CreatePlayerTextDraw(playerid, 621.0, 193.0, "No active trip");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][20], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][20], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][20], 3);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][20], 0xE2EFEDFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][20], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][20], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][20], 0);

    TaxiTD[playerid][21] = CreatePlayerTextDraw(playerid, 621.0, 204.0, "-- KM");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][21], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][21], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][21], 3);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][21], 0xE2EFEDFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][21], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][21], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][21], 0);

    TaxiTD[playerid][22] = CreatePlayerTextDraw(playerid, 621.0, 215.0, "-- MIN");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][22], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][22], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][22], 3);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][22], 0xE2EFEDFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][22], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][22], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][22], 0);

    TaxiTD[playerid][23] = CreatePlayerTextDraw(playerid, 505.0, 228.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][23], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][23], 116.0, 0.8);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][23], 0x1C3030FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][23], 0);

    TaxiTD[playerid][24] = CreatePlayerTextDraw(playerid, 507.7, 240.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][24], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][24], 0.8, 17.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][24], 0x3B7770FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][24], 0);

    TaxiTD[playerid][25] = CreatePlayerTextDraw(playerid, 505.0, 234.0, "LD_BEAT:chit");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][25], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][25], 6.0, 7.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][25], 0x00DCCAFF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][25], 0);

    TaxiTD[playerid][26] = CreatePlayerTextDraw(playerid, 506.7, 236.0, "LD_BEAT:chit");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][26], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][26], 2.6, 3.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][26], 0x05090AF0);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][26], 0);

    TaxiTD[playerid][27] = CreatePlayerTextDraw(playerid, 505.0, 256.0, "LD_BEAT:chit");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][27], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][27], 6.0, 7.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][27], 0xB8FF55FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][27], 0);

    TaxiTD[playerid][28] = CreatePlayerTextDraw(playerid, 506.7, 258.0, "LD_BEAT:chit");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][28], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][28], 2.6, 3.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][28], 0x05090AF0);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][28], 0);

    TaxiTD[playerid][29] = CreatePlayerTextDraw(playerid, 516.0, 232.5, "No active trip");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][29], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][29], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][29], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][29], 0xE2EFEDFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][29], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][29], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][29], 0);

    TaxiTD[playerid][30] = CreatePlayerTextDraw(playerid, 516.0, 241.0, "PICKUP POINT");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][30], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][30], 0.13, 0.6);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][30], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][30], 0x718788FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][30], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][30], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][30], 0);

    TaxiTD[playerid][31] = CreatePlayerTextDraw(playerid, 516.0, 254.5, "No destination");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][31], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][31], 0.17, 0.8);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][31], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][31], 0xE2EFEDFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][31], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][31], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][31], 0);

    TaxiTD[playerid][32] = CreatePlayerTextDraw(playerid, 516.0, 263.0, "DESTINATION");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][32], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][32], 0.13, 0.6);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][32], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][32], 0x718788FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][32], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][32], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][32], 0);

    TaxiTD[playerid][33] = CreatePlayerTextDraw(playerid, 505.0, 274.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][33], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][33], 56.0, 15.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][33], 0x24534EFF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][33], 0);
    PlayerTextDrawSetSelectable(playerid, TaxiTD[playerid][33], 1);

    TaxiTD[playerid][34] = CreatePlayerTextDraw(playerid, 505.7, 274.8, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][34], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][34], 54.6, 13.4);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][34], 0x0B2623FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][34], 0);

    TaxiTD[playerid][35] = CreatePlayerTextDraw(playerid, 533.0, 278.0, "PICKUP");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][35], 2);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][35], 0.13, 0.72);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][35], 2);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][35], 0x00E2CCFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][35], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][35], 0x000000FF);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][35], 10.0, 100.0);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][35], 0);

    TaxiTD[playerid][36] = CreatePlayerTextDraw(playerid, 565.0, 274.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][36], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][36], 56.0, 15.0);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][36], 0x00DCCAFF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][36], 0);
    PlayerTextDrawSetSelectable(playerid, TaxiTD[playerid][36], 1);

    TaxiTD[playerid][37] = CreatePlayerTextDraw(playerid, 593.0, 278.0, "COMPLETE TRIP");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][37], 2);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][37], 0.12, 0.72);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][37], 2);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][37], 0x00221EFF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][37], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][37], 0x000000FF);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][37], 10.0, 100.0);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][37], 0);

    TaxiTD[playerid][38] = CreatePlayerTextDraw(playerid, 505.0, 294.5, "FARE METER");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][38], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][38], 0.13, 0.65);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][38], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][38], 0x718788FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][38], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][38], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][38], 0);

    TaxiTD[playerid][39] = CreatePlayerTextDraw(playerid, 543.0, 295.5, "LD_BEAT:chit");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][39], 4);
    PlayerTextDrawTextSize(playerid, TaxiTD[playerid][39], 3.5, 4.5);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][39], 0xB8FF55FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][39], 0);

    TaxiTD[playerid][40] = CreatePlayerTextDraw(playerid, 548.5, 294.5, "STANDBY");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][40], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][40], 0.13, 0.65);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][40], 1);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][40], 0xB8FF55FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][40], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][40], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][40], 0);

    TaxiTD[playerid][41] = CreatePlayerTextDraw(playerid, 621.0, 294.5, "N - KURSOR");
    PlayerTextDrawFont(playerid, TaxiTD[playerid][41], 1);
    PlayerTextDrawLetterSize(playerid, TaxiTD[playerid][41], 0.13, 0.65);
    PlayerTextDrawAlignment(playerid, TaxiTD[playerid][41], 3);
    PlayerTextDrawColor(playerid, TaxiTD[playerid][41], 0x718788FF);
    PlayerTextDrawSetProportional(playerid, TaxiTD[playerid][41], 1);
    PlayerTextDrawBackgroundColor(playerid, TaxiTD[playerid][41], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, TaxiTD[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, TaxiTD[playerid][41], 0);
    return 1;
}

stock TaxiHUD_Show(playerid)
{
    if(TaxiHUDShown[playerid]) return 1;
    for(new i; i < TAXI_TD_MAX; i++)
        PlayerTextDrawShow(playerid, TaxiTD[playerid][i]);

    TaxiHUDShown[playerid] = true;
    return 1;
}

stock TaxiHUD_Hide(playerid)
{
    if(TaxiHUDShown[playerid])
    {
        for(new i; i < TAXI_TD_MAX; i++)
            PlayerTextDrawHide(playerid, TaxiTD[playerid][i]);
    }

    TaxiHUDShown[playerid] = false;
    TaxiHUD_CloseCursor(playerid);
    return 1;
}

stock TaxiHUD_CloseCursor(playerid)
{
    if(!TaxiHUDCursor[playerid]) return 0;
    CancelSelectTextDraw(playerid);
    TaxiHUDCursor[playerid] = false;
    return 1;
}

stock TaxiHUD_Destroy(playerid)
{
    TaxiHUD_Hide(playerid);
    for(new i; i < TAXI_TD_MAX; i++)
    {
        PlayerTextDrawDestroy(playerid, TaxiTD[playerid][i]);
        TaxiTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    }
    return 1;
}

stock TaxiHUD_ClearOrder(playerid)
{
    TaxiHUDOrder[playerid] = INVALID_PLAYER_ID;
    TaxiTripStarted[playerid] = false;
    TaxiTripStartedAt[playerid] = 0;
    TaxiTripDistance[playerid] = 0.0;
    return 1;
}

stock TaxiHUD_OnOrderAccepted(playerid, orderid)
{
    TaxiHUD_ClearOrder(playerid);
    TaxiHUDOrder[playerid] = orderid;
    TaxiTripStarted[playerid] = false;
    GetPlayerPos(playerid, TaxiLastPos[playerid][0], TaxiLastPos[playerid][1], TaxiLastPos[playerid][2]);
    TaxiHUD_Update(playerid);
    return 1;
}

stock TaxiHUD_IsDriver(playerid)
{
    new vehicleid = GetPlayerVehicleID(playerid);
    return (AccountData[playerid][IsLoggedIn]
        && AccountData[playerid][pSpawned]
        && AccountData[playerid][pFaction] == FACTION_UBER
        && AccountData[playerid][pOnDuty]
        && GetPlayerState(playerid) == PLAYER_STATE_DRIVER
        && vehicleid != INVALID_VEHICLE_ID
        && vehicleid == PlayerFactionVehicle[playerid][FACTION_UBER]);
}

stock TaxiHUD_Update(playerid)
{
    new orderid = TaxiHUDOrder[playerid];
    if(orderid != INVALID_PLAYER_ID
        && (!IsPlayerConnected(orderid) || UberAppTemp[orderid][ServiceAcceptedBy] != playerid))
    {
        TaxiHUD_ClearOrder(playerid);
        orderid = INVALID_PLAYER_ID;
    }

    if(orderid == INVALID_PLAYER_ID)
    {
        foreach(new passenger : Player)
        {
            if(UberAppTemp[passenger][ServiceAcceptedBy] == playerid)
            {
                TaxiHUDOrder[playerid] = passenger;
                orderid = passenger;
                break;
            }
        }
    }

    if(TaxiTripStarted[playerid] && orderid != INVALID_PLAYER_ID)
    {
        new Float:x, Float:y, Float:z;
        GetPlayerPos(playerid, x, y, z);
        if(TaxiHUDShown[playerid])
        {
            new Float:dx = x - TaxiLastPos[playerid][0];
            new Float:dy = y - TaxiLastPos[playerid][1];
            new Float:dz = z - TaxiLastPos[playerid][2];
            TaxiTripDistance[playerid] += floatsqroot(dx * dx + dy * dy + dz * dz);
        }
        TaxiLastPos[playerid][0] = x;
        TaxiLastPos[playerid][1] = y;
        TaxiLastPos[playerid][2] = z;
    }

    if(!TaxiHUD_IsDriver(playerid))
    {
        TaxiHUD_Hide(playerid);
        return 0;
    }

    TaxiHUD_Show(playerid);

    static fare[32], passenger[64], pickup[64], destination[64], distance[16], eta[16];
    if(orderid == INVALID_PLAYER_ID)
    {
        format(fare, sizeof(fare), "$0");
        format(passenger, sizeof(passenger), "No active trip");
        format(pickup, sizeof(pickup), "No active trip");
        format(destination, sizeof(destination), "No destination");
        format(distance, sizeof(distance), "-- KM");
        format(eta, sizeof(eta), "-- MIN");
        PlayerTextDrawSetString(playerid, TaxiTD[playerid][19], "ETA");
        PlayerTextDrawSetString(playerid, TaxiTD[playerid][40], "STANDBY");
    }
    else
    {
        format(fare, sizeof(fare), "$%s", FormatMoney(UberAppTemp[orderid][CostTemp]));
        format(passenger, sizeof(passenger), "%s", GetPlayerRoleplayName(orderid));
        if(UberAppTemp[orderid][PassangerTemp] > 1)
            format(passenger, sizeof(passenger), "%s x%d", passenger, UberAppTemp[orderid][PassangerTemp]);

        format(pickup, sizeof(pickup), "%s", GetLocation(
            UberAppTemp[orderid][PosTemp][0],
            UberAppTemp[orderid][PosTemp][1],
            UberAppTemp[orderid][PosTemp][2]));
        format(destination, sizeof(destination), "%s", UberAppTemp[orderid][DestTemp]);

        if(TaxiTripStarted[playerid])
        {
            format(distance, sizeof(distance), "%.1f KM", TaxiTripDistance[playerid] / 1000.0);
            format(eta, sizeof(eta), "%02d MIN", (gettime() - TaxiTripStartedAt[playerid]) / 60);
            PlayerTextDrawSetString(playerid, TaxiTD[playerid][19], "TRIP TIME");
            PlayerTextDrawSetString(playerid, TaxiTD[playerid][40], "ACTIVE");
        }
        else
        {
            new Float:meters = GetPlayerDistanceFromPoint(playerid,
                UberAppTemp[orderid][PosTemp][0],
                UberAppTemp[orderid][PosTemp][1],
                UberAppTemp[orderid][PosTemp][2]);
            format(distance, sizeof(distance), "%.1f KM", meters / 1000.0);
            format(eta, sizeof(eta), "%02d MIN", floatround(meters / 660.0));
            PlayerTextDrawSetString(playerid, TaxiTD[playerid][19], "ETA");
            PlayerTextDrawSetString(playerid, TaxiTD[playerid][40], "ACTIVE");
        }
    }

    PlayerTextDrawSetString(playerid, TaxiTD[playerid][15], fare);
    PlayerTextDrawSetString(playerid, TaxiTD[playerid][20], passenger);
    PlayerTextDrawSetString(playerid, TaxiTD[playerid][21], distance);
    PlayerTextDrawSetString(playerid, TaxiTD[playerid][22], eta);
    PlayerTextDrawSetString(playerid, TaxiTD[playerid][29], pickup);
    PlayerTextDrawSetString(playerid, TaxiTD[playerid][31], destination);
    return 1;
}

stock TaxiHUD_Pickup(playerid)
{
    new orderid = TaxiHUDOrder[playerid];
    if(orderid == INVALID_PLAYER_ID)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum menerima order Uber!");

    if(!TaxiHUD_IsDriver(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di kursi driver kendaraan Uber!");

    if(!IsPlayerConnected(orderid) || UberAppTemp[orderid][ServiceAcceptedBy] != playerid)
    {
        TaxiHUD_ClearOrder(playerid);
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Order tersebut sudah tidak aktif!");
    }

    if(TaxiTripStarted[playerid])
        return ShowTDN(playerid, NOTIFICATION_INFO, "Penumpang sudah berada di dalam kendaraan!");

    new vehicleid = GetPlayerVehicleID(playerid);
    if(!IsPlayerInRangeOfPoint(playerid, 15.0,
        UberAppTemp[orderid][PosTemp][0],
        UberAppTemp[orderid][PosTemp][1],
        UberAppTemp[orderid][PosTemp][2])
        && !IsPlayerInVehicle(orderid, vehicleid))
    {
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Menjulehilah ke titik pickup terlebih dahulu!");
    }

    if(!IsPlayerInVehicle(orderid, vehicleid))
    {
        new seat = GetEmptySeat(vehicleid);
        if(seat == INVALID_SEAT_ID)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kursi kosong di kendaraan ini!");

        PutPlayerInVehicleEx(orderid, vehicleid, seat);
        if(!IsPlayerInVehicle(orderid, vehicleid))
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Gagal memasukkan penumpang ke kendaraan!");
    }

    TaxiTripStarted[playerid] = true;
    TaxiTripStartedAt[playerid] = gettime();
    TaxiTripDistance[playerid] = 0.0;
    GetPlayerPos(playerid, TaxiLastPos[playerid][0], TaxiLastPos[playerid][1], TaxiLastPos[playerid][2]);
    SendClientMessageEx(orderid, 0xc0c0c8A6, "(Uber) "WHITE"Anda telah masuk ke kendaraan driver "YELLOW"%s. "WHITE"Tujuan: "YELLOW"%s", GetPlayerRoleplayName(playerid), UberAppTemp[orderid][DestTemp]);
    SendClientMessageEx(playerid, 0xc0c0c8A6, "(Uber) "WHITE"Penumpang "YELLOW"%s "WHITE"telah dijemput. Antar menuju "YELLOW"%s", GetPlayerRoleplayName(orderid), UberAppTemp[orderid][DestTemp]);
    TaxiHUD_Update(playerid);
    return 1;
}

stock TaxiHUD_Complete(playerid)
{
    new orderid = TaxiHUDOrder[playerid];
    if(orderid == INVALID_PLAYER_ID)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum menerima order Uber!");

    if(!TaxiHUD_IsDriver(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di kursi driver kendaraan Uber!");

    if(!TaxiTripStarted[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Jemput penumpang terlebih dahulu sebelum menyelesaikan trip!");

    if(!IsPlayerConnected(orderid) || UberAppTemp[orderid][ServiceAcceptedBy] != playerid)
    {
        TaxiHUD_ClearOrder(playerid);
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Order tersebut sudah tidak aktif!");
    }

    if(!IsPlayerInVehicle(orderid, GetPlayerVehicleID(playerid)))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Penumpang harus berada di dalam kendaraan untuk menyelesaikan trip!");

    return Uber_CompleteOrder(playerid, orderid);
}

stock TaxiHUD_OnClickPlayerTD(playerid, PlayerText:playertextid)
{
    if(!TaxiHUDShown[playerid]) return 0;
    if(playertextid != TaxiTD[playerid][TAXI_TD_PICKUP]
        && playertextid != TaxiTD[playerid][TAXI_TD_COMPLETE]) return 0;

    TaxiHUD_CloseCursor(playerid);
    if(playertextid == TaxiTD[playerid][TAXI_TD_PICKUP])
        TaxiHUD_Pickup(playerid);
    else
        TaxiHUD_Complete(playerid);
    return 1;
}

stock TaxiHUD_OnGlobalClick(playerid, Text:clickedid)
{
    if(clickedid != Text:INVALID_TEXT_DRAW || !TaxiHUDCursor[playerid]) return 0;
    TaxiHUD_CloseCursor(playerid);
    return 1;
}

stock TaxiHUD_OnKeyStateChange(playerid, newkeys, oldkeys)
{
    #pragma unused oldkeys
    if(!TaxiHUDShown[playerid] || !(newkeys & KEY_NO)) return 0;
    if(TaxiHUDCursor[playerid])
    {
        TaxiHUD_CloseCursor(playerid);
    }
    else
    {
        SelectTextDraw(playerid, TAXI_SELECT_COLOR);
        TaxiHUDCursor[playerid] = true;
    }
    return 1;
}

stock TaxiHUD_OnDisconnect(playerid)
{
    new orderid = TaxiHUDOrder[playerid];
    if(orderid != INVALID_PLAYER_ID)
    {
        if(UberAppTemp[orderid][ServiceAcceptedBy] == playerid)
        {
            if(IsPlayerConnected(orderid))
                ShowTDN(orderid, NOTIFICATION_WARNING, "Driver Uber terputus dari server. Silakan buat order kembali!");

            UberAppTemp[orderid][ServiceAcceptedBy] = INVALID_PLAYER_ID;
            ResetUberAppTemp(orderid);
        }
        TaxiHUD_ClearOrder(playerid);
    }

    foreach(new driver : Player)
    {
        if(driver != playerid && TaxiHUDOrder[driver] == playerid)
        {
            TaxiHUD_ClearOrder(driver);
            ShowTDN(driver, NOTIFICATION_WARNING, "Penumpang terputus dari server. Order dibatalkan!");
        }
    }

    if(DestroyDynamicRaceCP(AccountData[playerid][UberRCP]))
        AccountData[playerid][UberRCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;

    TaxiHUD_Destroy(playerid);
    return 1;
}

ptask TaxiHUDUpdate[500](playerid)
{
    TaxiHUD_Update(playerid);
    return 1;
}
