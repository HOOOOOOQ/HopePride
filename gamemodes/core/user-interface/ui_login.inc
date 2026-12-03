// UI Auth HopePride Roleplay: Verify PIN -> Create Password -> Sign In

#define MAX_AUTH_TD           (64)
#define AUTHTD_TITLE         (18)
#define AUTHTD_SUBTITLE      (19)
#define AUTHTD_NAME          (24)
#define AUTHTD_INPUT         (40)
#define AUTHTD_BUTTON        (53)
#define AUTHTD_PLAYERS       (12)
#define AUTHTD_CLICK_INPUT   (61)
#define AUTHTD_CLICK_EYE     (62)
#define AUTHTD_CLICK_SUBMIT  (63)

#define AUTH_NONE             (0)
#define AUTH_PIN              (1) // UCP belum verifikasi
#define AUTH_CREATE           (2) // belum punya password
#define AUTH_SIGNIN           (3) // sudah punya password

new PlayerText:AuthTD[MAX_PLAYERS][MAX_AUTH_TD];
new bool:gAuthCreated[MAX_PLAYERS];
new gAuthMode[MAX_PLAYERS];
new bool:gAuthHasPassword[MAX_PLAYERS];
new bool:gAuthBusy[MAX_PLAYERS];   // mencegah submit ganda saat bcrypt/mysql berjalan
new bool:gAuthReveal[MAX_PLAYERS]; // tombol mata

