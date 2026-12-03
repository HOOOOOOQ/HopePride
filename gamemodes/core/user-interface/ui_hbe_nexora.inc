/*
 * HBE HopePride - dipilih lewat /hbe -> "HBE HopePride"
 * Bar atas = armor, bar bawah = health.
 * Angka di bawah ikon: kuning = hunger, biru = thirst, ungu = stress.
 * TextDraw dibuat saat pertama kali dipakai.
 */

#define HBEN_G_COUNT        (63)

#define HBEN_BAR_ARMOR      (0)
#define HBEN_BAR_HEALTH     (1)
#define HBEN_VAL_HUNGER     (2)
#define HBEN_VAL_THIRST     (3)
#define HBEN_VAL_STRESS     (4)
#define HBEN_P_COUNT        (5)

#define HBEN_BAR_WIDTH      (64.0)
#define HBEN_BAR_HEIGHT     (4.4)

new Text:HBEN_G[HBEN_G_COUNT];
new PlayerText:HBEN_P[MAX_PLAYERS][HBEN_P_COUNT];
new bool:HBEN_GlobalCreated;
new bool:HBEN_Created[MAX_PLAYERS];

static CreateHBEN_GlobalTD()
{
	if(HBEN_GlobalCreated) return 1;

	HBEN_G[0] = TextDrawCreate(627.000, 9.000, "HOPEPRIDE");
	TextDrawLetterSize(HBEN_G[0], 0.2800, 1.2500);
	TextDrawAlignment(HBEN_G[0], 3);
	TextDrawColor(HBEN_G[0], -1);
	TextDrawSetShadow(HBEN_G[0], 1);
	TextDrawSetOutline(HBEN_G[0], 0);
	TextDrawBackgroundColor(HBEN_G[0], 255);
	TextDrawFont(HBEN_G[0], 1);
	TextDrawSetProportional(HBEN_G[0], 1);

	HBEN_G[1] = TextDrawCreate(627.000, 21.000, "R O L E P L A Y");
	TextDrawLetterSize(HBEN_G[1], 0.1400, 0.6500);
	TextDrawAlignment(HBEN_G[1], 3);
	TextDrawColor(HBEN_G[1], -1);
	TextDrawSetShadow(HBEN_G[1], 1);
	TextDrawSetOutline(HBEN_G[1], 0);
	TextDrawBackgroundColor(HBEN_G[1], 255);
	TextDrawFont(HBEN_G[1], 1);
	TextDrawSetProportional(HBEN_G[1], 1);

	HBEN_G[2] = TextDrawCreate(229.500, 392.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[2], 181.000, 46.000);
	TextDrawAlignment(HBEN_G[2], 1);
	TextDrawColor(HBEN_G[2], 67635711);
	TextDrawSetShadow(HBEN_G[2], 0);
	TextDrawSetOutline(HBEN_G[2], 0);
	TextDrawBackgroundColor(HBEN_G[2], 255);
	TextDrawFont(HBEN_G[2], 4);
	TextDrawSetProportional(HBEN_G[2], 1);

	HBEN_G[3] = TextDrawCreate(222.500, 400.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[3], 195.000, 30.000);
	TextDrawAlignment(HBEN_G[3], 1);
	TextDrawColor(HBEN_G[3], 67635711);
	TextDrawSetShadow(HBEN_G[3], 0);
	TextDrawSetOutline(HBEN_G[3], 0);
	TextDrawBackgroundColor(HBEN_G[3], 255);
	TextDrawFont(HBEN_G[3], 4);
	TextDrawSetProportional(HBEN_G[3], 1);

	HBEN_G[4] = TextDrawCreate(222.500, 392.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[4], 14.000, 16.000);
	TextDrawAlignment(HBEN_G[4], 1);
	TextDrawColor(HBEN_G[4], 67635711);
	TextDrawSetShadow(HBEN_G[4], 0);
	TextDrawSetOutline(HBEN_G[4], 0);
	TextDrawBackgroundColor(HBEN_G[4], 255);
	TextDrawFont(HBEN_G[4], 4);
	TextDrawSetProportional(HBEN_G[4], 1);

	HBEN_G[5] = TextDrawCreate(222.500, 422.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[5], 14.000, 16.000);
	TextDrawAlignment(HBEN_G[5], 1);
	TextDrawColor(HBEN_G[5], 67635711);
	TextDrawSetShadow(HBEN_G[5], 0);
	TextDrawSetOutline(HBEN_G[5], 0);
	TextDrawBackgroundColor(HBEN_G[5], 255);
	TextDrawFont(HBEN_G[5], 4);
	TextDrawSetProportional(HBEN_G[5], 1);

	HBEN_G[6] = TextDrawCreate(403.500, 392.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[6], 14.000, 16.000);
	TextDrawAlignment(HBEN_G[6], 1);
	TextDrawColor(HBEN_G[6], 67635711);
	TextDrawSetShadow(HBEN_G[6], 0);
	TextDrawSetOutline(HBEN_G[6], 0);
	TextDrawBackgroundColor(HBEN_G[6], 255);
	TextDrawFont(HBEN_G[6], 4);
	TextDrawSetProportional(HBEN_G[6], 1);

	HBEN_G[7] = TextDrawCreate(403.500, 422.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[7], 14.000, 16.000);
	TextDrawAlignment(HBEN_G[7], 1);
	TextDrawColor(HBEN_G[7], 67635711);
	TextDrawSetShadow(HBEN_G[7], 0);
	TextDrawSetOutline(HBEN_G[7], 0);
	TextDrawBackgroundColor(HBEN_G[7], 255);
	TextDrawFont(HBEN_G[7], 4);
	TextDrawSetProportional(HBEN_G[7], 1);

	HBEN_G[8] = TextDrawCreate(229.500, 408.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[8], 64.000, 4.400);
	TextDrawAlignment(HBEN_G[8], 1);
	TextDrawColor(HBEN_G[8], 1095190527);
	TextDrawSetShadow(HBEN_G[8], 0);
	TextDrawSetOutline(HBEN_G[8], 0);
	TextDrawBackgroundColor(HBEN_G[8], 255);
	TextDrawFont(HBEN_G[8], 4);
	TextDrawSetProportional(HBEN_G[8], 1);

	HBEN_G[9] = TextDrawCreate(229.500, 418.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[9], 64.000, 4.400);
	TextDrawAlignment(HBEN_G[9], 1);
	TextDrawColor(HBEN_G[9], 1095190527);
	TextDrawSetShadow(HBEN_G[9], 0);
	TextDrawSetOutline(HBEN_G[9], 0);
	TextDrawBackgroundColor(HBEN_G[9], 255);
	TextDrawFont(HBEN_G[9], 4);
	TextDrawSetProportional(HBEN_G[9], 1);

	HBEN_G[10] = TextDrawCreate(299.500, 402.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[10], 21.000, 26.000);
	TextDrawAlignment(HBEN_G[10], 1);
	TextDrawColor(HBEN_G[10], 1162892031);
	TextDrawSetShadow(HBEN_G[10], 0);
	TextDrawSetOutline(HBEN_G[10], 0);
	TextDrawBackgroundColor(HBEN_G[10], 255);
	TextDrawFont(HBEN_G[10], 4);
	TextDrawSetProportional(HBEN_G[10], 1);

	HBEN_G[11] = TextDrawCreate(300.300, 403.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[11], 19.400, 24.000);
	TextDrawAlignment(HBEN_G[11], 1);
	TextDrawColor(HBEN_G[11], 270081023);
	TextDrawSetShadow(HBEN_G[11], 0);
	TextDrawSetOutline(HBEN_G[11], 0);
	TextDrawBackgroundColor(HBEN_G[11], 255);
	TextDrawFont(HBEN_G[11], 4);
	TextDrawSetProportional(HBEN_G[11], 1);

	HBEN_G[12] = TextDrawCreate(308.000, 408.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[12], 4.000, 8.000);
	TextDrawAlignment(HBEN_G[12], 1);
	TextDrawColor(HBEN_G[12], -1);
	TextDrawSetShadow(HBEN_G[12], 0);
	TextDrawSetOutline(HBEN_G[12], 0);
	TextDrawBackgroundColor(HBEN_G[12], 255);
	TextDrawFont(HBEN_G[12], 4);
	TextDrawSetProportional(HBEN_G[12], 1);

	HBEN_G[13] = TextDrawCreate(308.000, 406.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[13], 4.000, 4.000);
	TextDrawAlignment(HBEN_G[13], 1);
	TextDrawColor(HBEN_G[13], -1);
	TextDrawSetShadow(HBEN_G[13], 0);
	TextDrawSetOutline(HBEN_G[13], 0);
	TextDrawBackgroundColor(HBEN_G[13], 255);
	TextDrawFont(HBEN_G[13], 4);
	TextDrawSetProportional(HBEN_G[13], 1);

	HBEN_G[14] = TextDrawCreate(308.000, 414.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[14], 4.000, 4.000);
	TextDrawAlignment(HBEN_G[14], 1);
	TextDrawColor(HBEN_G[14], -1);
	TextDrawSetShadow(HBEN_G[14], 0);
	TextDrawSetOutline(HBEN_G[14], 0);
	TextDrawBackgroundColor(HBEN_G[14], 255);
	TextDrawFont(HBEN_G[14], 4);
	TextDrawSetProportional(HBEN_G[14], 1);

	HBEN_G[15] = TextDrawCreate(306.000, 419.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[15], 8.000, 1.000);
	TextDrawAlignment(HBEN_G[15], 1);
	TextDrawColor(HBEN_G[15], -1);
	TextDrawSetShadow(HBEN_G[15], 0);
	TextDrawSetOutline(HBEN_G[15], 0);
	TextDrawBackgroundColor(HBEN_G[15], 255);
	TextDrawFont(HBEN_G[15], 4);
	TextDrawSetProportional(HBEN_G[15], 1);

	HBEN_G[16] = TextDrawCreate(309.500, 419.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[16], 1.000, 4.000);
	TextDrawAlignment(HBEN_G[16], 1);
	TextDrawColor(HBEN_G[16], -1);
	TextDrawSetShadow(HBEN_G[16], 0);
	TextDrawSetOutline(HBEN_G[16], 0);
	TextDrawBackgroundColor(HBEN_G[16], 255);
	TextDrawFont(HBEN_G[16], 4);
	TextDrawSetProportional(HBEN_G[16], 1);

	HBEN_G[17] = TextDrawCreate(307.500, 423.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[17], 5.000, 1.000);
	TextDrawAlignment(HBEN_G[17], 1);
	TextDrawColor(HBEN_G[17], -1);
	TextDrawSetShadow(HBEN_G[17], 0);
	TextDrawSetOutline(HBEN_G[17], 0);
	TextDrawBackgroundColor(HBEN_G[17], 255);
	TextDrawFont(HBEN_G[17], 4);
	TextDrawSetProportional(HBEN_G[17], 1);

	HBEN_G[18] = TextDrawCreate(328.500, 409.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[18], 16.000, 11.000);
	TextDrawAlignment(HBEN_G[18], 1);
	TextDrawColor(HBEN_G[18], -4390657);
	TextDrawSetShadow(HBEN_G[18], 0);
	TextDrawSetOutline(HBEN_G[18], 0);
	TextDrawBackgroundColor(HBEN_G[18], 255);
	TextDrawFont(HBEN_G[18], 4);
	TextDrawSetProportional(HBEN_G[18], 1);

	HBEN_G[19] = TextDrawCreate(330.500, 407.700, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[19], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[19], 1);
	TextDrawColor(HBEN_G[19], -4390657);
	TextDrawSetShadow(HBEN_G[19], 0);
	TextDrawSetOutline(HBEN_G[19], 0);
	TextDrawBackgroundColor(HBEN_G[19], 255);
	TextDrawFont(HBEN_G[19], 4);
	TextDrawSetProportional(HBEN_G[19], 1);

	HBEN_G[20] = TextDrawCreate(330.500, 420.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[20], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[20], 1);
	TextDrawColor(HBEN_G[20], -4390657);
	TextDrawSetShadow(HBEN_G[20], 0);
	TextDrawSetOutline(HBEN_G[20], 0);
	TextDrawBackgroundColor(HBEN_G[20], 255);
	TextDrawFont(HBEN_G[20], 4);
	TextDrawSetProportional(HBEN_G[20], 1);

	HBEN_G[21] = TextDrawCreate(332.500, 405.900, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[21], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[21], 1);
	TextDrawColor(HBEN_G[21], -4390657);
	TextDrawSetShadow(HBEN_G[21], 0);
	TextDrawSetOutline(HBEN_G[21], 0);
	TextDrawBackgroundColor(HBEN_G[21], 255);
	TextDrawFont(HBEN_G[21], 4);
	TextDrawSetProportional(HBEN_G[21], 1);

	HBEN_G[22] = TextDrawCreate(332.500, 422.300, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[22], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[22], 1);
	TextDrawColor(HBEN_G[22], -4390657);
	TextDrawSetShadow(HBEN_G[22], 0);
	TextDrawSetOutline(HBEN_G[22], 0);
	TextDrawBackgroundColor(HBEN_G[22], 255);
	TextDrawFont(HBEN_G[22], 4);
	TextDrawSetProportional(HBEN_G[22], 1);

	HBEN_G[23] = TextDrawCreate(334.500, 404.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[23], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[23], 1);
	TextDrawColor(HBEN_G[23], -4390657);
	TextDrawSetShadow(HBEN_G[23], 0);
	TextDrawSetOutline(HBEN_G[23], 0);
	TextDrawBackgroundColor(HBEN_G[23], 255);
	TextDrawFont(HBEN_G[23], 4);
	TextDrawSetProportional(HBEN_G[23], 1);

	HBEN_G[24] = TextDrawCreate(334.500, 424.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[24], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[24], 1);
	TextDrawColor(HBEN_G[24], -4390657);
	TextDrawSetShadow(HBEN_G[24], 0);
	TextDrawSetOutline(HBEN_G[24], 0);
	TextDrawBackgroundColor(HBEN_G[24], 255);
	TextDrawFont(HBEN_G[24], 4);
	TextDrawSetProportional(HBEN_G[24], 1);

	HBEN_G[25] = TextDrawCreate(333.000, 409.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[25], 2.000, 3.000);
	TextDrawAlignment(HBEN_G[25], 1);
	TextDrawColor(HBEN_G[25], 269488383);
	TextDrawSetShadow(HBEN_G[25], 0);
	TextDrawSetOutline(HBEN_G[25], 0);
	TextDrawBackgroundColor(HBEN_G[25], 255);
	TextDrawFont(HBEN_G[25], 4);
	TextDrawSetProportional(HBEN_G[25], 1);

	HBEN_G[26] = TextDrawCreate(335.500, 409.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[26], 2.000, 3.000);
	TextDrawAlignment(HBEN_G[26], 1);
	TextDrawColor(HBEN_G[26], 269488383);
	TextDrawSetShadow(HBEN_G[26], 0);
	TextDrawSetOutline(HBEN_G[26], 0);
	TextDrawBackgroundColor(HBEN_G[26], 255);
	TextDrawFont(HBEN_G[26], 4);
	TextDrawSetProportional(HBEN_G[26], 1);

	HBEN_G[27] = TextDrawCreate(338.000, 409.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[27], 2.000, 3.000);
	TextDrawAlignment(HBEN_G[27], 1);
	TextDrawColor(HBEN_G[27], 269488383);
	TextDrawSetShadow(HBEN_G[27], 0);
	TextDrawSetOutline(HBEN_G[27], 0);
	TextDrawBackgroundColor(HBEN_G[27], 255);
	TextDrawFont(HBEN_G[27], 4);
	TextDrawSetProportional(HBEN_G[27], 1);

	HBEN_G[28] = TextDrawCreate(333.000, 411.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[28], 7.000, 2.000);
	TextDrawAlignment(HBEN_G[28], 1);
	TextDrawColor(HBEN_G[28], 269488383);
	TextDrawSetShadow(HBEN_G[28], 0);
	TextDrawSetOutline(HBEN_G[28], 0);
	TextDrawBackgroundColor(HBEN_G[28], 255);
	TextDrawFont(HBEN_G[28], 4);
	TextDrawSetProportional(HBEN_G[28], 1);

	HBEN_G[29] = TextDrawCreate(334.500, 413.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[29], 4.000, 5.000);
	TextDrawAlignment(HBEN_G[29], 1);
	TextDrawColor(HBEN_G[29], 269488383);
	TextDrawSetShadow(HBEN_G[29], 0);
	TextDrawSetOutline(HBEN_G[29], 0);
	TextDrawBackgroundColor(HBEN_G[29], 255);
	TextDrawFont(HBEN_G[29], 4);
	TextDrawSetProportional(HBEN_G[29], 1);

	HBEN_G[30] = TextDrawCreate(333.000, 418.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[30], 7.000, 2.000);
	TextDrawAlignment(HBEN_G[30], 1);
	TextDrawColor(HBEN_G[30], 269488383);
	TextDrawSetShadow(HBEN_G[30], 0);
	TextDrawSetOutline(HBEN_G[30], 0);
	TextDrawBackgroundColor(HBEN_G[30], 255);
	TextDrawFont(HBEN_G[30], 4);
	TextDrawSetProportional(HBEN_G[30], 1);

	HBEN_G[31] = TextDrawCreate(349.000, 409.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[31], 16.000, 11.000);
	TextDrawAlignment(HBEN_G[31], 1);
	TextDrawColor(HBEN_G[31], 12582911);
	TextDrawSetShadow(HBEN_G[31], 0);
	TextDrawSetOutline(HBEN_G[31], 0);
	TextDrawBackgroundColor(HBEN_G[31], 255);
	TextDrawFont(HBEN_G[31], 4);
	TextDrawSetProportional(HBEN_G[31], 1);

	HBEN_G[32] = TextDrawCreate(351.000, 407.700, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[32], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[32], 1);
	TextDrawColor(HBEN_G[32], 12582911);
	TextDrawSetShadow(HBEN_G[32], 0);
	TextDrawSetOutline(HBEN_G[32], 0);
	TextDrawBackgroundColor(HBEN_G[32], 255);
	TextDrawFont(HBEN_G[32], 4);
	TextDrawSetProportional(HBEN_G[32], 1);

	HBEN_G[33] = TextDrawCreate(351.000, 420.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[33], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[33], 1);
	TextDrawColor(HBEN_G[33], 12582911);
	TextDrawSetShadow(HBEN_G[33], 0);
	TextDrawSetOutline(HBEN_G[33], 0);
	TextDrawBackgroundColor(HBEN_G[33], 255);
	TextDrawFont(HBEN_G[33], 4);
	TextDrawSetProportional(HBEN_G[33], 1);

	HBEN_G[34] = TextDrawCreate(353.000, 405.900, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[34], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[34], 1);
	TextDrawColor(HBEN_G[34], 12582911);
	TextDrawSetShadow(HBEN_G[34], 0);
	TextDrawSetOutline(HBEN_G[34], 0);
	TextDrawBackgroundColor(HBEN_G[34], 255);
	TextDrawFont(HBEN_G[34], 4);
	TextDrawSetProportional(HBEN_G[34], 1);

	HBEN_G[35] = TextDrawCreate(353.000, 422.300, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[35], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[35], 1);
	TextDrawColor(HBEN_G[35], 12582911);
	TextDrawSetShadow(HBEN_G[35], 0);
	TextDrawSetOutline(HBEN_G[35], 0);
	TextDrawBackgroundColor(HBEN_G[35], 255);
	TextDrawFont(HBEN_G[35], 4);
	TextDrawSetProportional(HBEN_G[35], 1);

	HBEN_G[36] = TextDrawCreate(355.000, 404.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[36], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[36], 1);
	TextDrawColor(HBEN_G[36], 12582911);
	TextDrawSetShadow(HBEN_G[36], 0);
	TextDrawSetOutline(HBEN_G[36], 0);
	TextDrawBackgroundColor(HBEN_G[36], 255);
	TextDrawFont(HBEN_G[36], 4);
	TextDrawSetProportional(HBEN_G[36], 1);

	HBEN_G[37] = TextDrawCreate(355.000, 424.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[37], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[37], 1);
	TextDrawColor(HBEN_G[37], 12582911);
	TextDrawSetShadow(HBEN_G[37], 0);
	TextDrawSetOutline(HBEN_G[37], 0);
	TextDrawBackgroundColor(HBEN_G[37], 255);
	TextDrawFont(HBEN_G[37], 4);
	TextDrawSetProportional(HBEN_G[37], 1);

	HBEN_G[38] = TextDrawCreate(356.400, 410.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[38], 1.200, 3.000);
	TextDrawAlignment(HBEN_G[38], 1);
	TextDrawColor(HBEN_G[38], 269488383);
	TextDrawSetShadow(HBEN_G[38], 0);
	TextDrawSetOutline(HBEN_G[38], 0);
	TextDrawBackgroundColor(HBEN_G[38], 255);
	TextDrawFont(HBEN_G[38], 4);
	TextDrawSetProportional(HBEN_G[38], 1);

	HBEN_G[39] = TextDrawCreate(355.600, 412.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[39], 2.800, 3.000);
	TextDrawAlignment(HBEN_G[39], 1);
	TextDrawColor(HBEN_G[39], 269488383);
	TextDrawSetShadow(HBEN_G[39], 0);
	TextDrawSetOutline(HBEN_G[39], 0);
	TextDrawBackgroundColor(HBEN_G[39], 255);
	TextDrawFont(HBEN_G[39], 4);
	TextDrawSetProportional(HBEN_G[39], 1);

	HBEN_G[40] = TextDrawCreate(353.500, 413.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[40], 7.000, 8.000);
	TextDrawAlignment(HBEN_G[40], 1);
	TextDrawColor(HBEN_G[40], 269488383);
	TextDrawSetShadow(HBEN_G[40], 0);
	TextDrawSetOutline(HBEN_G[40], 0);
	TextDrawBackgroundColor(HBEN_G[40], 255);
	TextDrawFont(HBEN_G[40], 4);
	TextDrawSetProportional(HBEN_G[40], 1);

	HBEN_G[41] = TextDrawCreate(369.500, 409.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[41], 16.000, 11.000);
	TextDrawAlignment(HBEN_G[41], 1);
	TextDrawColor(HBEN_G[41], -1203437569);
	TextDrawSetShadow(HBEN_G[41], 0);
	TextDrawSetOutline(HBEN_G[41], 0);
	TextDrawBackgroundColor(HBEN_G[41], 255);
	TextDrawFont(HBEN_G[41], 4);
	TextDrawSetProportional(HBEN_G[41], 1);

	HBEN_G[42] = TextDrawCreate(371.500, 407.700, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[42], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[42], 1);
	TextDrawColor(HBEN_G[42], -1203437569);
	TextDrawSetShadow(HBEN_G[42], 0);
	TextDrawSetOutline(HBEN_G[42], 0);
	TextDrawBackgroundColor(HBEN_G[42], 255);
	TextDrawFont(HBEN_G[42], 4);
	TextDrawSetProportional(HBEN_G[42], 1);

	HBEN_G[43] = TextDrawCreate(371.500, 420.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[43], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[43], 1);
	TextDrawColor(HBEN_G[43], -1203437569);
	TextDrawSetShadow(HBEN_G[43], 0);
	TextDrawSetOutline(HBEN_G[43], 0);
	TextDrawBackgroundColor(HBEN_G[43], 255);
	TextDrawFont(HBEN_G[43], 4);
	TextDrawSetProportional(HBEN_G[43], 1);

	HBEN_G[44] = TextDrawCreate(373.500, 405.900, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[44], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[44], 1);
	TextDrawColor(HBEN_G[44], -1203437569);
	TextDrawSetShadow(HBEN_G[44], 0);
	TextDrawSetOutline(HBEN_G[44], 0);
	TextDrawBackgroundColor(HBEN_G[44], 255);
	TextDrawFont(HBEN_G[44], 4);
	TextDrawSetProportional(HBEN_G[44], 1);

	HBEN_G[45] = TextDrawCreate(373.500, 422.300, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[45], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[45], 1);
	TextDrawColor(HBEN_G[45], -1203437569);
	TextDrawSetShadow(HBEN_G[45], 0);
	TextDrawSetOutline(HBEN_G[45], 0);
	TextDrawBackgroundColor(HBEN_G[45], 255);
	TextDrawFont(HBEN_G[45], 4);
	TextDrawSetProportional(HBEN_G[45], 1);

	HBEN_G[46] = TextDrawCreate(375.500, 404.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[46], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[46], 1);
	TextDrawColor(HBEN_G[46], -1203437569);
	TextDrawSetShadow(HBEN_G[46], 0);
	TextDrawSetOutline(HBEN_G[46], 0);
	TextDrawBackgroundColor(HBEN_G[46], 255);
	TextDrawFont(HBEN_G[46], 4);
	TextDrawSetProportional(HBEN_G[46], 1);

	HBEN_G[47] = TextDrawCreate(375.500, 424.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[47], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[47], 1);
	TextDrawColor(HBEN_G[47], -1203437569);
	TextDrawSetShadow(HBEN_G[47], 0);
	TextDrawSetOutline(HBEN_G[47], 0);
	TextDrawBackgroundColor(HBEN_G[47], 255);
	TextDrawFont(HBEN_G[47], 4);
	TextDrawSetProportional(HBEN_G[47], 1);

	HBEN_G[48] = TextDrawCreate(375.500, 409.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[48], 4.000, 5.000);
	TextDrawAlignment(HBEN_G[48], 1);
	TextDrawColor(HBEN_G[48], 269488383);
	TextDrawSetShadow(HBEN_G[48], 0);
	TextDrawSetOutline(HBEN_G[48], 0);
	TextDrawBackgroundColor(HBEN_G[48], 255);
	TextDrawFont(HBEN_G[48], 4);
	TextDrawSetProportional(HBEN_G[48], 1);

	HBEN_G[49] = TextDrawCreate(372.500, 412.500, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[49], 4.000, 5.000);
	TextDrawAlignment(HBEN_G[49], 1);
	TextDrawColor(HBEN_G[49], 269488383);
	TextDrawSetShadow(HBEN_G[49], 0);
	TextDrawSetOutline(HBEN_G[49], 0);
	TextDrawBackgroundColor(HBEN_G[49], 255);
	TextDrawFont(HBEN_G[49], 4);
	TextDrawSetProportional(HBEN_G[49], 1);

	HBEN_G[50] = TextDrawCreate(378.500, 412.500, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[50], 4.000, 5.000);
	TextDrawAlignment(HBEN_G[50], 1);
	TextDrawColor(HBEN_G[50], 269488383);
	TextDrawSetShadow(HBEN_G[50], 0);
	TextDrawSetOutline(HBEN_G[50], 0);
	TextDrawBackgroundColor(HBEN_G[50], 255);
	TextDrawFont(HBEN_G[50], 4);
	TextDrawSetProportional(HBEN_G[50], 1);

	HBEN_G[51] = TextDrawCreate(375.500, 416.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[51], 4.000, 5.000);
	TextDrawAlignment(HBEN_G[51], 1);
	TextDrawColor(HBEN_G[51], 269488383);
	TextDrawSetShadow(HBEN_G[51], 0);
	TextDrawSetOutline(HBEN_G[51], 0);
	TextDrawBackgroundColor(HBEN_G[51], 255);
	TextDrawFont(HBEN_G[51], 4);
	TextDrawSetProportional(HBEN_G[51], 1);

	HBEN_G[52] = TextDrawCreate(390.000, 409.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[52], 16.000, 11.000);
	TextDrawAlignment(HBEN_G[52], 1);
	TextDrawColor(HBEN_G[52], -1510014721);
	TextDrawSetShadow(HBEN_G[52], 0);
	TextDrawSetOutline(HBEN_G[52], 0);
	TextDrawBackgroundColor(HBEN_G[52], 255);
	TextDrawFont(HBEN_G[52], 4);
	TextDrawSetProportional(HBEN_G[52], 1);

	HBEN_G[53] = TextDrawCreate(392.000, 407.700, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[53], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[53], 1);
	TextDrawColor(HBEN_G[53], -1510014721);
	TextDrawSetShadow(HBEN_G[53], 0);
	TextDrawSetOutline(HBEN_G[53], 0);
	TextDrawBackgroundColor(HBEN_G[53], 255);
	TextDrawFont(HBEN_G[53], 4);
	TextDrawSetProportional(HBEN_G[53], 1);

	HBEN_G[54] = TextDrawCreate(392.000, 420.500, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[54], 12.000, 1.800);
	TextDrawAlignment(HBEN_G[54], 1);
	TextDrawColor(HBEN_G[54], -1510014721);
	TextDrawSetShadow(HBEN_G[54], 0);
	TextDrawSetOutline(HBEN_G[54], 0);
	TextDrawBackgroundColor(HBEN_G[54], 255);
	TextDrawFont(HBEN_G[54], 4);
	TextDrawSetProportional(HBEN_G[54], 1);

	HBEN_G[55] = TextDrawCreate(394.000, 405.900, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[55], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[55], 1);
	TextDrawColor(HBEN_G[55], -1510014721);
	TextDrawSetShadow(HBEN_G[55], 0);
	TextDrawSetOutline(HBEN_G[55], 0);
	TextDrawBackgroundColor(HBEN_G[55], 255);
	TextDrawFont(HBEN_G[55], 4);
	TextDrawSetProportional(HBEN_G[55], 1);

	HBEN_G[56] = TextDrawCreate(394.000, 422.300, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[56], 8.000, 1.800);
	TextDrawAlignment(HBEN_G[56], 1);
	TextDrawColor(HBEN_G[56], -1510014721);
	TextDrawSetShadow(HBEN_G[56], 0);
	TextDrawSetOutline(HBEN_G[56], 0);
	TextDrawBackgroundColor(HBEN_G[56], 255);
	TextDrawFont(HBEN_G[56], 4);
	TextDrawSetProportional(HBEN_G[56], 1);

	HBEN_G[57] = TextDrawCreate(396.000, 404.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[57], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[57], 1);
	TextDrawColor(HBEN_G[57], -1510014721);
	TextDrawSetShadow(HBEN_G[57], 0);
	TextDrawSetOutline(HBEN_G[57], 0);
	TextDrawBackgroundColor(HBEN_G[57], 255);
	TextDrawFont(HBEN_G[57], 4);
	TextDrawSetProportional(HBEN_G[57], 1);

	HBEN_G[58] = TextDrawCreate(396.000, 424.100, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[58], 4.000, 1.800);
	TextDrawAlignment(HBEN_G[58], 1);
	TextDrawColor(HBEN_G[58], -1510014721);
	TextDrawSetShadow(HBEN_G[58], 0);
	TextDrawSetOutline(HBEN_G[58], 0);
	TextDrawBackgroundColor(HBEN_G[58], 255);
	TextDrawFont(HBEN_G[58], 4);
	TextDrawSetProportional(HBEN_G[58], 1);

	HBEN_G[59] = TextDrawCreate(394.000, 415.000, "LD_BEAT:chit");
	TextDrawTextSize(HBEN_G[59], 8.000, 5.000);
	TextDrawAlignment(HBEN_G[59], 1);
	TextDrawColor(HBEN_G[59], 269488383);
	TextDrawSetShadow(HBEN_G[59], 0);
	TextDrawSetOutline(HBEN_G[59], 0);
	TextDrawBackgroundColor(HBEN_G[59], 255);
	TextDrawFont(HBEN_G[59], 4);
	TextDrawSetProportional(HBEN_G[59], 1);

	HBEN_G[60] = TextDrawCreate(395.000, 410.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[60], 1.000, 5.000);
	TextDrawAlignment(HBEN_G[60], 1);
	TextDrawColor(HBEN_G[60], 269488383);
	TextDrawSetShadow(HBEN_G[60], 0);
	TextDrawSetOutline(HBEN_G[60], 0);
	TextDrawBackgroundColor(HBEN_G[60], 255);
	TextDrawFont(HBEN_G[60], 4);
	TextDrawSetProportional(HBEN_G[60], 1);

	HBEN_G[61] = TextDrawCreate(397.500, 410.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[61], 1.000, 5.000);
	TextDrawAlignment(HBEN_G[61], 1);
	TextDrawColor(HBEN_G[61], 269488383);
	TextDrawSetShadow(HBEN_G[61], 0);
	TextDrawSetOutline(HBEN_G[61], 0);
	TextDrawBackgroundColor(HBEN_G[61], 255);
	TextDrawFont(HBEN_G[61], 4);
	TextDrawSetProportional(HBEN_G[61], 1);

	HBEN_G[62] = TextDrawCreate(400.000, 410.000, "LD_SPAC:white");
	TextDrawTextSize(HBEN_G[62], 1.000, 5.000);
	TextDrawAlignment(HBEN_G[62], 1);
	TextDrawColor(HBEN_G[62], 269488383);
	TextDrawSetShadow(HBEN_G[62], 0);
	TextDrawSetOutline(HBEN_G[62], 0);
	TextDrawBackgroundColor(HBEN_G[62], 255);
	TextDrawFont(HBEN_G[62], 4);
	TextDrawSetProportional(HBEN_G[62], 1);

	HBEN_GlobalCreated = true;
	return 1;
}

