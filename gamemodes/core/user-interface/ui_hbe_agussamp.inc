/*
 * HBE AgusSamp - panel HBE mini bar horizontal (port desain AgusSamp Studio).
 * Dipilih lewat /hbe -> opsi "HBE AgusSamp".
 * Textdraw player dibuat lazily saat gaya ini pertama dipakai.
 */

#if defined _INC_UI_HBE_AGUSSAMP
	#endinput
#endif
#define _INC_UI_HBE_AGUSSAMP

#define HBEA_G_COUNT 27
#define HBEA_P_COUNT 14

new Text:HBEA_G[HBEA_G_COUNT];
new PlayerText:HBEA_P[MAX_PLAYERS][HBEA_P_COUNT];
new bool:HBEA_GlobalCreated;
new bool:HBEA_Created[MAX_PLAYERS];

CreateHBEA_GlobalTD()
{
	if(HBEA_GlobalCreated) return 1;

	HBEA_G[0] = TextDrawCreate(150.000000, 418.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[0], 4);
	TextDrawLetterSize(HBEA_G[0], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[0], 94.500000, 22.000000);
	TextDrawSetOutline(HBEA_G[0], 1);
	TextDrawSetShadow(HBEA_G[0], 0);
	TextDrawAlignment(HBEA_G[0], 1);
	TextDrawColor(HBEA_G[0], 235802367);
	TextDrawBackgroundColor(HBEA_G[0], 255);
	TextDrawBoxColor(HBEA_G[0], 50);
	TextDrawUseBox(HBEA_G[0], 1);
	TextDrawSetProportional(HBEA_G[0], 1);
	TextDrawSetSelectable(HBEA_G[0], 0);

	HBEA_G[1] = TextDrawCreate(143.000000, 415.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[1], 4);
	TextDrawLetterSize(HBEA_G[1], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[1], 12.000000, 14.500000);
	TextDrawSetOutline(HBEA_G[1], 1);
	TextDrawSetShadow(HBEA_G[1], 0);
	TextDrawAlignment(HBEA_G[1], 1);
	TextDrawColor(HBEA_G[1], 235802367);
	TextDrawBackgroundColor(HBEA_G[1], 255);
	TextDrawBoxColor(HBEA_G[1], 50);
	TextDrawUseBox(HBEA_G[1], 1);
	TextDrawSetProportional(HBEA_G[1], 1);
	TextDrawSetSelectable(HBEA_G[1], 0);

	HBEA_G[2] = TextDrawCreate(143.000000, 428.000000, "ld_beat:chit");
	TextDrawFont(HBEA_G[2], 4);
	TextDrawLetterSize(HBEA_G[2], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[2], 12.000000, 14.500000);
	TextDrawSetOutline(HBEA_G[2], 1);
	TextDrawSetShadow(HBEA_G[2], 0);
	TextDrawAlignment(HBEA_G[2], 1);
	TextDrawColor(HBEA_G[2], 235802367);
	TextDrawBackgroundColor(HBEA_G[2], 255);
	TextDrawBoxColor(HBEA_G[2], 50);
	TextDrawUseBox(HBEA_G[2], 1);
	TextDrawSetProportional(HBEA_G[2], 1);
	TextDrawSetSelectable(HBEA_G[2], 0);

	HBEA_G[3] = TextDrawCreate(239.000000, 415.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[3], 4);
	TextDrawLetterSize(HBEA_G[3], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[3], 12.000000, 14.500000);
	TextDrawSetOutline(HBEA_G[3], 1);
	TextDrawSetShadow(HBEA_G[3], 0);
	TextDrawAlignment(HBEA_G[3], 1);
	TextDrawColor(HBEA_G[3], 235802367);
	TextDrawBackgroundColor(HBEA_G[3], 255);
	TextDrawBoxColor(HBEA_G[3], 50);
	TextDrawUseBox(HBEA_G[3], 1);
	TextDrawSetProportional(HBEA_G[3], 1);
	TextDrawSetSelectable(HBEA_G[3], 0);

	HBEA_G[4] = TextDrawCreate(239.000000, 428.000000, "ld_beat:chit");
	TextDrawFont(HBEA_G[4], 4);
	TextDrawLetterSize(HBEA_G[4], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[4], 12.000000, 14.500000);
	TextDrawSetOutline(HBEA_G[4], 1);
	TextDrawSetShadow(HBEA_G[4], 0);
	TextDrawAlignment(HBEA_G[4], 1);
	TextDrawColor(HBEA_G[4], 235802367);
	TextDrawBackgroundColor(HBEA_G[4], 255);
	TextDrawBoxColor(HBEA_G[4], 50);
	TextDrawUseBox(HBEA_G[4], 1);
	TextDrawSetProportional(HBEA_G[4], 1);
	TextDrawSetSelectable(HBEA_G[4], 0);

	HBEA_G[5] = TextDrawCreate(145.000000, 423.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[5], 4);
	TextDrawLetterSize(HBEA_G[5], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[5], 104.000000, 12.000000);
	TextDrawSetOutline(HBEA_G[5], 1);
	TextDrawSetShadow(HBEA_G[5], 0);
	TextDrawAlignment(HBEA_G[5], 1);
	TextDrawColor(HBEA_G[5], 235802367);
	TextDrawBackgroundColor(HBEA_G[5], 255);
	TextDrawBoxColor(HBEA_G[5], 50);
	TextDrawUseBox(HBEA_G[5], 1);
	TextDrawSetProportional(HBEA_G[5], 1);
	TextDrawSetSelectable(HBEA_G[5], 0);

	HBEA_G[6] = TextDrawCreate(149.000000, 406.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[6], 4);
	TextDrawLetterSize(HBEA_G[6], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[6], 11.000000, 15.000000);
	TextDrawSetOutline(HBEA_G[6], 1);
	TextDrawSetShadow(HBEA_G[6], 0);
	TextDrawAlignment(HBEA_G[6], 1);
	TextDrawColor(HBEA_G[6], 235802367);
	TextDrawBackgroundColor(HBEA_G[6], 255);
	TextDrawBoxColor(HBEA_G[6], 50);
	TextDrawUseBox(HBEA_G[6], 1);
	TextDrawSetProportional(HBEA_G[6], 1);
	TextDrawSetSelectable(HBEA_G[6], 0);

	HBEA_G[7] = TextDrawCreate(151.000000, 415.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[7], 4);
	TextDrawLetterSize(HBEA_G[7], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[7], 29.500000, 12.000000);
	TextDrawSetOutline(HBEA_G[7], 1);
	TextDrawSetShadow(HBEA_G[7], 0);
	TextDrawAlignment(HBEA_G[7], 1);
	TextDrawColor(HBEA_G[7], 235802367);
	TextDrawBackgroundColor(HBEA_G[7], 255);
	TextDrawBoxColor(HBEA_G[7], 50);
	TextDrawUseBox(HBEA_G[7], 1);
	TextDrawSetProportional(HBEA_G[7], 1);
	TextDrawSetSelectable(HBEA_G[7], 0);

	HBEA_G[8] = TextDrawCreate(155.000000, 409.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[8], 4);
	TextDrawLetterSize(HBEA_G[8], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[8], 30.000000, 12.000000);
	TextDrawSetOutline(HBEA_G[8], 1);
	TextDrawSetShadow(HBEA_G[8], 0);
	TextDrawAlignment(HBEA_G[8], 1);
	TextDrawColor(HBEA_G[8], 235802367);
	TextDrawBackgroundColor(HBEA_G[8], 255);
	TextDrawBoxColor(HBEA_G[8], 50);
	TextDrawUseBox(HBEA_G[8], 1);
	TextDrawSetProportional(HBEA_G[8], 1);
	TextDrawSetSelectable(HBEA_G[8], 0);

	HBEA_G[9] = TextDrawCreate(148.000000, 423.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[9], 4);
	TextDrawLetterSize(HBEA_G[9], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[9], 98.000000, 10.500000);
	TextDrawSetOutline(HBEA_G[9], 1);
	TextDrawSetShadow(HBEA_G[9], 0);
	TextDrawAlignment(HBEA_G[9], 1);
	TextDrawColor(HBEA_G[9], -1986153473);
	TextDrawBackgroundColor(HBEA_G[9], 255);
	TextDrawBoxColor(HBEA_G[9], 50);
	TextDrawUseBox(HBEA_G[9], 1);
	TextDrawSetProportional(HBEA_G[9], 1);
	TextDrawSetSelectable(HBEA_G[9], 0);

	HBEA_G[10] = TextDrawCreate(152.000000, 435.500000, "ld_dual:white");
	TextDrawFont(HBEA_G[10], 4);
	TextDrawLetterSize(HBEA_G[10], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[10], 74.500000, 2.500000);
	TextDrawSetOutline(HBEA_G[10], 1);
	TextDrawSetShadow(HBEA_G[10], 0);
	TextDrawAlignment(HBEA_G[10], 1);
	TextDrawColor(HBEA_G[10], -1986153473);
	TextDrawBackgroundColor(HBEA_G[10], 255);
	TextDrawBoxColor(HBEA_G[10], 50);
	TextDrawUseBox(HBEA_G[10], 1);
	TextDrawSetProportional(HBEA_G[10], 1);
	TextDrawSetSelectable(HBEA_G[10], 0);

	HBEA_G[11] = TextDrawCreate(229.000000, 434.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[11], 4);
	TextDrawLetterSize(HBEA_G[11], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[11], 4.000000, 5.000000);
	TextDrawSetOutline(HBEA_G[11], 1);
	TextDrawSetShadow(HBEA_G[11], 0);
	TextDrawAlignment(HBEA_G[11], 1);
	TextDrawColor(HBEA_G[11], -1);
	TextDrawBackgroundColor(HBEA_G[11], 255);
	TextDrawBoxColor(HBEA_G[11], 50);
	TextDrawUseBox(HBEA_G[11], 1);
	TextDrawSetProportional(HBEA_G[11], 1);
	TextDrawSetSelectable(HBEA_G[11], 0);

	HBEA_G[12] = TextDrawCreate(234.000000, 434.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[12], 4);
	TextDrawLetterSize(HBEA_G[12], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[12], 4.000000, 5.000000);
	TextDrawSetOutline(HBEA_G[12], 1);
	TextDrawSetShadow(HBEA_G[12], 0);
	TextDrawAlignment(HBEA_G[12], 1);
	TextDrawColor(HBEA_G[12], -741092353);
	TextDrawBackgroundColor(HBEA_G[12], 255);
	TextDrawBoxColor(HBEA_G[12], 50);
	TextDrawUseBox(HBEA_G[12], 1);
	TextDrawSetProportional(HBEA_G[12], 1);
	TextDrawSetSelectable(HBEA_G[12], 0);

	HBEA_G[13] = TextDrawCreate(239.000000, 434.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[13], 4);
	TextDrawLetterSize(HBEA_G[13], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[13], 4.000000, 5.000000);
	TextDrawSetOutline(HBEA_G[13], 1);
	TextDrawSetShadow(HBEA_G[13], 0);
	TextDrawAlignment(HBEA_G[13], 1);
	TextDrawColor(HBEA_G[13], -741092353);
	TextDrawBackgroundColor(HBEA_G[13], 255);
	TextDrawBoxColor(HBEA_G[13], 50);
	TextDrawUseBox(HBEA_G[13], 1);
	TextDrawSetProportional(HBEA_G[13], 1);
	TextDrawSetSelectable(HBEA_G[13], 0);

	HBEA_G[14] = TextDrawCreate(229.000000, 434.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[14], 4);
	TextDrawLetterSize(HBEA_G[14], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[14], 4.000000, 5.000000);
	TextDrawSetOutline(HBEA_G[14], 1);
	TextDrawSetShadow(HBEA_G[14], 0);
	TextDrawAlignment(HBEA_G[14], 1);
	TextDrawColor(HBEA_G[14], -1);
	TextDrawBackgroundColor(HBEA_G[14], 255);
	TextDrawBoxColor(HBEA_G[14], 50);
	TextDrawUseBox(HBEA_G[14], 1);
	TextDrawSetProportional(HBEA_G[14], 1);
	TextDrawSetSelectable(HBEA_G[14], 0);

	HBEA_G[15] = TextDrawCreate(189.000000, 409.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[15], 4);
	TextDrawLetterSize(HBEA_G[15], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[15], 7.000000, 7.500000);
	TextDrawSetOutline(HBEA_G[15], 1);
	TextDrawSetShadow(HBEA_G[15], 0);
	TextDrawAlignment(HBEA_G[15], 1);
	TextDrawColor(HBEA_G[15], -173064193);
	TextDrawBackgroundColor(HBEA_G[15], 255);
	TextDrawBoxColor(HBEA_G[15], 50);
	TextDrawUseBox(HBEA_G[15], 1);
	TextDrawSetProportional(HBEA_G[15], 1);
	TextDrawSetSelectable(HBEA_G[15], 0);

	HBEA_G[16] = TextDrawCreate(189.000000, 409.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[16], 4);
	TextDrawLetterSize(HBEA_G[16], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[16], 7.000000, 7.500000);
	TextDrawSetOutline(HBEA_G[16], 1);
	TextDrawSetShadow(HBEA_G[16], 0);
	TextDrawAlignment(HBEA_G[16], 1);
	TextDrawColor(HBEA_G[16], -173064193);
	TextDrawBackgroundColor(HBEA_G[16], 255);
	TextDrawBoxColor(HBEA_G[16], 50);
	TextDrawUseBox(HBEA_G[16], 1);
	TextDrawSetProportional(HBEA_G[16], 1);
	TextDrawSetSelectable(HBEA_G[16], 0);

	HBEA_G[17] = TextDrawCreate(189.000000, 408.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[17], 4);
	TextDrawLetterSize(HBEA_G[17], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[17], 7.000000, 6.000000);
	TextDrawSetOutline(HBEA_G[17], 1);
	TextDrawSetShadow(HBEA_G[17], 0);
	TextDrawAlignment(HBEA_G[17], 1);
	TextDrawColor(HBEA_G[17], -92654593);
	TextDrawBackgroundColor(HBEA_G[17], 255);
	TextDrawBoxColor(HBEA_G[17], 50);
	TextDrawUseBox(HBEA_G[17], 1);
	TextDrawSetProportional(HBEA_G[17], 1);
	TextDrawSetSelectable(HBEA_G[17], 0);

	HBEA_G[18] = TextDrawCreate(196.000000, 411.500000, "ld_dual:white");
	TextDrawFont(HBEA_G[18], 4);
	TextDrawLetterSize(HBEA_G[18], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[18], 53.000000, 4.000000);
	TextDrawSetOutline(HBEA_G[18], 1);
	TextDrawSetShadow(HBEA_G[18], 0);
	TextDrawAlignment(HBEA_G[18], 1);
	TextDrawColor(HBEA_G[18], -1094728705);
	TextDrawBackgroundColor(HBEA_G[18], 255);
	TextDrawBoxColor(HBEA_G[18], 50);
	TextDrawUseBox(HBEA_G[18], 1);
	TextDrawSetProportional(HBEA_G[18], 1);
	TextDrawSetSelectable(HBEA_G[18], 0);

	HBEA_G[19] = TextDrawCreate(190.000000, 400.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[19], 4);
	TextDrawLetterSize(HBEA_G[19], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[19], 1.000000, 6.000000);
	TextDrawSetOutline(HBEA_G[19], 1);
	TextDrawSetShadow(HBEA_G[19], 0);
	TextDrawAlignment(HBEA_G[19], 1);
	TextDrawColor(HBEA_G[19], -741092353);
	TextDrawBackgroundColor(HBEA_G[19], 255);
	TextDrawBoxColor(HBEA_G[19], 50);
	TextDrawUseBox(HBEA_G[19], 1);
	TextDrawSetProportional(HBEA_G[19], 1);
	TextDrawSetSelectable(HBEA_G[19], 0);

	HBEA_G[20] = TextDrawCreate(194.000000, 400.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[20], 4);
	TextDrawLetterSize(HBEA_G[20], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[20], 1.000000, 6.000000);
	TextDrawSetOutline(HBEA_G[20], 1);
	TextDrawSetShadow(HBEA_G[20], 0);
	TextDrawAlignment(HBEA_G[20], 1);
	TextDrawColor(HBEA_G[20], -741092353);
	TextDrawBackgroundColor(HBEA_G[20], 255);
	TextDrawBoxColor(HBEA_G[20], 50);
	TextDrawUseBox(HBEA_G[20], 1);
	TextDrawSetProportional(HBEA_G[20], 1);
	TextDrawSetSelectable(HBEA_G[20], 0);

	HBEA_G[21] = TextDrawCreate(190.000000, 405.000000, "ld_dual:white");
	TextDrawFont(HBEA_G[21], 4);
	TextDrawLetterSize(HBEA_G[21], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[21], 5.000000, 1.500000);
	TextDrawSetOutline(HBEA_G[21], 1);
	TextDrawSetShadow(HBEA_G[21], 0);
	TextDrawAlignment(HBEA_G[21], 1);
	TextDrawColor(HBEA_G[21], -741092353);
	TextDrawBackgroundColor(HBEA_G[21], 255);
	TextDrawBoxColor(HBEA_G[21], 50);
	TextDrawUseBox(HBEA_G[21], 1);
	TextDrawSetProportional(HBEA_G[21], 1);
	TextDrawSetSelectable(HBEA_G[21], 0);

	HBEA_G[22] = TextDrawCreate(196.000000, 401.500000, "ld_dual:white");
	TextDrawFont(HBEA_G[22], 4);
	TextDrawLetterSize(HBEA_G[22], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[22], 53.000000, 4.000000);
	TextDrawSetOutline(HBEA_G[22], 1);
	TextDrawSetShadow(HBEA_G[22], 0);
	TextDrawAlignment(HBEA_G[22], 1);
	TextDrawColor(HBEA_G[22], -1094728705);
	TextDrawBackgroundColor(HBEA_G[22], 255);
	TextDrawBoxColor(HBEA_G[22], 50);
	TextDrawUseBox(HBEA_G[22], 1);
	TextDrawSetProportional(HBEA_G[22], 1);
	TextDrawSetSelectable(HBEA_G[22], 0);

	HBEA_G[23] = TextDrawCreate(247.000000, 415.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[23], 4);
	TextDrawLetterSize(HBEA_G[23], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[23], 23.000000, 27.500000);
	TextDrawSetOutline(HBEA_G[23], 1);
	TextDrawSetShadow(HBEA_G[23], 0);
	TextDrawAlignment(HBEA_G[23], 1);
	TextDrawColor(HBEA_G[23], 1683670271);
	TextDrawBackgroundColor(HBEA_G[23], 255);
	TextDrawBoxColor(HBEA_G[23], 50);
	TextDrawUseBox(HBEA_G[23], 1);
	TextDrawSetProportional(HBEA_G[23], 1);
	TextDrawSetSelectable(HBEA_G[23], 0);

	HBEA_G[24] = TextDrawCreate(249.000000, 417.500000, "ld_beat:chit");
	TextDrawFont(HBEA_G[24], 4);
	TextDrawLetterSize(HBEA_G[24], 0.600000, 2.000000);
	TextDrawTextSize(HBEA_G[24], 19.000000, 23.000000);
	TextDrawSetOutline(HBEA_G[24], 1);
	TextDrawSetShadow(HBEA_G[24], 0);
	TextDrawAlignment(HBEA_G[24], 1);
	TextDrawColor(HBEA_G[24], 235802367);
	TextDrawBackgroundColor(HBEA_G[24], 255);
	TextDrawBoxColor(HBEA_G[24], 50);
	TextDrawUseBox(HBEA_G[24], 1);
	TextDrawSetProportional(HBEA_G[24], 1);
	TextDrawSetSelectable(HBEA_G[24], 0);

	HBEA_G[25] = TextDrawCreate(255.000000, 424.000000, "/");
	TextDrawFont(HBEA_G[25], 1);
	TextDrawLetterSize(HBEA_G[25], 0.316666, 0.850000);
	TextDrawTextSize(HBEA_G[25], 400.000000, 17.000000);
	TextDrawSetOutline(HBEA_G[25], 0);
	TextDrawSetShadow(HBEA_G[25], 0);
	TextDrawAlignment(HBEA_G[25], 1);
	TextDrawColor(HBEA_G[25], 1683670271);
	TextDrawBackgroundColor(HBEA_G[25], 255);
	TextDrawBoxColor(HBEA_G[25], 50);
	TextDrawUseBox(HBEA_G[25], 0);
	TextDrawSetProportional(HBEA_G[25], 1);
	TextDrawSetSelectable(HBEA_G[25], 0);

	HBEA_G[26] = TextDrawCreate(257.000000, 425.000000, "/");
	TextDrawFont(HBEA_G[26], 1);
	TextDrawLetterSize(HBEA_G[26], 0.316666, 0.850000);
	TextDrawTextSize(HBEA_G[26], 400.000000, 17.000000);
	TextDrawSetOutline(HBEA_G[26], 0);
	TextDrawSetShadow(HBEA_G[26], 0);
	TextDrawAlignment(HBEA_G[26], 1);
	TextDrawColor(HBEA_G[26], 1683670271);
	TextDrawBackgroundColor(HBEA_G[26], 255);
	TextDrawBoxColor(HBEA_G[26], 50);
	TextDrawUseBox(HBEA_G[26], 0);
	TextDrawSetProportional(HBEA_G[26], 1);
	TextDrawSetSelectable(HBEA_G[26], 0);

	HBEA_GlobalCreated = true;
	return 1;
}