static CreateAuthTD(playerid)
{
    // logo: kotak
    AuthTD[playerid][0] = CreatePlayerTextDraw(playerid, 88.02, 154.31, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][0], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][0], 13.30, 1.68);
    PlayerTextDrawColor(playerid, AuthTD[playerid][0], 0x2F8F90C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][0], 0);

    AuthTD[playerid][1] = CreatePlayerTextDraw(playerid, 86.67, 155.99, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][1], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][1], 16.00, 16.55);
    PlayerTextDrawColor(playerid, AuthTD[playerid][1], 0x2F8F90C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][1], 0);

    AuthTD[playerid][2] = CreatePlayerTextDraw(playerid, 88.02, 172.54, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][2], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][2], 13.30, 1.68);
    PlayerTextDrawColor(playerid, AuthTD[playerid][2], 0x2F8F90C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][2], 0);

    // logo: huruf
    AuthTD[playerid][3] = CreatePlayerTextDraw(playerid, 94.67, 160.12, "A");
    PlayerTextDrawFont(playerid, AuthTD[playerid][3], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][3], 0.25, 1.15);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][3], 2);
    PlayerTextDrawColor(playerid, AuthTD[playerid][3], 0x4FF0DCFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][3], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][3], 0x000000FF);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][3], 10.0, 120.0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][3], 0);

    // nama server
    AuthTD[playerid][4] = CreatePlayerTextDraw(playerid, 108.00, 157.63, "HopePride Roleplay");
    PlayerTextDrawFont(playerid, AuthTD[playerid][4], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][4], 0.37, 1.75);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][4], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][4], 0xFFFFFFFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][4], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][4], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][4], 0);

    // judul sambutan
    AuthTD[playerid][5] = CreatePlayerTextDraw(playerid, 86.67, 196.21, "Welcome back to the city.");
    PlayerTextDrawFont(playerid, AuthTD[playerid][5], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][5], 0.23, 1.15);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][5], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][5], 0xE4EEEEFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][5], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][5], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][5], 0);

    // deskripsi baris 1
    AuthTD[playerid][6] = CreatePlayerTextDraw(playerid, 86.67, 214.04, "Please enter your credentials to access your characters. Do not share");
    PlayerTextDrawFont(playerid, AuthTD[playerid][6], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][6], 0.135, 0.7);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][6], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][6], 0xB4C4C4C8);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][6], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][6], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][6], 0);

    // deskripsi baris 2
    AuthTD[playerid][7] = CreatePlayerTextDraw(playerid, 86.67, 224.41, "your password or PIN with anyone, including the server staff.");
    PlayerTextDrawFont(playerid, AuthTD[playerid][7], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][7], 0.135, 0.7);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][7], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][7], 0xB4C4C4C8);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][7], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][7], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][7], 0);

    // garis pemisah
    AuthTD[playerid][8] = CreatePlayerTextDraw(playerid, 86.67, 262.58, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][8], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][8], 166.67, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][8], 0xFFFFFF28);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][8], 0);

    // label build
    AuthTD[playerid][9] = CreatePlayerTextDraw(playerid, 86.67, 277.10, "CURRENT BUILD");
    PlayerTextDrawFont(playerid, AuthTD[playerid][9], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][9], 0.13, 0.65);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][9], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][9], 0x1FD6C4FF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][9], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][9], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][9], 0);

    // isi build
    AuthTD[playerid][10] = CreatePlayerTextDraw(playerid, 86.67, 286.22, "3269 - Stable");
    PlayerTextDrawFont(playerid, AuthTD[playerid][10], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][10], 0.155, 0.8);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][10], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][10], 0xD5DEDEFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][10], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][10], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][10], 0);

    // label jumlah pemain
    AuthTD[playerid][11] = CreatePlayerTextDraw(playerid, 137.33, 277.10, "ACTIVE PLAYERS");
    PlayerTextDrawFont(playerid, AuthTD[playerid][11], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][11], 0.13, 0.65);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][11], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][11], 0x1FD6C4FF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][11], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][11], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][11], 0);

    // isi jumlah pemain
    AuthTD[playerid][12] = CreatePlayerTextDraw(playerid, 137.33, 286.22, "142 online");
    PlayerTextDrawFont(playerid, AuthTD[playerid][12], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][12], 0.155, 0.8);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][12], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][12], 0xD5DEDEFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][12], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][12], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][12], 0);

    // label jadwal restart
    AuthTD[playerid][13] = CreatePlayerTextDraw(playerid, 190.33, 277.10, "NEXT RESTART");
    PlayerTextDrawFont(playerid, AuthTD[playerid][13], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][13], 0.13, 0.65);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][13], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][13], 0x1FD6C4FF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][13], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][13], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][13], 0);

    // isi jadwal restart
    AuthTD[playerid][14] = CreatePlayerTextDraw(playerid, 190.33, 286.22, "04:00 AM");
    PlayerTextDrawFont(playerid, AuthTD[playerid][14], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][14], 0.155, 0.8);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][14], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][14], 0xD5DEDEFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][14], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][14], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][14], 0);

    // panel Sign In
    AuthTD[playerid][15] = CreatePlayerTextDraw(playerid, 416.37, 143.53, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][15], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][15], 133.93, 3.36);
    PlayerTextDrawColor(playerid, AuthTD[playerid][15], 0x10202096);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][15], 0);

    AuthTD[playerid][16] = CreatePlayerTextDraw(playerid, 413.67, 146.89, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][16], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][16], 139.33, 153.40);
    PlayerTextDrawColor(playerid, AuthTD[playerid][16], 0x10202096);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][16], 0);

    AuthTD[playerid][17] = CreatePlayerTextDraw(playerid, 416.37, 300.28, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][17], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][17], 133.93, 3.36);
    PlayerTextDrawColor(playerid, AuthTD[playerid][17], 0x10202096);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][17], 0);

    AuthTD[playerid][18] = CreatePlayerTextDraw(playerid, 424.33, 158.46, "Sign In");
    PlayerTextDrawFont(playerid, AuthTD[playerid][18], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][18], 0.36, 1.7);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][18], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][18], 0xFFFFFFFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][18], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][18], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][18], 0);

    AuthTD[playerid][19] = CreatePlayerTextDraw(playerid, 424.33, 176.71, "Enter your account password to continue.");
    PlayerTextDrawFont(playerid, AuthTD[playerid][19], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][19], 0.14, 0.72);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][19], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][19], 0x9DB0B0FF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][19], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][19], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][19], 0);

    // kotak identitas
    AuthTD[playerid][20] = CreatePlayerTextDraw(playerid, 426.13, 194.96, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][20], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][20], 114.40, 2.24);
    PlayerTextDrawColor(playerid, AuthTD[playerid][20], 0x0A1A1A5A);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][20], 0);

    AuthTD[playerid][21] = CreatePlayerTextDraw(playerid, 424.33, 197.20, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][21], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][21], 118.00, 24.56);
    PlayerTextDrawColor(playerid, AuthTD[playerid][21], 0x0A1A1A5A);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][21], 0);

    AuthTD[playerid][22] = CreatePlayerTextDraw(playerid, 426.13, 221.76, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][22], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][22], 114.40, 2.24);
    PlayerTextDrawColor(playerid, AuthTD[playerid][22], 0x0A1A1A5A);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][22], 0);

    AuthTD[playerid][23] = CreatePlayerTextDraw(playerid, 483.33, 201.19, "PLAYER IDENTITY");
    PlayerTextDrawFont(playerid, AuthTD[playerid][23], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][23], 0.12, 0.6);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][23], 2);
    PlayerTextDrawColor(playerid, AuthTD[playerid][23], 0x14B8A8FF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][23], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][23], 0x000000FF);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][23], 10.0, 120.0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][23], 0);

    // nama pemain
    AuthTD[playerid][24] = CreatePlayerTextDraw(playerid, 483.33, 209.48, "GOPISKIE");
    PlayerTextDrawFont(playerid, AuthTD[playerid][24], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][24], 0.2, 1.0);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][24], 2);
    PlayerTextDrawColor(playerid, AuthTD[playerid][24], 0xFFFFFFFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][24], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][24], 0x000000FF);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][24], 10.0, 120.0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][24], 0);

    // input password: latar (klik)
    AuthTD[playerid][25] = CreatePlayerTextDraw(playerid, 426.50, 235.61, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][25], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][25], 113.67, 1.87);
    PlayerTextDrawColor(playerid, AuthTD[playerid][25], 0x0A1A1A46);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][25], 0);

    AuthTD[playerid][26] = CreatePlayerTextDraw(playerid, 425.00, 237.48, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][26], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][26], 116.67, 18.25);
    PlayerTextDrawColor(playerid, AuthTD[playerid][26], 0x0A1A1A46);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][26], 0);

    AuthTD[playerid][27] = CreatePlayerTextDraw(playerid, 426.50, 255.73, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][27], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][27], 113.67, 1.87);
    PlayerTextDrawColor(playerid, AuthTD[playerid][27], 0x0A1A1A46);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][27], 0);

    // input password: bingkai
    AuthTD[playerid][28] = CreatePlayerTextDraw(playerid, 426.33, 234.79, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][28], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][28], 114.00, 1.04);
    PlayerTextDrawColor(playerid, AuthTD[playerid][28], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][28], 0);

    AuthTD[playerid][29] = CreatePlayerTextDraw(playerid, 426.33, 257.39, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][29], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][29], 114.00, 1.04);
    PlayerTextDrawColor(playerid, AuthTD[playerid][29], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][29], 0);

    AuthTD[playerid][30] = CreatePlayerTextDraw(playerid, 424.33, 237.27, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][30], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][30], 1.00, 18.67);
    PlayerTextDrawColor(playerid, AuthTD[playerid][30], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][30], 0);

    AuthTD[playerid][31] = CreatePlayerTextDraw(playerid, 541.33, 237.27, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][31], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][31], 1.00, 18.67);
    PlayerTextDrawColor(playerid, AuthTD[playerid][31], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][31], 0);

    AuthTD[playerid][32] = CreatePlayerTextDraw(playerid, 425.00, 235.61, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][32], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][32], 1.33, 1.66);
    PlayerTextDrawColor(playerid, AuthTD[playerid][32], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][32], 0);

    AuthTD[playerid][33] = CreatePlayerTextDraw(playerid, 540.33, 235.61, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][33], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][33], 1.33, 1.66);
    PlayerTextDrawColor(playerid, AuthTD[playerid][33], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][33], 0);

    AuthTD[playerid][34] = CreatePlayerTextDraw(playerid, 425.00, 255.94, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][34], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][34], 1.33, 1.66);
    PlayerTextDrawColor(playerid, AuthTD[playerid][34], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][34], 0);

    AuthTD[playerid][35] = CreatePlayerTextDraw(playerid, 540.33, 255.94, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][35], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][35], 1.33, 1.66);
    PlayerTextDrawColor(playerid, AuthTD[playerid][35], 0x1C8C82C8);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][35], 0);

    // ikon gembok
    AuthTD[playerid][36] = CreatePlayerTextDraw(playerid, 431.33, 243.08, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][36], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][36], 2.67, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][36], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][36], 0);

    AuthTD[playerid][37] = CreatePlayerTextDraw(playerid, 431.33, 243.91, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][37], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][37], 0.67, 2.07);
    PlayerTextDrawColor(playerid, AuthTD[playerid][37], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][37], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][37], 0);

    AuthTD[playerid][38] = CreatePlayerTextDraw(playerid, 433.33, 243.91, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][38], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][38], 0.67, 2.07);
    PlayerTextDrawColor(playerid, AuthTD[playerid][38], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][38], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][38], 0);

    AuthTD[playerid][39] = CreatePlayerTextDraw(playerid, 430.33, 245.99, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][39], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][39], 4.67, 4.15);
    PlayerTextDrawColor(playerid, AuthTD[playerid][39], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][39], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][39], 0);

    // teks password
    AuthTD[playerid][40] = CreatePlayerTextDraw(playerid, 440.67, 243.08, "Password");
    PlayerTextDrawFont(playerid, AuthTD[playerid][40], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][40], 0.17, 0.85);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][40], 1);
    PlayerTextDrawColor(playerid, AuthTD[playerid][40], 0x8AA0A0FF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][40], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][40], 0x000000FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][40], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][40], 0);

    // ikon mata
    AuthTD[playerid][41] = CreatePlayerTextDraw(playerid, 532.33, 243.91, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][41], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][41], 3.33, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][41], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][41], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][41], 0);

    AuthTD[playerid][42] = CreatePlayerTextDraw(playerid, 532.33, 248.06, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][42], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][42], 3.33, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][42], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][42], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][42], 0);

    AuthTD[playerid][43] = CreatePlayerTextDraw(playerid, 531.33, 244.74, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][43], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][43], 1.00, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][43], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][43], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][43], 0);

    AuthTD[playerid][44] = CreatePlayerTextDraw(playerid, 535.67, 244.74, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][44], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][44], 1.00, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][44], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][44], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][44], 0);

    AuthTD[playerid][45] = CreatePlayerTextDraw(playerid, 531.33, 247.23, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][45], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][45], 1.00, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][45], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][45], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][45], 0);

    AuthTD[playerid][46] = CreatePlayerTextDraw(playerid, 535.67, 247.23, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][46], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][46], 1.00, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][46], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][46], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][46], 0);

    AuthTD[playerid][47] = CreatePlayerTextDraw(playerid, 531.00, 245.57, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][47], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][47], 0.67, 1.66);
    PlayerTextDrawColor(playerid, AuthTD[playerid][47], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][47], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][47], 0);

    AuthTD[playerid][48] = CreatePlayerTextDraw(playerid, 536.33, 245.57, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][48], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][48], 0.67, 1.66);
    PlayerTextDrawColor(playerid, AuthTD[playerid][48], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][48], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][48], 0);

    AuthTD[playerid][49] = CreatePlayerTextDraw(playerid, 533.00, 245.57, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][49], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][49], 2.00, 1.66);
    PlayerTextDrawColor(playerid, AuthTD[playerid][49], 0x8AA0A0FF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][49], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][49], 0);

    // tombol Continue
    AuthTD[playerid][50] = CreatePlayerTextDraw(playerid, 425.83, 268.39, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][50], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][50], 115.00, 1.87);
    PlayerTextDrawColor(playerid, AuthTD[playerid][50], 0x0F766EF0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][50], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][50], 0);

    AuthTD[playerid][51] = CreatePlayerTextDraw(playerid, 424.33, 270.25, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][51], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][51], 118.00, 18.67);
    PlayerTextDrawColor(playerid, AuthTD[playerid][51], 0x0F766EF0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][51], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][51], 0);

    AuthTD[playerid][52] = CreatePlayerTextDraw(playerid, 425.83, 288.92, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][52], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][52], 115.00, 1.87);
    PlayerTextDrawColor(playerid, AuthTD[playerid][52], 0x0F766EF0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][52], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][52], 0);

    // teks Continue
    AuthTD[playerid][53] = CreatePlayerTextDraw(playerid, 476.00, 275.85, "Continue");
    PlayerTextDrawFont(playerid, AuthTD[playerid][53], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][53], 0.18, 0.9);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][53], 2);
    PlayerTextDrawColor(playerid, AuthTD[playerid][53], 0x06201EFF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][53], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][53], 0x000000FF);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][53], 10.0, 120.0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][53], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][53], 0);

    // ikon panah
    AuthTD[playerid][54] = CreatePlayerTextDraw(playerid, 497.00, 279.17, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][54], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][54], 4.00, 0.83);
    PlayerTextDrawColor(playerid, AuthTD[playerid][54], 0x06201EFF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][54], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][54], 0);

    AuthTD[playerid][55] = CreatePlayerTextDraw(playerid, 498.67, 276.89, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][55], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][55], 1.00, 1.04);
    PlayerTextDrawColor(playerid, AuthTD[playerid][55], 0x06201EFF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][55], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][55], 0);

    AuthTD[playerid][56] = CreatePlayerTextDraw(playerid, 499.33, 277.72, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][56], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][56], 1.00, 1.04);
    PlayerTextDrawColor(playerid, AuthTD[playerid][56], 0x06201EFF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][56], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][56], 0);

    AuthTD[playerid][57] = CreatePlayerTextDraw(playerid, 500.00, 278.55, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][57], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][57], 1.00, 1.04);
    PlayerTextDrawColor(playerid, AuthTD[playerid][57], 0x06201EFF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][57], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][57], 0);

    AuthTD[playerid][58] = CreatePlayerTextDraw(playerid, 499.33, 280.21, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][58], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][58], 1.00, 1.04);
    PlayerTextDrawColor(playerid, AuthTD[playerid][58], 0x06201EFF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][58], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][58], 0);

    AuthTD[playerid][59] = CreatePlayerTextDraw(playerid, 498.67, 281.04, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][59], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][59], 1.00, 1.04);
    PlayerTextDrawColor(playerid, AuthTD[playerid][59], 0x06201EFF);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][59], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][59], 0);

    // teks bantuan
    AuthTD[playerid][60] = CreatePlayerTextDraw(playerid, 483.33, 293.69, "Lupa Password? Hubungi admin server");
    PlayerTextDrawFont(playerid, AuthTD[playerid][60], 1);
    PlayerTextDrawLetterSize(playerid, AuthTD[playerid][60], 0.12, 0.6);
    PlayerTextDrawAlignment(playerid, AuthTD[playerid][60], 2);
    PlayerTextDrawColor(playerid, AuthTD[playerid][60], 0x9DB0B0FF);
    PlayerTextDrawSetProportional(playerid, AuthTD[playerid][60], 1);
    PlayerTextDrawBackgroundColor(playerid, AuthTD[playerid][60], 0x000000FF);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][60], 10.0, 120.0);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][60], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][60], 0);

    // AREA KLIK password
    AuthTD[playerid][61] = CreatePlayerTextDraw(playerid, 424.33, 234.79, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][61], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][61], 100.00, 23.64);
    PlayerTextDrawColor(playerid, AuthTD[playerid][61], 0xFFFFFF00);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][61], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][61], 0);
    PlayerTextDrawSetSelectable(playerid, AuthTD[playerid][61], 1);

    // AREA KLIK mata
    AuthTD[playerid][62] = CreatePlayerTextDraw(playerid, 527.33, 238.10, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][62], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][62], 13.33, 16.59);
    PlayerTextDrawColor(playerid, AuthTD[playerid][62], 0xFFFFFF00);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][62], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][62], 0);
    PlayerTextDrawSetSelectable(playerid, AuthTD[playerid][62], 1);

    // AREA KLIK Continue
    AuthTD[playerid][63] = CreatePlayerTextDraw(playerid, 424.33, 268.39, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, AuthTD[playerid][63], 4);
    PlayerTextDrawTextSize(playerid, AuthTD[playerid][63], 118.00, 22.40);
    PlayerTextDrawColor(playerid, AuthTD[playerid][63], 0xFFFFFF00);
    PlayerTextDrawSetShadow(playerid, AuthTD[playerid][63], 0);
    PlayerTextDrawSetOutline(playerid, AuthTD[playerid][63], 0);
    PlayerTextDrawSetSelectable(playerid, AuthTD[playerid][63], 1);

    gAuthCreated[playerid] = true;
    return 1;
}

