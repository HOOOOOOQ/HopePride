new Text:WARGABARU[56];
new PlayerText:PWARGABARU[MAX_PLAYERS];

CreateWargaBaruTD()
{
    WARGABARU[0] = TextDrawCreate(349.505, 384.490, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[0], 176.667, 50.607);
    TextDrawAlignment(WARGABARU[0], 1);
    TextDrawColor(WARGABARU[0], 271329791);
    TextDrawSetShadow(WARGABARU[0], 0);
    TextDrawSetOutline(WARGABARU[0], 0);
    TextDrawBackgroundColor(WARGABARU[0], 255);
    TextDrawFont(WARGABARU[0], 4);
    TextDrawSetProportional(WARGABARU[0], 1);

    WARGABARU[1] = TextDrawCreate(353.505, 379.512, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[1], 168.667, 60.563);
    TextDrawAlignment(WARGABARU[1], 1);
    TextDrawColor(WARGABARU[1], 271329791);
    TextDrawSetShadow(WARGABARU[1], 0);
    TextDrawSetOutline(WARGABARU[1], 0);
    TextDrawBackgroundColor(WARGABARU[1], 255);
    TextDrawFont(WARGABARU[1], 4);
    TextDrawSetProportional(WARGABARU[1], 1);

    WARGABARU[2] = TextDrawCreate(347.410, 376.905, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[2], 12.190, 15.170);
    TextDrawAlignment(WARGABARU[2], 1);
    TextDrawColor(WARGABARU[2], 271329791);
    TextDrawSetShadow(WARGABARU[2], 0);
    TextDrawSetOutline(WARGABARU[2], 0);
    TextDrawBackgroundColor(WARGABARU[2], 255);
    TextDrawFont(WARGABARU[2], 4);
    TextDrawSetProportional(WARGABARU[2], 1);

    WARGABARU[3] = TextDrawCreate(516.077, 376.905, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[3], 12.190, 15.170);
    TextDrawAlignment(WARGABARU[3], 1);
    TextDrawColor(WARGABARU[3], 271329791);
    TextDrawSetShadow(WARGABARU[3], 0);
    TextDrawSetOutline(WARGABARU[3], 0);
    TextDrawBackgroundColor(WARGABARU[3], 255);
    TextDrawFont(WARGABARU[3], 4);
    TextDrawSetProportional(WARGABARU[3], 1);

    WARGABARU[4] = TextDrawCreate(347.410, 427.512, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[4], 12.190, 15.170);
    TextDrawAlignment(WARGABARU[4], 1);
    TextDrawColor(WARGABARU[4], 271329791);
    TextDrawSetShadow(WARGABARU[4], 0);
    TextDrawSetOutline(WARGABARU[4], 0);
    TextDrawBackgroundColor(WARGABARU[4], 255);
    TextDrawFont(WARGABARU[4], 4);
    TextDrawSetProportional(WARGABARU[4], 1);

    WARGABARU[5] = TextDrawCreate(516.077, 427.512, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[5], 12.190, 15.170);
    TextDrawAlignment(WARGABARU[5], 1);
    TextDrawColor(WARGABARU[5], 271329791);
    TextDrawSetShadow(WARGABARU[5], 0);
    TextDrawSetOutline(WARGABARU[5], 0);
    TextDrawBackgroundColor(WARGABARU[5], 255);
    TextDrawFont(WARGABARU[5], 4);
    TextDrawSetProportional(WARGABARU[5], 1);

    WARGABARU[6] = TextDrawCreate(349.839, 384.490, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[6], 176.000, 50.607);
    TextDrawAlignment(WARGABARU[6], 1);
    TextDrawColor(WARGABARU[6], 168561919);
    TextDrawSetShadow(WARGABARU[6], 0);
    TextDrawSetOutline(WARGABARU[6], 0);
    TextDrawBackgroundColor(WARGABARU[6], 255);
    TextDrawFont(WARGABARU[6], 4);
    TextDrawSetProportional(WARGABARU[6], 1);

    WARGABARU[7] = TextDrawCreate(353.505, 379.927, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[7], 168.667, 59.733);
    TextDrawAlignment(WARGABARU[7], 1);
    TextDrawColor(WARGABARU[7], 168561919);
    TextDrawSetShadow(WARGABARU[7], 0);
    TextDrawSetOutline(WARGABARU[7], 0);
    TextDrawBackgroundColor(WARGABARU[7], 255);
    TextDrawFont(WARGABARU[7], 4);
    TextDrawSetProportional(WARGABARU[7], 1);

    WARGABARU[8] = TextDrawCreate(347.918, 377.537, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[8], 11.175, 13.906);
    TextDrawAlignment(WARGABARU[8], 1);
    TextDrawColor(WARGABARU[8], 168561919);
    TextDrawSetShadow(WARGABARU[8], 0);
    TextDrawSetOutline(WARGABARU[8], 0);
    TextDrawBackgroundColor(WARGABARU[8], 255);
    TextDrawFont(WARGABARU[8], 4);
    TextDrawSetProportional(WARGABARU[8], 1);

    WARGABARU[9] = TextDrawCreate(516.585, 377.537, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[9], 11.175, 13.906);
    TextDrawAlignment(WARGABARU[9], 1);
    TextDrawColor(WARGABARU[9], 168561919);
    TextDrawSetShadow(WARGABARU[9], 0);
    TextDrawSetOutline(WARGABARU[9], 0);
    TextDrawBackgroundColor(WARGABARU[9], 255);
    TextDrawFont(WARGABARU[9], 4);
    TextDrawSetProportional(WARGABARU[9], 1);

    WARGABARU[10] = TextDrawCreate(347.918, 428.145, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[10], 11.175, 13.906);
    TextDrawAlignment(WARGABARU[10], 1);
    TextDrawColor(WARGABARU[10], 168561919);
    TextDrawSetShadow(WARGABARU[10], 0);
    TextDrawSetOutline(WARGABARU[10], 0);
    TextDrawBackgroundColor(WARGABARU[10], 255);
    TextDrawFont(WARGABARU[10], 4);
    TextDrawSetProportional(WARGABARU[10], 1);

    WARGABARU[11] = TextDrawCreate(516.585, 428.145, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[11], 11.175, 13.906);
    TextDrawAlignment(WARGABARU[11], 1);
    TextDrawColor(WARGABARU[11], 168561919);
    TextDrawSetShadow(WARGABARU[11], 0);
    TextDrawSetOutline(WARGABARU[11], 0);
    TextDrawBackgroundColor(WARGABARU[11], 255);
    TextDrawFont(WARGABARU[11], 4);
    TextDrawSetProportional(WARGABARU[11], 1);

    WARGABARU[12] = TextDrawCreate(355.839, 388.638, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[12], 8.667, 5.807);
    TextDrawAlignment(WARGABARU[12], 1);
    TextDrawColor(WARGABARU[12], 186719999);
    TextDrawSetShadow(WARGABARU[12], 0);
    TextDrawSetOutline(WARGABARU[12], 0);
    TextDrawBackgroundColor(WARGABARU[12], 255);
    TextDrawFont(WARGABARU[12], 4);
    TextDrawSetProportional(WARGABARU[12], 1);

    WARGABARU[13] = TextDrawCreate(357.839, 386.150, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[13], 4.667, 10.785);
    TextDrawAlignment(WARGABARU[13], 1);
    TextDrawColor(WARGABARU[13], 186719999);
    TextDrawSetShadow(WARGABARU[13], 0);
    TextDrawSetOutline(WARGABARU[13], 0);
    TextDrawBackgroundColor(WARGABARU[13], 255);
    TextDrawFont(WARGABARU[13], 4);
    TextDrawSetProportional(WARGABARU[13], 1);

    WARGABARU[14] = TextDrawCreate(354.791, 384.846, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[14], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[14], 1);
    TextDrawColor(WARGABARU[14], 186719999);
    TextDrawSetShadow(WARGABARU[14], 0);
    TextDrawSetOutline(WARGABARU[14], 0);
    TextDrawBackgroundColor(WARGABARU[14], 255);
    TextDrawFont(WARGABARU[14], 4);
    TextDrawSetProportional(WARGABARU[14], 1);

    WARGABARU[15] = TextDrawCreate(359.458, 384.846, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[15], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[15], 1);
    TextDrawColor(WARGABARU[15], 186719999);
    TextDrawSetShadow(WARGABARU[15], 0);
    TextDrawSetOutline(WARGABARU[15], 0);
    TextDrawBackgroundColor(WARGABARU[15], 255);
    TextDrawFont(WARGABARU[15], 4);
    TextDrawSetProportional(WARGABARU[15], 1);

    WARGABARU[16] = TextDrawCreate(354.791, 390.653, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[16], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[16], 1);
    TextDrawColor(WARGABARU[16], 186719999);
    TextDrawSetShadow(WARGABARU[16], 0);
    TextDrawSetOutline(WARGABARU[16], 0);
    TextDrawBackgroundColor(WARGABARU[16], 255);
    TextDrawFont(WARGABARU[16], 4);
    TextDrawSetProportional(WARGABARU[16], 1);

    WARGABARU[17] = TextDrawCreate(359.458, 390.653, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[17], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[17], 1);
    TextDrawColor(WARGABARU[17], 186719999);
    TextDrawSetShadow(WARGABARU[17], 0);
    TextDrawSetOutline(WARGABARU[17], 0);
    TextDrawBackgroundColor(WARGABARU[17], 255);
    TextDrawFont(WARGABARU[17], 4);
    TextDrawSetProportional(WARGABARU[17], 1);

    WARGABARU[18] = TextDrawCreate(358.172, 388.994, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[18], 4.000, 2.963);
    TextDrawAlignment(WARGABARU[18], 1);
    TextDrawColor(WARGABARU[18], 768917503);
    TextDrawSetShadow(WARGABARU[18], 0);
    TextDrawSetOutline(WARGABARU[18], 0);
    TextDrawBackgroundColor(WARGABARU[18], 255);
    TextDrawFont(WARGABARU[18], 4);
    TextDrawSetProportional(WARGABARU[18], 1);

    WARGABARU[19] = TextDrawCreate(358.458, 388.638, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[19], 3.429, 0.356);
    TextDrawAlignment(WARGABARU[19], 1);
    TextDrawColor(WARGABARU[19], 768917503);
    TextDrawSetShadow(WARGABARU[19], 0);
    TextDrawSetOutline(WARGABARU[19], 0);
    TextDrawBackgroundColor(WARGABARU[19], 255);
    TextDrawFont(WARGABARU[19], 4);
    TextDrawSetProportional(WARGABARU[19], 1);

    WARGABARU[20] = TextDrawCreate(358.022, 388.452, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[20], 0.871, 1.084);
    TextDrawAlignment(WARGABARU[20], 1);
    TextDrawColor(WARGABARU[20], 768917503);
    TextDrawSetShadow(WARGABARU[20], 0);
    TextDrawSetOutline(WARGABARU[20], 0);
    TextDrawBackgroundColor(WARGABARU[20], 255);
    TextDrawFont(WARGABARU[20], 4);
    TextDrawSetProportional(WARGABARU[20], 1);

    WARGABARU[21] = TextDrawCreate(361.451, 388.452, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[21], 0.871, 1.084);
    TextDrawAlignment(WARGABARU[21], 1);
    TextDrawColor(WARGABARU[21], 768917503);
    TextDrawSetShadow(WARGABARU[21], 0);
    TextDrawSetOutline(WARGABARU[21], 0);
    TextDrawBackgroundColor(WARGABARU[21], 255);
    TextDrawFont(WARGABARU[21], 4);
    TextDrawSetProportional(WARGABARU[21], 1);

    WARGABARU[22] = TextDrawCreate(357.124, 388.164, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[22], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[22], 1);
    TextDrawColor(WARGABARU[22], 768917503);
    TextDrawSetShadow(WARGABARU[22], 0);
    TextDrawSetOutline(WARGABARU[22], 0);
    TextDrawBackgroundColor(WARGABARU[22], 255);
    TextDrawFont(WARGABARU[22], 4);
    TextDrawSetProportional(WARGABARU[22], 1);

    WARGABARU[23] = TextDrawCreate(357.124, 388.164, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[23], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[23], 1);
    TextDrawColor(WARGABARU[23], 768917503);
    TextDrawSetShadow(WARGABARU[23], 0);
    TextDrawSetOutline(WARGABARU[23], 0);
    TextDrawBackgroundColor(WARGABARU[23], 255);
    TextDrawFont(WARGABARU[23], 4);
    TextDrawSetProportional(WARGABARU[23], 1);

    WARGABARU[24] = TextDrawCreate(367.505, 387.809, "WARGA BARU");
    TextDrawLetterSize(WARGABARU[24], 0.1534, 0.7239);
    TextDrawTextSize(WARGABARU[24], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[24], 1);
    TextDrawColor(WARGABARU[24], -117768961);
    TextDrawSetShadow(WARGABARU[24], 0);
    TextDrawSetOutline(WARGABARU[24], 0);
    TextDrawBackgroundColor(WARGABARU[24], 255);
    TextDrawFont(WARGABARU[24], 1);
    TextDrawSetProportional(WARGABARU[24], 1);

    WARGABARU[25] = TextDrawCreate(415.474, 389.014, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[25], 4.063, 5.057);
    TextDrawAlignment(WARGABARU[25], 1);
    TextDrawColor(WARGABARU[25], 305673215);
    TextDrawSetShadow(WARGABARU[25], 0);
    TextDrawSetOutline(WARGABARU[25], 0);
    TextDrawBackgroundColor(WARGABARU[25], 255);
    TextDrawFont(WARGABARU[25], 4);
    TextDrawSetProportional(WARGABARU[25], 1);

    WARGABARU[26] = TextDrawCreate(425.339, 387.394, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[26], 40.667, 8.711);
    TextDrawAlignment(WARGABARU[26], 1);
    TextDrawColor(WARGABARU[26], 203760383);
    TextDrawSetShadow(WARGABARU[26], 0);
    TextDrawSetOutline(WARGABARU[26], 0);
    TextDrawBackgroundColor(WARGABARU[26], 255);
    TextDrawFont(WARGABARU[26], 4);
    TextDrawSetProportional(WARGABARU[26], 1);

    WARGABARU[27] = TextDrawCreate(420.005, 385.112, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[27], 10.667, 13.274);
    TextDrawAlignment(WARGABARU[27], 1);
    TextDrawColor(WARGABARU[27], 203760383);
    TextDrawSetShadow(WARGABARU[27], 0);
    TextDrawSetOutline(WARGABARU[27], 0);
    TextDrawBackgroundColor(WARGABARU[27], 255);
    TextDrawFont(WARGABARU[27], 4);
    TextDrawSetProportional(WARGABARU[27], 1);

    WARGABARU[28] = TextDrawCreate(460.672, 385.112, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[28], 10.667, 13.274);
    TextDrawAlignment(WARGABARU[28], 1);
    TextDrawColor(WARGABARU[28], 203760383);
    TextDrawSetShadow(WARGABARU[28], 0);
    TextDrawSetOutline(WARGABARU[28], 0);
    TextDrawBackgroundColor(WARGABARU[28], 255);
    TextDrawFont(WARGABARU[28], 4);
    TextDrawSetProportional(WARGABARU[28], 1);

    WARGABARU[29] = TextDrawCreate(426.331, 390.080, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[29], 1.016, 1.264);
    TextDrawAlignment(WARGABARU[29], 1);
    TextDrawColor(WARGABARU[29], 768917503);
    TextDrawSetShadow(WARGABARU[29], 0);
    TextDrawSetOutline(WARGABARU[29], 0);
    TextDrawBackgroundColor(WARGABARU[29], 255);
    TextDrawFont(WARGABARU[29], 4);
    TextDrawSetProportional(WARGABARU[29], 1);

    WARGABARU[30] = TextDrawCreate(427.331, 390.080, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[30], 1.016, 1.264);
    TextDrawAlignment(WARGABARU[30], 1);
    TextDrawColor(WARGABARU[30], 768917503);
    TextDrawSetShadow(WARGABARU[30], 0);
    TextDrawSetOutline(WARGABARU[30], 0);
    TextDrawBackgroundColor(WARGABARU[30], 255);
    TextDrawFont(WARGABARU[30], 4);
    TextDrawSetProportional(WARGABARU[30], 1);

    WARGABARU[31] = TextDrawCreate(425.664, 391.325, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[31], 1.016, 1.264);
    TextDrawAlignment(WARGABARU[31], 1);
    TextDrawColor(WARGABARU[31], 768917503);
    TextDrawSetShadow(WARGABARU[31], 0);
    TextDrawSetOutline(WARGABARU[31], 0);
    TextDrawBackgroundColor(WARGABARU[31], 255);
    TextDrawFont(WARGABARU[31], 4);
    TextDrawSetProportional(WARGABARU[31], 1);

    WARGABARU[32] = TextDrawCreate(426.664, 391.325, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[32], 1.016, 1.264);
    TextDrawAlignment(WARGABARU[32], 1);
    TextDrawColor(WARGABARU[32], 768917503);
    TextDrawSetShadow(WARGABARU[32], 0);
    TextDrawSetOutline(WARGABARU[32], 0);
    TextDrawBackgroundColor(WARGABARU[32], 255);
    TextDrawFont(WARGABARU[32], 4);
    TextDrawSetProportional(WARGABARU[32], 1);

    WARGABARU[33] = TextDrawCreate(427.664, 391.325, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[33], 1.016, 1.264);
    TextDrawAlignment(WARGABARU[33], 1);
    TextDrawColor(WARGABARU[33], 768917503);
    TextDrawSetShadow(WARGABARU[33], 0);
    TextDrawSetOutline(WARGABARU[33], 0);
    TextDrawBackgroundColor(WARGABARU[33], 255);
    TextDrawFont(WARGABARU[33], 4);
    TextDrawSetProportional(WARGABARU[33], 1);

    WARGABARU[34] = TextDrawCreate(426.331, 392.569, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[34], 1.016, 1.264);
    TextDrawAlignment(WARGABARU[34], 1);
    TextDrawColor(WARGABARU[34], 768917503);
    TextDrawSetShadow(WARGABARU[34], 0);
    TextDrawSetOutline(WARGABARU[34], 0);
    TextDrawBackgroundColor(WARGABARU[34], 255);
    TextDrawFont(WARGABARU[34], 4);
    TextDrawSetProportional(WARGABARU[34], 1);

    WARGABARU[35] = TextDrawCreate(427.331, 392.569, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[35], 1.016, 1.264);
    TextDrawAlignment(WARGABARU[35], 1);
    TextDrawColor(WARGABARU[35], 768917503);
    TextDrawSetShadow(WARGABARU[35], 0);
    TextDrawSetOutline(WARGABARU[35], 0);
    TextDrawBackgroundColor(WARGABARU[35], 255);
    TextDrawFont(WARGABARU[35], 4);
    TextDrawSetProportional(WARGABARU[35], 1);

    WARGABARU[36] = TextDrawCreate(431.172, 389.468, "WARGA BARU AKTIF");
    TextDrawLetterSize(WARGABARU[36], 0.1193, 0.5630);
    TextDrawTextSize(WARGABARU[36], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[36], 1);
    TextDrawColor(WARGABARU[36], 768917503);
    TextDrawSetShadow(WARGABARU[36], 0);
    TextDrawSetOutline(WARGABARU[36], 0);
    TextDrawBackgroundColor(WARGABARU[36], 255);
    TextDrawFont(WARGABARU[36], 1);
    TextDrawSetProportional(WARGABARU[36], 1);

    WARGABARU[37] = TextDrawCreate(475.140, 389.014, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[37], 4.063, 5.057);
    TextDrawAlignment(WARGABARU[37], 1);
    TextDrawColor(WARGABARU[37], 347645695);
    TextDrawSetShadow(WARGABARU[37], 0);
    TextDrawSetOutline(WARGABARU[37], 0);
    TextDrawBackgroundColor(WARGABARU[37], 255);
    TextDrawFont(WARGABARU[37], 4);
    TextDrawSetProportional(WARGABARU[37], 1);

    WARGABARU[38] = TextDrawCreate(519.839, 389.468, "HOPEPRIDE ROLEPLAY");
    TextDrawLetterSize(WARGABARU[38], 0.1193, 0.5630);
    TextDrawTextSize(WARGABARU[38], 1280.000, 1280.000);
    TextDrawAlignment(WARGABARU[38], 3);
    TextDrawColor(WARGABARU[38], -875175425);
    TextDrawSetShadow(WARGABARU[38], 0);
    TextDrawSetOutline(WARGABARU[38], 0);
    TextDrawBackgroundColor(WARGABARU[38], 255);
    TextDrawFont(WARGABARU[38], 1);
    TextDrawSetProportional(WARGABARU[38], 1);

    WARGABARU[39] = TextDrawCreate(355.839, 401.912, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[39], 164.000, 0.415);
    TextDrawAlignment(WARGABARU[39], 1);
    TextDrawColor(WARGABARU[39], 488579071);
    TextDrawSetShadow(WARGABARU[39], 0);
    TextDrawSetOutline(WARGABARU[39], 0);
    TextDrawBackgroundColor(WARGABARU[39], 255);
    TextDrawFont(WARGABARU[39], 4);
    TextDrawSetProportional(WARGABARU[39], 1);

    WARGABARU[40] = TextDrawCreate(355.839, 408.964, "Perlindungan warga baru aktif. Serangan");
    TextDrawLetterSize(WARGABARU[40], 0.1364, 0.6435);
    TextDrawTextSize(WARGABARU[40], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[40], 1);
    TextDrawColor(WARGABARU[40], -875175425);
    TextDrawSetShadow(WARGABARU[40], 0);
    TextDrawSetOutline(WARGABARU[40], 0);
    TextDrawBackgroundColor(WARGABARU[40], 255);
    TextDrawFont(WARGABARU[40], 1);
    TextDrawSetProportional(WARGABARU[40], 1);

    WARGABARU[41] = TextDrawCreate(355.839, 416.431, "tidak dapat menyakiti anda selama status");
    TextDrawLetterSize(WARGABARU[41], 0.1364, 0.6435);
    TextDrawTextSize(WARGABARU[41], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[41], 1);
    TextDrawColor(WARGABARU[41], -875175425);
    TextDrawSetShadow(WARGABARU[41], 0);
    TextDrawSetOutline(WARGABARU[41], 0);
    TextDrawBackgroundColor(WARGABARU[41], 255);
    TextDrawFont(WARGABARU[41], 1);
    TextDrawSetProportional(WARGABARU[41], 1);

    WARGABARU[42] = TextDrawCreate(355.839, 423.898, "warga baru masih aktif.");
    TextDrawLetterSize(WARGABARU[42], 0.1364, 0.6435);
    TextDrawTextSize(WARGABARU[42], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[42], 1);
    TextDrawColor(WARGABARU[42], -875175425);
    TextDrawSetShadow(WARGABARU[42], 0);
    TextDrawSetOutline(WARGABARU[42], 0);
    TextDrawBackgroundColor(WARGABARU[42], 255);
    TextDrawFont(WARGABARU[42], 1);
    TextDrawSetProportional(WARGABARU[42], 1);

    WARGABARU[43] = TextDrawCreate(454.839, 407.305, "WAKTU TERSISA");
    TextDrawLetterSize(WARGABARU[43], 0.1080, 0.5094);
    TextDrawTextSize(WARGABARU[43], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[43], 1);
    TextDrawColor(WARGABARU[43], -1801209601);
    TextDrawSetShadow(WARGABARU[43], 0);
    TextDrawSetOutline(WARGABARU[43], 0);
    TextDrawBackgroundColor(WARGABARU[43], 255);
    TextDrawFont(WARGABARU[43], 1);
    TextDrawSetProportional(WARGABARU[43], 1);

    WARGABARU[44] = TextDrawCreate(519.839, 407.305, "PERLINDUNGAN AKTIF");
    TextDrawLetterSize(WARGABARU[44], 0.1080, 0.5094);
    TextDrawTextSize(WARGABARU[44], 1280.000, 1280.000);
    TextDrawAlignment(WARGABARU[44], 3);
    TextDrawColor(WARGABARU[44], 768917503);
    TextDrawSetShadow(WARGABARU[44], 0);
    TextDrawSetOutline(WARGABARU[44], 0);
    TextDrawBackgroundColor(WARGABARU[44], 255);
    TextDrawFont(WARGABARU[44], 1);
    TextDrawSetProportional(WARGABARU[44], 1);

    WARGABARU[45] = TextDrawCreate(454.839, 417.261, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[45], 65.000, 9.956);
    TextDrawAlignment(WARGABARU[45], 1);
    TextDrawColor(WARGABARU[45], 101189887);
    TextDrawSetShadow(WARGABARU[45], 0);
    TextDrawSetOutline(WARGABARU[45], 0);
    TextDrawBackgroundColor(WARGABARU[45], 255);
    TextDrawFont(WARGABARU[45], 4);
    TextDrawSetProportional(WARGABARU[45], 1);

    WARGABARU[46] = TextDrawCreate(456.839, 414.772, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[46], 61.000, 14.933);
    TextDrawAlignment(WARGABARU[46], 1);
    TextDrawColor(WARGABARU[46], 101189887);
    TextDrawSetShadow(WARGABARU[46], 0);
    TextDrawSetOutline(WARGABARU[46], 0);
    TextDrawBackgroundColor(WARGABARU[46], 255);
    TextDrawFont(WARGABARU[46], 4);
    TextDrawSetProportional(WARGABARU[46], 1);

    WARGABARU[47] = TextDrawCreate(453.791, 413.468, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[47], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[47], 1);
    TextDrawColor(WARGABARU[47], 101189887);
    TextDrawSetShadow(WARGABARU[47], 0);
    TextDrawSetOutline(WARGABARU[47], 0);
    TextDrawBackgroundColor(WARGABARU[47], 255);
    TextDrawFont(WARGABARU[47], 4);
    TextDrawSetProportional(WARGABARU[47], 1);

    WARGABARU[48] = TextDrawCreate(514.791, 413.468, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[48], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[48], 1);
    TextDrawColor(WARGABARU[48], 101189887);
    TextDrawSetShadow(WARGABARU[48], 0);
    TextDrawSetOutline(WARGABARU[48], 0);
    TextDrawBackgroundColor(WARGABARU[48], 255);
    TextDrawFont(WARGABARU[48], 4);
    TextDrawSetProportional(WARGABARU[48], 1);

    WARGABARU[49] = TextDrawCreate(453.791, 423.424, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[49], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[49], 1);
    TextDrawColor(WARGABARU[49], 101189887);
    TextDrawSetShadow(WARGABARU[49], 0);
    TextDrawSetOutline(WARGABARU[49], 0);
    TextDrawBackgroundColor(WARGABARU[49], 255);
    TextDrawFont(WARGABARU[49], 4);
    TextDrawSetProportional(WARGABARU[49], 1);

    WARGABARU[50] = TextDrawCreate(514.791, 423.424, "LD_BEAT:chit");
    TextDrawTextSize(WARGABARU[50], 6.095, 7.585);
    TextDrawAlignment(WARGABARU[50], 1);
    TextDrawColor(WARGABARU[50], 101189887);
    TextDrawSetShadow(WARGABARU[50], 0);
    TextDrawSetOutline(WARGABARU[50], 0);
    TextDrawBackgroundColor(WARGABARU[50], 255);
    TextDrawFont(WARGABARU[50], 4);
    TextDrawSetProportional(WARGABARU[50], 1);

    WARGABARU[52] = TextDrawCreate(454.839, 432.609, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[52], 65.000, 1.037);
    TextDrawAlignment(WARGABARU[52], 1);
    TextDrawColor(WARGABARU[52], 589637119);
    TextDrawSetShadow(WARGABARU[52], 0);
    TextDrawSetOutline(WARGABARU[52], 0);
    TextDrawBackgroundColor(WARGABARU[52], 255);
    TextDrawFont(WARGABARU[52], 4);
    TextDrawSetProportional(WARGABARU[52], 1);

    WARGABARU[53] = TextDrawCreate(454.839, 432.609, "LD_BUM:blkdot");
    TextDrawTextSize(WARGABARU[53], 0.010, 1.037);
    TextDrawAlignment(WARGABARU[53], 1);
    TextDrawColor(WARGABARU[53], 768917503);
    TextDrawSetShadow(WARGABARU[53], 0);
    TextDrawSetOutline(WARGABARU[53], 0);
    TextDrawBackgroundColor(WARGABARU[53], 255);
    TextDrawFont(WARGABARU[53], 4);
    TextDrawSetProportional(WARGABARU[53], 1);

    WARGABARU[54] = TextDrawCreate(359.000, 390.431, "\\");
    TextDrawLetterSize(WARGABARU[54], 0.0769, 0.1939);
    TextDrawTextSize(WARGABARU[54], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[54], 1);
    TextDrawColor(WARGABARU[54], 255);
    TextDrawSetShadow(WARGABARU[54], 0);
    TextDrawSetOutline(WARGABARU[54], 0);
    TextDrawBackgroundColor(WARGABARU[54], 255);
    TextDrawFont(WARGABARU[54], 1);
    TextDrawSetProportional(WARGABARU[54], 1);

    WARGABARU[55] = TextDrawCreate(361.000, 388.431, "\\");
    TextDrawLetterSize(WARGABARU[55], -0.0769, 0.4013);
    TextDrawTextSize(WARGABARU[55], 1174.172, 1280.000);
    TextDrawAlignment(WARGABARU[55], 1);
    TextDrawColor(WARGABARU[55], 255);
    TextDrawSetShadow(WARGABARU[55], 0);
    TextDrawSetOutline(WARGABARU[55], 0);
    TextDrawBackgroundColor(WARGABARU[55], 255);
    TextDrawFont(WARGABARU[55], 1);
    TextDrawSetProportional(WARGABARU[55], 1);
}

