// UI minigame mancing. Dibuat saat minigame mulai dan dihapus saat selesai.

#define FISHING_TD_COUNT        (26)
#define FISHING_TD_ZONE_EDGE    (18)
#define FISHING_TD_ZONE_FILL    (19)
#define FISHING_ZONE_WIDTH      (22.6)
#define FISHING_ZONE_MAX        (178.4) // tinggi catch zone saat progress 100%

new PlayerText:FishingTD[MAX_PLAYERS][FISHING_TD_COUNT];
new bool:FishingTDCreated[MAX_PLAYERS];

CreateFishingTD(playerid)
{
    if(FishingTDCreated[playerid]) return 1;

    FishingTD[playerid][0] = CreatePlayerTextDraw(playerid, 416.000, 195.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][0], 4.500, 176.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][0], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][0], -225836801);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][0], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][0], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][0], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][0], 1);

    FishingTD[playerid][1] = CreatePlayerTextDraw(playerid, 416.000, 193.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][1], 4.500, 5.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][1], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][1], -225836801);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][1], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][1], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][1], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][1], 1);

    FishingTD[playerid][2] = CreatePlayerTextDraw(playerid, 416.000, 368.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][2], 4.500, 5.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][2], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][2], -225836801);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][2], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][2], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][2], 1);

    FishingTD[playerid][3] = CreatePlayerTextDraw(playerid, 415.000, 193.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][3], 6.500, 8.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][3], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][3], -949354241);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][3], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][3], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][3], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][3], 1);

    FishingTD[playerid][4] = CreatePlayerTextDraw(playerid, 415.800, 194.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][4], 4.900, 6.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][4], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][4], -5434113);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][4], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][4], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][4], 1);

    FishingTD[playerid][5] = CreatePlayerTextDraw(playerid, 415.000, 216.400, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][5], 6.500, 8.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][5], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][5], -949354241);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][5], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][5], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][5], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][5], 1);

    FishingTD[playerid][6] = CreatePlayerTextDraw(playerid, 415.800, 217.400, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][6], 4.900, 6.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][6], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][6], -5434113);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][6], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][6], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][6], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][6], 1);

    FishingTD[playerid][7] = CreatePlayerTextDraw(playerid, 415.000, 256.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][7], 6.500, 8.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][7], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][7], -949354241);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][7], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][7], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][7], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][7], 1);

    FishingTD[playerid][8] = CreatePlayerTextDraw(playerid, 415.800, 257.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][8], 4.900, 6.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][8], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][8], -5434113);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][8], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][8], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][8], 1);

    FishingTD[playerid][9] = CreatePlayerTextDraw(playerid, 415.000, 293.800, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][9], 6.500, 8.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][9], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][9], -949354241);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][9], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][9], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][9], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][9], 1);

    FishingTD[playerid][10] = CreatePlayerTextDraw(playerid, 415.800, 294.800, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][10], 4.900, 6.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][10], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][10], -5434113);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][10], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][10], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][10], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][10], 1);

    FishingTD[playerid][11] = CreatePlayerTextDraw(playerid, 415.000, 333.400, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][11], 6.500, 8.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][11], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][11], -949354241);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][11], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][11], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][11], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][11], 1);

    FishingTD[playerid][12] = CreatePlayerTextDraw(playerid, 415.800, 334.400, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][12], 4.900, 6.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][12], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][12], -5434113);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][12], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][12], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][12], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][12], 1);

    FishingTD[playerid][13] = CreatePlayerTextDraw(playerid, 427.000, 193.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][13], 24.000, 180.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][13], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][13], 577009663);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][13], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][13], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][13], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][13], 1);

    FishingTD[playerid][14] = CreatePlayerTextDraw(playerid, 427.700, 193.800, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][14], 22.600, 178.400);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][14], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][14], 136788434);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][14], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][14], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][14], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][14], 1);

    FishingTD[playerid][15] = CreatePlayerTextDraw(playerid, 432.000, 198.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][15], 14.000, 11.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][15], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][15], 1382312959);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][15], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][15], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][15], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][15], 1);

    FishingTD[playerid][16] = CreatePlayerTextDraw(playerid, 432.600, 198.700, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][16], 12.800, 9.600);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][16], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][16], 270147839);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][16], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][16], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][16], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][16], 1);

    FishingTD[playerid][17] = CreatePlayerTextDraw(playerid, 439.000, 199.800, "Y");
    PlayerTextDrawLetterSize(playerid, FishingTD[playerid][17], 0.1600, 0.7500);
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][17], 10.000, 20.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][17], 2);
    PlayerTextDrawColor(playerid, FishingTD[playerid][17], -1);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][17], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][17], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][17], 2);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][17], 1);

    FishingTD[playerid][18] = CreatePlayerTextDraw(playerid, 427.700, 372.200, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][18], 22.600, -61.200);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][18], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][18], -358500353);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][18], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][18], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][18], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][18], 1);

    FishingTD[playerid][19] = CreatePlayerTextDraw(playerid, 428.400, 371.400, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][19], 21.200, -59.600);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][19], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][19], -290405146);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][19], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][19], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][19], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][19], 1);

    FishingTD[playerid][20] = CreatePlayerTextDraw(playerid, 431.000, 269.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][20], 13.000, 10.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][20], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][20], 1605691647);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][20], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][20], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][20], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][20], 1);

    FishingTD[playerid][21] = CreatePlayerTextDraw(playerid, 442.000, 272.000, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][21], 2.500, 4.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][21], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][21], 1016055039);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][21], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][21], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][21], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][21], 1);

    FishingTD[playerid][22] = CreatePlayerTextDraw(playerid, 444.000, 270.500, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][22], 1.500, 7.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][22], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][22], 1016055039);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][22], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][22], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][22], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][22], 1);

    FishingTD[playerid][23] = CreatePlayerTextDraw(playerid, 445.500, 269.500, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][23], 1.500, 9.000);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][23], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][23], 1016055039);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][23], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][23], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][23], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][23], 1);

    FishingTD[playerid][24] = CreatePlayerTextDraw(playerid, 433.000, 271.200, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][24], 3.000, 3.500);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][24], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][24], -1);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][24], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][24], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][24], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][24], 1);

    FishingTD[playerid][25] = CreatePlayerTextDraw(playerid, 433.800, 272.100, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][25], 1.400, 1.700);
    PlayerTextDrawAlignment(playerid, FishingTD[playerid][25], 1);
    PlayerTextDrawColor(playerid, FishingTD[playerid][25], 269488383);
    PlayerTextDrawSetShadow(playerid, FishingTD[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, FishingTD[playerid][25], 0);
    PlayerTextDrawBackgroundColor(playerid, FishingTD[playerid][25], 255);
    PlayerTextDrawFont(playerid, FishingTD[playerid][25], 4);
    PlayerTextDrawSetProportional(playerid, FishingTD[playerid][25], 1);

    FishingTDCreated[playerid] = true;
    return 1;
}

DestroyFishingTD(playerid)
{
    if(!FishingTDCreated[playerid]) return 0;

    for(new i; i < FISHING_TD_COUNT; i++)
    {
        PlayerTextDrawDestroy(playerid, FishingTD[playerid][i]);
        FishingTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    }
    FishingTDCreated[playerid] = false;
    return 1;
}

SetFishingCatchZone(playerid, progress)
{
    if(!FishingTDCreated[playerid]) return 0;

    if(progress < 2) progress = 2;
    if(progress > 100) progress = 100;

    new Float:height = FISHING_ZONE_MAX * float(progress) / 100.0;
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][FISHING_TD_ZONE_EDGE], FISHING_ZONE_WIDTH, -height);
    PlayerTextDrawTextSize(playerid, FishingTD[playerid][FISHING_TD_ZONE_FILL], FISHING_ZONE_WIDTH - 1.4, -(height - 1.6));
    PlayerTextDrawShow(playerid, FishingTD[playerid][FISHING_TD_ZONE_EDGE]);
    PlayerTextDrawShow(playerid, FishingTD[playerid][FISHING_TD_ZONE_FILL]);
    return 1;
}