CreateHBEA_PlayerTD(playerid)
{
	HBEA_P[playerid][0] = CreatePlayerTextDraw(playerid, 148.000000, 423.000000, "ld_dual:white");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][0], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][0], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][0], 98.000000, 10.500000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][0], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][0], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][0], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][0], -89338369);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][0], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][0], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][0], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][0], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][0], 0);

	HBEA_P[playerid][1] = CreatePlayerTextDraw(playerid, 150.000000, 423.500000, "ld_beat:chit");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][1], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][1], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][1], 6.000000, 7.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][1], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][1], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][1], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][1], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][1], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][1], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][1], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][1], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][1], 0);

	HBEA_P[playerid][2] = CreatePlayerTextDraw(playerid, 153.000000, 423.500000, "ld_beat:chit");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][2], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][2], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][2], 6.000000, 7.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][2], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][2], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][2], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][2], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][2], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][2], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][2], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][2], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][2], 0);

	HBEA_P[playerid][3] = CreatePlayerTextDraw(playerid, 151.000000, 425.500000, "ld_beat:chit");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][3], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][3], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][3], 7.000000, 7.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][3], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][3], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][3], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][3], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][3], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][3], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][3], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][3], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][3], 0);

	HBEA_P[playerid][4] = CreatePlayerTextDraw(playerid, 152.000000, 435.500000, "ld_dual:white");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][4], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][4], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][4], 74.500000, 2.500000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][4], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][4], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][4], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][4], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][4], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][4], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][4], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][4], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][4], 0);

	HBEA_P[playerid][5] = CreatePlayerTextDraw(playerid, 196.000000, 411.500000, "ld_dual:white");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][5], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][5], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][5], 53.000000, 4.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][5], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][5], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][5], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][5], -72270849);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][5], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][5], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][5], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][5], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][5], 0);

	HBEA_P[playerid][6] = CreatePlayerTextDraw(playerid, 196.000000, 401.500000, "ld_dual:white");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][6], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][6], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][6], 53.000000, 4.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][6], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][6], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][6], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][6], -1933511425);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][6], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][6], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][6], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][6], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][6], 0);

	HBEA_P[playerid][7] = CreatePlayerTextDraw(playerid, 258.000000, 412.000000, "100");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][7], 1);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][7], 0.150000, 0.800000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][7], 400.000000, 36.500000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][7], 0);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][7], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][7], 2);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][7], 1683670271);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][7], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][7], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][7], 0);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][7], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][7], 0);

	HBEA_P[playerid][8] = CreatePlayerTextDraw(playerid, 157.000000, 411.000000, "PING : 0");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][8], 1);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][8], 0.133331, 0.699998);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][8], 400.000000, 36.500000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][8], 0);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][8], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][8], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][8], 1683670271);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][8], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][8], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][8], 0);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][8], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][8], 0);

	HBEA_P[playerid][9] = CreatePlayerTextDraw(playerid, 160.000000, 424.000000, "/");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][9], 1);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][9], 0.233331, 0.649999);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][9], 400.000000, 17.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][9], 0);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][9], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][9], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][9], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][9], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][9], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][9], 0);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][9], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][9], 0);

	HBEA_P[playerid][10] = CreatePlayerTextDraw(playerid, 162.000000, 424.000000, "\\");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][10], 1);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][10], 0.233331, 0.649999);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][10], 400.000000, 17.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][10], 0);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][10], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][10], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][10], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][10], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][10], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][10], 0);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][10], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][10], 0);

	HBEA_P[playerid][11] = CreatePlayerTextDraw(playerid, 164.000000, 424.000000, "/");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][11], 1);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][11], 0.233331, 0.649999);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][11], 400.000000, 17.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][11], 0);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][11], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][11], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][11], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][11], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][11], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][11], 0);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][11], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][11], 0);

	HBEA_P[playerid][12] = CreatePlayerTextDraw(playerid, 166.000000, 424.000000, "\\");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][12], 1);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][12], 0.233331, 0.649999);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][12], 400.000000, 17.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][12], 0);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][12], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][12], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][12], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][12], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][12], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][12], 0);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][12], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][12], 0);

	HBEA_P[playerid][13] = CreatePlayerTextDraw(playerid, 168.000000, 429.000000, "ld_dual:white");
	PlayerTextDrawFont(playerid, HBEA_P[playerid][13], 4);
	PlayerTextDrawLetterSize(playerid, HBEA_P[playerid][13], 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][13], 48.000000, 1.000000);
	PlayerTextDrawSetOutline(playerid, HBEA_P[playerid][13], 1);
	PlayerTextDrawSetShadow(playerid, HBEA_P[playerid][13], 0);
	PlayerTextDrawAlignment(playerid, HBEA_P[playerid][13], 1);
	PlayerTextDrawColor(playerid, HBEA_P[playerid][13], -1);
	PlayerTextDrawBackgroundColor(playerid, HBEA_P[playerid][13], 255);
	PlayerTextDrawBoxColor(playerid, HBEA_P[playerid][13], 50);
	PlayerTextDrawUseBox(playerid, HBEA_P[playerid][13], 1);
	PlayerTextDrawSetProportional(playerid, HBEA_P[playerid][13], 1);
	PlayerTextDrawSetSelectable(playerid, HBEA_P[playerid][13], 0);

	HBEA_Created[playerid] = true;
	return 1;
}