// Dipanggil dari ResetVariables (slot pemain baru)
AuthReset(playerid)
{
    gAuthCreated[playerid] = false;
    gAuthMode[playerid] = AUTH_NONE;
    gAuthHasPassword[playerid] = false;
    gAuthBusy[playerid] = false;
    gAuthReveal[playerid] = false;
    return 1;
}

HideAuthUI(playerid)
{
    // Mode harus AUTH_NONE sebelum CancelSelectTextDraw supaya kursor tidak dibuka lagi
    gAuthMode[playerid] = AUTH_NONE;
    gAuthBusy[playerid] = false;
    TempPasswordLogin[playerid][0] = EOS;

    if(!gAuthCreated[playerid]) return 0;
    for(new i; i < MAX_AUTH_TD; i++)
    {
        PlayerTextDrawDestroy(playerid, AuthTD[playerid][i]);
        AuthTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    }
    gAuthCreated[playerid] = false;
    CancelSelectTextDraw(playerid);
    return 1;
}

static GetAuthPlaceholder(mode, dest[], size)
{
    switch(mode)
    {
        case AUTH_PIN: strcopy(dest, "Masukkan PIN", size);
        case AUTH_CREATE: strcopy(dest, "Password Baru", size);
        default: strcopy(dest, "Password", size);
    }
}