static CreateHBEN_PlayerTD(playerid)
{
	if(HBEN_Created[playerid]) return 1;

	HBEN_P[playerid][HBEN_BAR_ARMOR] = CreatePlayerTextDraw(playerid, 229.500, 408.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], 51.200, 4.400);
	PlayerTextDrawAlignment(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], 1);
	PlayerTextDrawColor(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], -875112193);
	PlayerTextDrawSetShadow(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], 0);
	PlayerTextDrawSetOutline(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], 0);
	PlayerTextDrawBackgroundColor(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], 255);
	PlayerTextDrawFont(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], 4);
	PlayerTextDrawSetProportional(playerid, HBEN_P[playerid][HBEN_BAR_ARMOR], 1);

	HBEN_P[playerid][HBEN_BAR_HEALTH] = CreatePlayerTextDraw(playerid, 229.500, 418.000, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], 51.200, 4.400);
	PlayerTextDrawAlignment(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], 1);
	PlayerTextDrawColor(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], -12235777);
	PlayerTextDrawSetShadow(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], 0);
	PlayerTextDrawSetOutline(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], 0);
	PlayerTextDrawBackgroundColor(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], 255);
	PlayerTextDrawFont(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], 4);
	PlayerTextDrawSetProportional(playerid, HBEN_P[playerid][HBEN_BAR_HEALTH], 1);

	HBEN_P[playerid][HBEN_VAL_HUNGER] = CreatePlayerTextDraw(playerid, 336.500, 427.500, "100");
	PlayerTextDrawLetterSize(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], 0.1400, 0.7000);
	PlayerTextDrawAlignment(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], 2);
	PlayerTextDrawColor(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], -1);
	PlayerTextDrawSetShadow(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], 0);
	PlayerTextDrawSetOutline(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], 0);
	PlayerTextDrawBackgroundColor(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], 255);
	PlayerTextDrawFont(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], 1);
	PlayerTextDrawSetProportional(playerid, HBEN_P[playerid][HBEN_VAL_HUNGER], 1);

	HBEN_P[playerid][HBEN_VAL_THIRST] = CreatePlayerTextDraw(playerid, 357.000, 427.500, "100");
	PlayerTextDrawLetterSize(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], 0.1400, 0.7000);
	PlayerTextDrawAlignment(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], 2);
	PlayerTextDrawColor(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], -1);
	PlayerTextDrawSetShadow(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], 0);
	PlayerTextDrawSetOutline(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], 0);
	PlayerTextDrawBackgroundColor(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], 255);
	PlayerTextDrawFont(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], 1);
	PlayerTextDrawSetProportional(playerid, HBEN_P[playerid][HBEN_VAL_THIRST], 1);

	HBEN_P[playerid][HBEN_VAL_STRESS] = CreatePlayerTextDraw(playerid, 377.500, 427.500, "100");
	PlayerTextDrawLetterSize(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], 0.1400, 0.7000);
	PlayerTextDrawAlignment(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], 2);
	PlayerTextDrawColor(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], -1);
	PlayerTextDrawSetShadow(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], 0);
	PlayerTextDrawSetOutline(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], 0);
	PlayerTextDrawBackgroundColor(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], 255);
	PlayerTextDrawFont(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], 1);
	PlayerTextDrawSetProportional(playerid, HBEN_P[playerid][HBEN_VAL_STRESS], 1);

	HBEN_Created[playerid] = true;
	return 1;
}