HBEA_Ensure(playerid)
{
	CreateHBEA_GlobalTD();
	if(!HBEA_Created[playerid]) CreateHBEA_PlayerTD(playerid);
	return 1;
}

HBEA_Show(playerid)
{
	HBEA_Ensure(playerid);

	for(new i; i < HBEA_G_COUNT; i++)
		TextDrawShowForPlayer(playerid, HBEA_G[i]);
	for(new i; i < HBEA_P_COUNT; i++)
		PlayerTextDrawShow(playerid, HBEA_P[playerid][i]);

	return 1;
}

HBEA_Hide(playerid)
{
	if(!HBEA_GlobalCreated) return 1;

	for(new i; i < HBEA_G_COUNT; i++)
		TextDrawHideForPlayer(playerid, HBEA_G[i]);
	if(HBEA_Created[playerid])
	{
		for(new i; i < HBEA_P_COUNT; i++)
			PlayerTextDrawHide(playerid, HBEA_P[playerid][i]);
	}

	return 1;
}

HBEA_Update(playerid)
{
	if(HBEStyle[playerid] != HBE_STYLE_AGUSSAMP) return 1;
	if(!HBEA_Created[playerid]) return 1;
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return 1;

	new Float:health, Float:armor;
	GetPlayerHealth(playerid, health);
	GetPlayerArmour(playerid, armor);
	if(health > 100.0) health = 100.0;
	if(armor > 100.0) armor = 100.0;

	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][0], health * 98.0 / 100.0, 10.5);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][4], armor * 74.5 / 100.0, 2.5);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][5], AccountData[playerid][pHunger] * 53.0 / 100.0, 4.0);
	PlayerTextDrawTextSize(playerid, HBEA_P[playerid][6], AccountData[playerid][pThirst] * 53.0 / 100.0, 4.0);

	new str[24];
	format(str, sizeof(str), "%d", AccountData[playerid][pStress]);
	PlayerTextDrawSetString(playerid, HBEA_P[playerid][7], str);

	format(str, sizeof(str), "PING : %d", GetPlayerPing(playerid));
	PlayerTextDrawSetString(playerid, HBEA_P[playerid][8], str);

	if(!HBETDHidden[playerid])
	{
		for(new i; i < HBEA_P_COUNT; i++)
			PlayerTextDrawShow(playerid, HBEA_P[playerid][i]);
	}
	return 1;
}