CreatePWargaBaruTD(playerid)
{
    PWARGABARU[playerid] = CreatePlayerTextDraw(playerid, 487.339, 417.995, "[06:00:00:00]");
    PlayerTextDrawLetterSize(playerid, PWARGABARU[playerid], 0.1705, 0.8044);
    PlayerTextDrawTextSize(playerid, PWARGABARU[playerid], 1280.000, 1280.000);
    PlayerTextDrawAlignment(playerid, PWARGABARU[playerid], 2);
    PlayerTextDrawColor(playerid, PWARGABARU[playerid], -1);
    PlayerTextDrawSetShadow(playerid, PWARGABARU[playerid], 0);
    PlayerTextDrawSetOutline(playerid, PWARGABARU[playerid], 0);
    PlayerTextDrawBackgroundColor(playerid, PWARGABARU[playerid], 255);
    PlayerTextDrawFont(playerid, PWARGABARU[playerid], 1);
    PlayerTextDrawSetProportional(playerid, PWARGABARU[playerid], 1);
}

UpdateWargaBaruTD(playerid)
{
    new seconds = AccountData[playerid][pWBTime];
    if(seconds < 0) seconds = 0;

    PlayerTextDrawSetString(playerid, PWARGABARU[playerid],
        sprintf("[%02d:%02d:%02d:00]", seconds / 3600, seconds / 60 % 60, seconds % 60));
    return 1;
}

ShowWargaBaruTD(playerid)
{
    for(new x; x < 56; x++)
    {
        if(x != 51) TextDrawShowForPlayer(playerid, WARGABARU[x]);
    }
    UpdateWargaBaruTD(playerid);
    PlayerTextDrawShow(playerid, PWARGABARU[playerid]);
}

HideWargaBaruTD(playerid)
{
    for(new x; x < 56; x++)
    {
        if(x != 51) TextDrawHideForPlayer(playerid, WARGABARU[x]);
    }
    PlayerTextDrawHide(playerid, PWARGABARU[playerid]);
}