HBEN_Ensure(playerid)
{
	CreateHBEN_GlobalTD();
	CreateHBEN_PlayerTD(playerid);
	return 1;
}

static HBEN_Clamp(value)
{
	if(value < 0) return 0;
	if(value > 100) return 100;
	return value;
}

static HBEN_SetBar(playerid, index, value)
{
	if(value <= 0)
	{
		PlayerTextDrawHide(playerid, HBEN_P[playerid][index]);
		return 0;
	}
	PlayerTextDrawTextSize(playerid, HBEN_P[playerid][index], HBEN_BAR_WIDTH * float(value) / 100.0, HBEN_BAR_HEIGHT);
	PlayerTextDrawShow(playerid, HBEN_P[playerid][index]);
	return 1;
}

static HBEN_SetValue(playerid, index, value)
{
	new str[8];
	format(str, sizeof(str), "%d", HBEN_Clamp(value));
	PlayerTextDrawSetString(playerid, HBEN_P[playerid][index], str);
	PlayerTextDrawShow(playerid, HBEN_P[playerid][index]);
}

// Hanya dipanggil saat HBE memang sedang terlihat
static HBEN_Refresh(playerid)
{
	new Float:health, Float:armor;
	GetPlayerHealth(playerid, health);
	GetPlayerArmour(playerid, armor);

	HBEN_SetBar(playerid, HBEN_BAR_ARMOR, HBEN_Clamp(floatround(armor)));
	HBEN_SetBar(playerid, HBEN_BAR_HEALTH, HBEN_Clamp(floatround(health)));
	HBEN_SetValue(playerid, HBEN_VAL_HUNGER, AccountData[playerid][pHunger]);
	HBEN_SetValue(playerid, HBEN_VAL_THIRST, AccountData[playerid][pThirst]);
	HBEN_SetValue(playerid, HBEN_VAL_STRESS, AccountData[playerid][pStress]);
}

HBEN_Show(playerid)
{
	HBEN_Ensure(playerid);

	for(new i; i < HBEN_G_COUNT; i++)
		TextDrawShowForPlayer(playerid, HBEN_G[i]);

	HBEN_Refresh(playerid);
	return 1;
}

HBEN_Hide(playerid)
{
	if(HBEN_GlobalCreated)
	{
		for(new i; i < HBEN_G_COUNT; i++)
			TextDrawHideForPlayer(playerid, HBEN_G[i]);
	}
	if(HBEN_Created[playerid])
	{
		for(new i; i < HBEN_P_COUNT; i++)
			PlayerTextDrawHide(playerid, HBEN_P[playerid][i]);
	}
	return 1;
}

HBEN_Update(playerid)
{
	if(HBEStyle[playerid] != HBE_STYLE_HOPEPRIDE) return 1;
	if(!HBEN_Created[playerid] || HBETDHidden[playerid]) return 1;
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return 1;

	HBEN_Refresh(playerid);
	return 1;
}