UpdateAuthInput(playerid)
{
    new text[40], len = strlen(TempPasswordLogin[playerid]);
    if(!len) GetAuthPlaceholder(gAuthMode[playerid], text, sizeof(text));
    else if(gAuthReveal[playerid]) format(text, sizeof(text), "%.28s", TempPasswordLogin[playerid]);
    else
    {
        for(new i; i < len && i < 20; i++) strcat(text, "x");
    }
    PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_INPUT], text);
}

ShowAuthUI(playerid, mode)
{
    HideAuthUI(playerid);
    CreateAuthTD(playerid);
    gAuthMode[playerid] = mode;
    gAuthReveal[playerid] = false;

    switch(mode)
    {
        case AUTH_PIN:
        {
            PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_TITLE], "Verify PIN");
            PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_SUBTITLE], "Masukkan PIN verifikasi dari Discord.");
            PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_BUTTON], "Verify");
        }
        case AUTH_CREATE:
        {
            PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_TITLE], "Create Password");
            PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_SUBTITLE], "Buat password akun, 7 - 32 karakter.");
            PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_BUTTON], "Create");
        }
        // AUTH_SIGNIN memakai teks bawaan: "Sign In" dan "Continue"
    }
    PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_NAME], AccountData[playerid][pUCP]);

    new online, str[24];
    for(new i, j = GetPlayerPoolSize(); i <= j; i++)
    {
        if(IsPlayerConnected(i) && !IsPlayerNPC(i)) online++;
    }
    format(str, sizeof(str), "%d online", online);
    PlayerTextDrawSetString(playerid, AuthTD[playerid][AUTHTD_PLAYERS], str);
    UpdateAuthInput(playerid);

    for(new i; i < MAX_AUTH_TD; i++) PlayerTextDrawShow(playerid, AuthTD[playerid][i]);
    SelectTextDraw(playerid, 0x4FF0DC50);
    return 1;
}

static ShowAuthInputDialog(playerid)
{
    switch(gAuthMode[playerid])
    {
        case AUTH_PIN: Dialog_Show(playerid, "AuthInput", DIALOG_STYLE_PASSWORD, "HopePride Roleplay - Verify PIN", "Masukkan PIN (kode verifikasi) yang dikirim bot Discord:", "OK", "Batal");
        case AUTH_CREATE: Dialog_Show(playerid, "AuthInput", DIALOG_STYLE_PASSWORD, "HopePride Roleplay - Create Password", "Buat password baru (7 - 32 karakter):", "OK", "Batal");
        case AUTH_SIGNIN: Dialog_Show(playerid, "AuthInput", DIALOG_STYLE_PASSWORD, "HopePride Roleplay - Sign In", "Masukkan password akun kamu:", "OK", "Batal");
    }
    return 1;
}

Dialog:AuthInput(playerid, response, listitem, inputtext[])
{
    if(!response || gAuthMode[playerid] == AUTH_NONE || gAuthBusy[playerid]) return 1;

    new len = strlen(inputtext);
    TempPasswordLogin[playerid][0] = EOS;

    if(!len) ShowTDN(playerid, NOTIFICATION_ERROR, "Input tidak boleh kosong!");
    else if(gAuthMode[playerid] == AUTH_PIN && (len > 9 || !IsNumericEx(inputtext)))
        ShowTDN(playerid, NOTIFICATION_ERROR, "PIN hanya berupa angka (maks. 9 digit)!");
    else if(gAuthMode[playerid] == AUTH_CREATE && (len < 7 || len > 32))
        ShowTDN(playerid, NOTIFICATION_ERROR, "Panjang password harus 7 hingga 32 karakter!");
    else if(len > 64 || !IsValidPassword(inputtext)) // juga mencegah '~' masuk ke TextDraw
        ShowTDN(playerid, NOTIFICATION_ERROR, "Input mengandung karakter yang tidak diizinkan!");
    else strcopy(TempPasswordLogin[playerid], inputtext, sizeof(TempPasswordLogin[]));

    UpdateAuthInput(playerid);
    return 1;
}

static SubmitAuth(playerid)
{
    if(gAuthBusy[playerid]) return 1;
    if(!TempPasswordLogin[playerid][0]) return ShowAuthInputDialog(playerid);

    switch(gAuthMode[playerid])
    {
        case AUTH_PIN:
        {
            if(tempverify[playerid] == -1 || strval(TempPasswordLogin[playerid]) != tempverify[playerid])
            {
                HideAuthUI(playerid);
                PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
                ShowTDN(playerid, NOTIFICATION_ERROR, "PIN salah!");
                return KickEx(playerid);
            }
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "PIN benar!");

            if(gAuthHasPassword[playerid])
            {
                new query[128];
                mysql_format(g_SQL, query, sizeof(query), "UPDATE `whitelists` SET `verify`=-1 WHERE `ucp`='%e'", AccountData[playerid][pUCP]);
                mysql_pquery(g_SQL, query);
                ShowAuthUI(playerid, AUTH_SIGNIN);
            }
            // verify baru diubah ke -1 setelah password tersimpan (OnPasswordHashed),
            // jadi kalau pemain keluar sekarang, PIN masih diminta lagi
            else ShowAuthUI(playerid, AUTH_CREATE);
        }
        case AUTH_CREATE:
        {
            gAuthBusy[playerid] = true;
            bcrypt_hash(playerid, "OnPasswordHashed", TempPasswordLogin[playerid], BCRYPT_COST);
            TempPasswordLogin[playerid][0] = EOS;
        }
        case AUTH_SIGNIN:
        {
            gAuthBusy[playerid] = true;
            new query[192];
            mysql_format(g_SQL, query, sizeof(query), "SELECT `Password` FROM `player_ucp` WHERE `UCP` = '%e' LIMIT 1", AccountData[playerid][pUCP]);
            mysql_pquery(g_SQL, query, "OnLoginPassCheck", "is", playerid, TempPasswordLogin[playerid]);
        }
    }
    return 1;
}

OnAuthTextDrawClick(playerid, PlayerText:playertextid)
{
    if(gAuthMode[playerid] == AUTH_NONE) return 0;

    if(playertextid == AuthTD[playerid][AUTHTD_CLICK_INPUT])
    {
        if(!gAuthBusy[playerid]) ShowAuthInputDialog(playerid);
        return 1;
    }
    if(playertextid == AuthTD[playerid][AUTHTD_CLICK_EYE])
    {
        gAuthReveal[playerid] = !gAuthReveal[playerid];
        UpdateAuthInput(playerid);
        return 1;
    }
    if(playertextid == AuthTD[playerid][AUTHTD_CLICK_SUBMIT])
    {
        SubmitAuth(playerid);
        return 1;
    }
    return 0;
}
