/* Surat laporan pemeriksaan medis (Medical Examination Report) */

#define MEDRP_G_COUNT 65
#define MEDRP_P_COUNT 30

#define MEDRP_G_DIM         0
#define MEDRP_G_CARD_BORDER 1
#define MEDRP_G_CARD        2
#define MEDRP_G_ACCENT_TOP  3
#define MEDRP_G_ACCENT_BOT  4
#define MEDRP_G_HDR_DIV     5
#define MEDRP_G_LOGO_BG     6
#define MEDRP_G_LOGO        7
#define MEDRP_G_BRAND       8
#define MEDRP_G_BRAND_SUB   9
#define MEDRP_G_STATUS_DOT  10
#define MEDRP_G_STATUS_TXT  11
#define MEDRP_G_TITLE       12
#define MEDRP_G_SUBTITLE    13
#define MEDRP_G_SEC1        14
#define MEDRP_G_SEC1_TAG    15
#define MEDRP_G_LBL_NAME    16
#define MEDRP_G_LBL_PID     17
#define MEDRP_G_LBL_DOC     18
#define MEDRP_G_LBL_DATE    19
#define MEDRP_G_LBL_GENDER  20
#define MEDRP_G_LBL_AGE     21
#define MEDRP_G_DIV1        22
#define MEDRP_G_SEC2        23
#define MEDRP_G_SEC2_TAG    24
#define MEDRP_G_VBOX1       25
#define MEDRP_G_VBOX2       26
#define MEDRP_G_VBOX3       27
#define MEDRP_G_VBOX4       28
#define MEDRP_G_VLBL1       29
#define MEDRP_G_VLBL2       30
#define MEDRP_G_VLBL3       31
#define MEDRP_G_VLBL4       32
#define MEDRP_G_DIV2        33
#define MEDRP_G_SEC3        34
#define MEDRP_G_SEC3_TAG    35
#define MEDRP_G_BODY1       36
#define MEDRP_G_BODY2       37
#define MEDRP_G_BODY3       38
#define MEDRP_G_BODY4       39
#define MEDRP_G_BODY5       40
#define MEDRP_G_BODY6       41
#define MEDRP_G_BODY7       42
#define MEDRP_G_BODY8       43
#define MEDRP_G_DIV3        44
#define MEDRP_G_SEC4        45
#define MEDRP_G_SEC4_TAG    46
#define MEDRP_G_LBL_COND    47
#define MEDRP_G_LBL_MSTAT   48
#define MEDRP_G_LBL_DIAG    49
#define MEDRP_G_LBL_TREAT   50
#define MEDRP_G_RCARD_BORD  51
#define MEDRP_G_RCARD       52
#define MEDRP_G_AVATAR      53
#define MEDRP_G_AVATAR_PLUS 54
#define MEDRP_G_RCOND_BG    55
#define MEDRP_G_LBL_RCOND   56
#define MEDRP_G_RINFO_BG    57
#define MEDRP_G_RINFO_TITLE 58
#define MEDRP_G_LBL_DOCNO   59
#define MEDRP_G_LBL_EXAMINER 60
#define MEDRP_G_LBL_ISSUE   61
#define MEDRP_G_FTR_DIV     62
#define MEDRP_G_FTR         63
#define MEDRP_G_FTR_SCAN    64

#define MEDRP_P_NAME        0
#define MEDRP_P_PID         1
#define MEDRP_P_DOCTOR      2
#define MEDRP_P_DATE        3
#define MEDRP_P_GENDER      4
#define MEDRP_P_AGE         5
#define MEDRP_P_HEART       6
#define MEDRP_P_PRESSURE    7
#define MEDRP_P_TEMP        8
#define MEDRP_P_OXYGEN      9
#define MEDRP_P_BODY1       10
#define MEDRP_P_BODY2       11
#define MEDRP_P_BODY3       12
#define MEDRP_P_BODY4       13
#define MEDRP_P_BODY5       14
#define MEDRP_P_BODY6       15
#define MEDRP_P_BODY7       16
#define MEDRP_P_BODY8       17
#define MEDRP_P_COND        18
#define MEDRP_P_MSTAT       19
#define MEDRP_P_DIAG1       20
#define MEDRP_P_DIAG2       21
#define MEDRP_P_TREAT1      22
#define MEDRP_P_TREAT2      23
#define MEDRP_P_RNAME       24
#define MEDRP_P_RID         25
#define MEDRP_P_RCOND       26
#define MEDRP_P_DOCNO       27
#define MEDRP_P_DEXAMINER   28
#define MEDRP_P_DDATE       29

#define MEDRP_C_CYAN    0x37D6E8FF
#define MEDRP_C_GREEN   0x43D69BFF
#define MEDRP_C_RED     0xFF6474FF
#define MEDRP_C_YELLOW  0xF5BD58FF
#define MEDRP_C_TEXT    0xE9F0F8FF
#define MEDRP_C_MUTED   0x8291A5FF
#define MEDRP_C_DIM     0x526276FF
#define MEDRP_C_BORDER  0x233143FF
#define MEDRP_C_PANEL   0x101925FF
#define MEDRP_C_PANEL2  0x0B1520FF
#define MEDRP_C_CARD    0x0A101CFF

enum e_MedRpData
{
	mrPatient[MAX_PLAYER_NAME + 1],
	mrPatientID,
	mrDoctor[MAX_PLAYER_NAME + 1],
	mrDate[24],
	mrGender[12],
	mrAge,
	mrHeart,
	mrPressure[12],
	mrTemp[8],
	mrOxygen,
	mrCondition[24],
	mrStatus[28],
	mrDiagL1[64],
	mrDiagL2[64],
	mrTreatL1[64],
	mrTreatL2[64],
	mrDocNo[16],
	mrDocDate[24]
};

new Text:MedRpG[MEDRP_G_COUNT];
new PlayerText:MedRpP[MAX_PLAYERS][MEDRP_P_COUNT];
new MedRpData[MAX_PLAYERS][e_MedRpData];
new MedRpBody[MAX_PLAYERS][8][14];

new bool:pMedRpOpen[MAX_PLAYERS];
new pMedRpTarget[MAX_PLAYERS];
new pMedRpCond[MAX_PLAYERS][24];
new pMedRpStatus[MAX_PLAYERS][28];
new pMedRpDiag[MAX_PLAYERS][112];
new pMedRpTreat[MAX_PLAYERS][112];
new MedRpSerial;

CreateMedicalReportTD()
{
	MedRpG[MEDRP_G_DIM] = TextDrawCreate(0.000, 0.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_DIM], 640.000, 480.000);
	TextDrawAlignment(MedRpG[MEDRP_G_DIM], 1);
	TextDrawColor(MedRpG[MEDRP_G_DIM], 0x05080FEE);
	TextDrawSetShadow(MedRpG[MEDRP_G_DIM], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_DIM], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_DIM], 255);
	TextDrawFont(MedRpG[MEDRP_G_DIM], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_DIM], 1);

	MedRpG[MEDRP_G_CARD_BORDER] = TextDrawCreate(56.000, 42.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_CARD_BORDER], 528.000, 396.000);
	TextDrawAlignment(MedRpG[MEDRP_G_CARD_BORDER], 1);
	TextDrawColor(MedRpG[MEDRP_G_CARD_BORDER], 0x37D6E833);
	TextDrawSetShadow(MedRpG[MEDRP_G_CARD_BORDER], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_CARD_BORDER], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_CARD_BORDER], 255);
	TextDrawFont(MedRpG[MEDRP_G_CARD_BORDER], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_CARD_BORDER], 1);

	MedRpG[MEDRP_G_CARD] = TextDrawCreate(58.000, 44.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_CARD], 524.000, 392.000);
	TextDrawAlignment(MedRpG[MEDRP_G_CARD], 1);
	TextDrawColor(MedRpG[MEDRP_G_CARD], MEDRP_C_CARD);
	TextDrawSetShadow(MedRpG[MEDRP_G_CARD], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_CARD], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_CARD], 255);
	TextDrawFont(MedRpG[MEDRP_G_CARD], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_CARD], 1);

	MedRpG[MEDRP_G_ACCENT_TOP] = TextDrawCreate(58.000, 44.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_ACCENT_TOP], 524.000, 3.000);
	TextDrawAlignment(MedRpG[MEDRP_G_ACCENT_TOP], 1);
	TextDrawColor(MedRpG[MEDRP_G_ACCENT_TOP], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_ACCENT_TOP], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_ACCENT_TOP], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_ACCENT_TOP], 255);
	TextDrawFont(MedRpG[MEDRP_G_ACCENT_TOP], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_ACCENT_TOP], 1);

	MedRpG[MEDRP_G_ACCENT_BOT] = TextDrawCreate(58.000, 433.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_ACCENT_BOT], 524.000, 3.000);
	TextDrawAlignment(MedRpG[MEDRP_G_ACCENT_BOT], 1);
	TextDrawColor(MedRpG[MEDRP_G_ACCENT_BOT], 0x37D6E8AA);
	TextDrawSetShadow(MedRpG[MEDRP_G_ACCENT_BOT], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_ACCENT_BOT], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_ACCENT_BOT], 255);
	TextDrawFont(MedRpG[MEDRP_G_ACCENT_BOT], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_ACCENT_BOT], 1);

	MedRpG[MEDRP_G_HDR_DIV] = TextDrawCreate(74.000, 96.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_HDR_DIV], 492.000, 1.000);
	TextDrawAlignment(MedRpG[MEDRP_G_HDR_DIV], 1);
	TextDrawColor(MedRpG[MEDRP_G_HDR_DIV], MEDRP_C_BORDER);
	TextDrawSetShadow(MedRpG[MEDRP_G_HDR_DIV], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_HDR_DIV], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_HDR_DIV], 255);
	TextDrawFont(MedRpG[MEDRP_G_HDR_DIV], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_HDR_DIV], 1);

	MedRpG[MEDRP_G_LOGO_BG] = TextDrawCreate(74.000, 58.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_LOGO_BG], 30.000, 30.000);
	TextDrawAlignment(MedRpG[MEDRP_G_LOGO_BG], 1);
	TextDrawColor(MedRpG[MEDRP_G_LOGO_BG], 0x15313DFF);
	TextDrawSetShadow(MedRpG[MEDRP_G_LOGO_BG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LOGO_BG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LOGO_BG], 255);
	TextDrawFont(MedRpG[MEDRP_G_LOGO_BG], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_LOGO_BG], 1);

	MedRpG[MEDRP_G_LOGO] = TextDrawCreate(89.000, 61.000, "+");
	TextDrawLetterSize(MedRpG[MEDRP_G_LOGO], 0.340, 1.350);
	TextDrawAlignment(MedRpG[MEDRP_G_LOGO], 2);
	TextDrawColor(MedRpG[MEDRP_G_LOGO], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_LOGO], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LOGO], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LOGO], 255);
	TextDrawFont(MedRpG[MEDRP_G_LOGO], 2);
	TextDrawSetProportional(MedRpG[MEDRP_G_LOGO], 1);

	MedRpG[MEDRP_G_BRAND] = TextDrawCreate(112.000, 56.000, "MEDICAL SYSTEM");
	TextDrawLetterSize(MedRpG[MEDRP_G_BRAND], 0.180, 1.000);
	TextDrawAlignment(MedRpG[MEDRP_G_BRAND], 1);
	TextDrawColor(MedRpG[MEDRP_G_BRAND], MEDRP_C_TEXT);
	TextDrawSetShadow(MedRpG[MEDRP_G_BRAND], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BRAND], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BRAND], 255);
	TextDrawFont(MedRpG[MEDRP_G_BRAND], 2);
	TextDrawSetProportional(MedRpG[MEDRP_G_BRAND], 1);

	MedRpG[MEDRP_G_BRAND_SUB] = TextDrawCreate(112.000, 70.000, "HUMAN BODY EXAMINATION");
	TextDrawLetterSize(MedRpG[MEDRP_G_BRAND_SUB], 0.085, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BRAND_SUB], 1);
	TextDrawColor(MedRpG[MEDRP_G_BRAND_SUB], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_BRAND_SUB], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BRAND_SUB], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BRAND_SUB], 255);
	TextDrawFont(MedRpG[MEDRP_G_BRAND_SUB], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BRAND_SUB], 1);

	MedRpG[MEDRP_G_STATUS_DOT] = TextDrawCreate(472.000, 64.000, "LD_BEAT:chit");
	TextDrawTextSize(MedRpG[MEDRP_G_STATUS_DOT], 5.000, 5.000);
	TextDrawAlignment(MedRpG[MEDRP_G_STATUS_DOT], 1);
	TextDrawColor(MedRpG[MEDRP_G_STATUS_DOT], MEDRP_C_GREEN);
	TextDrawSetShadow(MedRpG[MEDRP_G_STATUS_DOT], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_STATUS_DOT], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_STATUS_DOT], 255);
	TextDrawFont(MedRpG[MEDRP_G_STATUS_DOT], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_STATUS_DOT], 1);

	MedRpG[MEDRP_G_STATUS_TXT] = TextDrawCreate(480.000, 62.000, "SYSTEM ONLINE");
	TextDrawLetterSize(MedRpG[MEDRP_G_STATUS_TXT], 0.080, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_STATUS_TXT], 1);
	TextDrawColor(MedRpG[MEDRP_G_STATUS_TXT], MEDRP_C_GREEN);
	TextDrawSetShadow(MedRpG[MEDRP_G_STATUS_TXT], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_STATUS_TXT], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_STATUS_TXT], 255);
	TextDrawFont(MedRpG[MEDRP_G_STATUS_TXT], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_STATUS_TXT], 1);

	MedRpG[MEDRP_G_TITLE] = TextDrawCreate(74.000, 103.000, "MEDICAL EXAMINATION");
	TextDrawLetterSize(MedRpG[MEDRP_G_TITLE], 0.280, 1.350);
	TextDrawAlignment(MedRpG[MEDRP_G_TITLE], 1);
	TextDrawColor(MedRpG[MEDRP_G_TITLE], MEDRP_C_TEXT);
	TextDrawSetShadow(MedRpG[MEDRP_G_TITLE], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_TITLE], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_TITLE], 255);
	TextDrawFont(MedRpG[MEDRP_G_TITLE], 2);
	TextDrawSetProportional(MedRpG[MEDRP_G_TITLE], 1);

	MedRpG[MEDRP_G_SUBTITLE] = TextDrawCreate(74.000, 121.000, "Human Body Examination  |  Medical Department");
	TextDrawLetterSize(MedRpG[MEDRP_G_SUBTITLE], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_SUBTITLE], 1);
	TextDrawColor(MedRpG[MEDRP_G_SUBTITLE], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_SUBTITLE], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SUBTITLE], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SUBTITLE], 255);
	TextDrawFont(MedRpG[MEDRP_G_SUBTITLE], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SUBTITLE], 1);

	MedRpG[MEDRP_G_SEC1] = TextDrawCreate(74.000, 138.000, "01 / PATIENT INFORMATION");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC1], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC1], 1);
	TextDrawColor(MedRpG[MEDRP_G_SEC1], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC1], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC1], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC1], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC1], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC1], 1);

	MedRpG[MEDRP_G_SEC1_TAG] = TextDrawCreate(366.000, 138.000, "IDENTIFICATION");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC1_TAG], 0.075, 0.500);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC1_TAG], 3);
	TextDrawColor(MedRpG[MEDRP_G_SEC1_TAG], MEDRP_C_DIM);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC1_TAG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC1_TAG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC1_TAG], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC1_TAG], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC1_TAG], 1);

	MedRpG[MEDRP_G_LBL_NAME] = TextDrawCreate(74.000, 150.000, "PATIENT NAME");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_NAME], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_NAME], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_NAME], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_NAME], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_NAME], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_NAME], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_NAME], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_NAME], 1);

	MedRpG[MEDRP_G_LBL_PID] = TextDrawCreate(224.000, 150.000, "PATIENT ID");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_PID], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_PID], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_PID], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_PID], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_PID], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_PID], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_PID], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_PID], 1);

	MedRpG[MEDRP_G_LBL_DOC] = TextDrawCreate(74.000, 171.000, "EXAMINER / DOCTOR");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_DOC], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_DOC], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_DOC], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_DOC], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_DOC], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_DOC], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_DOC], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_DOC], 1);

	MedRpG[MEDRP_G_LBL_DATE] = TextDrawCreate(224.000, 171.000, "EXAMINATION DATE");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_DATE], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_DATE], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_DATE], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_DATE], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_DATE], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_DATE], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_DATE], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_DATE], 1);

	MedRpG[MEDRP_G_LBL_GENDER] = TextDrawCreate(74.000, 192.000, "GENDER");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_GENDER], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_GENDER], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_GENDER], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_GENDER], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_GENDER], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_GENDER], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_GENDER], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_GENDER], 1);

	MedRpG[MEDRP_G_LBL_AGE] = TextDrawCreate(224.000, 192.000, "AGE");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_AGE], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_AGE], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_AGE], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_AGE], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_AGE], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_AGE], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_AGE], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_AGE], 1);

	MedRpG[MEDRP_G_DIV1] = TextDrawCreate(74.000, 212.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_DIV1], 292.000, 1.000);
	TextDrawAlignment(MedRpG[MEDRP_G_DIV1], 1);
	TextDrawColor(MedRpG[MEDRP_G_DIV1], 0x1E293BFF);
	TextDrawSetShadow(MedRpG[MEDRP_G_DIV1], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_DIV1], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_DIV1], 255);
	TextDrawFont(MedRpG[MEDRP_G_DIV1], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_DIV1], 1);

	MedRpG[MEDRP_G_SEC2] = TextDrawCreate(74.000, 218.000, "02 / VITAL SIGNS");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC2], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC2], 1);
	TextDrawColor(MedRpG[MEDRP_G_SEC2], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC2], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC2], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC2], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC2], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC2], 1);

	MedRpG[MEDRP_G_SEC2_TAG] = TextDrawCreate(366.000, 218.000, "HEALTH METRICS");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC2_TAG], 0.075, 0.500);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC2_TAG], 3);
	TextDrawColor(MedRpG[MEDRP_G_SEC2_TAG], MEDRP_C_DIM);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC2_TAG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC2_TAG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC2_TAG], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC2_TAG], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC2_TAG], 1);

	MedRpG[MEDRP_G_VBOX1] = TextDrawCreate(74.000, 230.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_VBOX1], 68.000, 30.000);
	TextDrawAlignment(MedRpG[MEDRP_G_VBOX1], 1);
	TextDrawColor(MedRpG[MEDRP_G_VBOX1], MEDRP_C_PANEL2);
	TextDrawSetShadow(MedRpG[MEDRP_G_VBOX1], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VBOX1], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VBOX1], 255);
	TextDrawFont(MedRpG[MEDRP_G_VBOX1], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_VBOX1], 1);

	MedRpG[MEDRP_G_VBOX2] = TextDrawCreate(148.000, 230.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_VBOX2], 68.000, 30.000);
	TextDrawAlignment(MedRpG[MEDRP_G_VBOX2], 1);
	TextDrawColor(MedRpG[MEDRP_G_VBOX2], MEDRP_C_PANEL2);
	TextDrawSetShadow(MedRpG[MEDRP_G_VBOX2], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VBOX2], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VBOX2], 255);
	TextDrawFont(MedRpG[MEDRP_G_VBOX2], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_VBOX2], 1);

	MedRpG[MEDRP_G_VBOX3] = TextDrawCreate(222.000, 230.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_VBOX3], 68.000, 30.000);
	TextDrawAlignment(MedRpG[MEDRP_G_VBOX3], 1);
	TextDrawColor(MedRpG[MEDRP_G_VBOX3], MEDRP_C_PANEL2);
	TextDrawSetShadow(MedRpG[MEDRP_G_VBOX3], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VBOX3], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VBOX3], 255);
	TextDrawFont(MedRpG[MEDRP_G_VBOX3], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_VBOX3], 1);

	MedRpG[MEDRP_G_VBOX4] = TextDrawCreate(296.000, 230.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_VBOX4], 68.000, 30.000);
	TextDrawAlignment(MedRpG[MEDRP_G_VBOX4], 1);
	TextDrawColor(MedRpG[MEDRP_G_VBOX4], MEDRP_C_PANEL2);
	TextDrawSetShadow(MedRpG[MEDRP_G_VBOX4], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VBOX4], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VBOX4], 255);
	TextDrawFont(MedRpG[MEDRP_G_VBOX4], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_VBOX4], 1);

	MedRpG[MEDRP_G_VLBL1] = TextDrawCreate(81.000, 234.000, "HEART RATE");
	TextDrawLetterSize(MedRpG[MEDRP_G_VLBL1], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_VLBL1], 1);
	TextDrawColor(MedRpG[MEDRP_G_VLBL1], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_VLBL1], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VLBL1], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VLBL1], 255);
	TextDrawFont(MedRpG[MEDRP_G_VLBL1], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_VLBL1], 1);

	MedRpG[MEDRP_G_VLBL2] = TextDrawCreate(155.000, 234.000, "BLOOD PRESSURE");
	TextDrawLetterSize(MedRpG[MEDRP_G_VLBL2], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_VLBL2], 1);
	TextDrawColor(MedRpG[MEDRP_G_VLBL2], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_VLBL2], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VLBL2], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VLBL2], 255);
	TextDrawFont(MedRpG[MEDRP_G_VLBL2], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_VLBL2], 1);

	MedRpG[MEDRP_G_VLBL3] = TextDrawCreate(229.000, 234.000, "TEMPERATURE");
	TextDrawLetterSize(MedRpG[MEDRP_G_VLBL3], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_VLBL3], 1);
	TextDrawColor(MedRpG[MEDRP_G_VLBL3], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_VLBL3], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VLBL3], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VLBL3], 255);
	TextDrawFont(MedRpG[MEDRP_G_VLBL3], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_VLBL3], 1);

	MedRpG[MEDRP_G_VLBL4] = TextDrawCreate(303.000, 234.000, "OXYGEN LEVEL");
	TextDrawLetterSize(MedRpG[MEDRP_G_VLBL4], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_VLBL4], 1);
	TextDrawColor(MedRpG[MEDRP_G_VLBL4], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_VLBL4], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_VLBL4], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_VLBL4], 255);
	TextDrawFont(MedRpG[MEDRP_G_VLBL4], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_VLBL4], 1);

	MedRpG[MEDRP_G_DIV2] = TextDrawCreate(74.000, 266.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_DIV2], 292.000, 1.000);
	TextDrawAlignment(MedRpG[MEDRP_G_DIV2], 1);
	TextDrawColor(MedRpG[MEDRP_G_DIV2], 0x1E293BFF);
	TextDrawSetShadow(MedRpG[MEDRP_G_DIV2], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_DIV2], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_DIV2], 255);
	TextDrawFont(MedRpG[MEDRP_G_DIV2], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_DIV2], 1);

	MedRpG[MEDRP_G_SEC3] = TextDrawCreate(74.000, 272.000, "03 / BODY EXAMINATION");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC3], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC3], 1);
	TextDrawColor(MedRpG[MEDRP_G_SEC3], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC3], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC3], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC3], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC3], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC3], 1);

	MedRpG[MEDRP_G_SEC3_TAG] = TextDrawCreate(366.000, 272.000, "PHYSICAL ASSESSMENT");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC3_TAG], 0.075, 0.500);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC3_TAG], 3);
	TextDrawColor(MedRpG[MEDRP_G_SEC3_TAG], MEDRP_C_DIM);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC3_TAG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC3_TAG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC3_TAG], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC3_TAG], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC3_TAG], 1);

	MedRpG[MEDRP_G_BODY1] = TextDrawCreate(74.000, 284.000, "Head");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY1], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY1], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY1], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY1], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY1], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY1], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY1], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY1], 1);

	MedRpG[MEDRP_G_BODY2] = TextDrawCreate(224.000, 284.000, "Neck");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY2], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY2], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY2], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY2], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY2], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY2], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY2], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY2], 1);

	MedRpG[MEDRP_G_BODY3] = TextDrawCreate(74.000, 295.000, "Chest");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY3], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY3], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY3], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY3], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY3], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY3], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY3], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY3], 1);

	MedRpG[MEDRP_G_BODY4] = TextDrawCreate(224.000, 295.000, "Abdomen");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY4], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY4], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY4], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY4], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY4], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY4], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY4], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY4], 1);

	MedRpG[MEDRP_G_BODY5] = TextDrawCreate(74.000, 306.000, "Left Arm");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY5], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY5], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY5], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY5], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY5], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY5], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY5], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY5], 1);

	MedRpG[MEDRP_G_BODY6] = TextDrawCreate(224.000, 306.000, "Right Arm");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY6], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY6], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY6], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY6], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY6], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY6], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY6], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY6], 1);

	MedRpG[MEDRP_G_BODY7] = TextDrawCreate(74.000, 317.000, "Left Leg");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY7], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY7], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY7], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY7], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY7], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY7], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY7], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY7], 1);

	MedRpG[MEDRP_G_BODY8] = TextDrawCreate(224.000, 317.000, "Right Leg");
	TextDrawLetterSize(MedRpG[MEDRP_G_BODY8], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_BODY8], 1);
	TextDrawColor(MedRpG[MEDRP_G_BODY8], 0xCBD5E1FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_BODY8], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_BODY8], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_BODY8], 255);
	TextDrawFont(MedRpG[MEDRP_G_BODY8], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_BODY8], 1);

	MedRpG[MEDRP_G_DIV3] = TextDrawCreate(74.000, 327.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_DIV3], 292.000, 1.000);
	TextDrawAlignment(MedRpG[MEDRP_G_DIV3], 1);
	TextDrawColor(MedRpG[MEDRP_G_DIV3], 0x1E293BFF);
	TextDrawSetShadow(MedRpG[MEDRP_G_DIV3], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_DIV3], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_DIV3], 255);
	TextDrawFont(MedRpG[MEDRP_G_DIV3], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_DIV3], 1);

	MedRpG[MEDRP_G_SEC4] = TextDrawCreate(74.000, 332.000, "04 / MEDICAL NOTES");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC4], 0.090, 0.550);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC4], 1);
	TextDrawColor(MedRpG[MEDRP_G_SEC4], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC4], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC4], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC4], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC4], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC4], 1);

	MedRpG[MEDRP_G_SEC4_TAG] = TextDrawCreate(366.000, 332.000, "DOCUMENTATION");
	TextDrawLetterSize(MedRpG[MEDRP_G_SEC4_TAG], 0.075, 0.500);
	TextDrawAlignment(MedRpG[MEDRP_G_SEC4_TAG], 3);
	TextDrawColor(MedRpG[MEDRP_G_SEC4_TAG], MEDRP_C_DIM);
	TextDrawSetShadow(MedRpG[MEDRP_G_SEC4_TAG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_SEC4_TAG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_SEC4_TAG], 255);
	TextDrawFont(MedRpG[MEDRP_G_SEC4_TAG], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_SEC4_TAG], 1);

	MedRpG[MEDRP_G_LBL_COND] = TextDrawCreate(74.000, 343.000, "OVERALL CONDITION");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_COND], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_COND], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_COND], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_COND], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_COND], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_COND], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_COND], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_COND], 1);

	MedRpG[MEDRP_G_LBL_MSTAT] = TextDrawCreate(224.000, 343.000, "MEDICAL STATUS");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_MSTAT], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_MSTAT], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_MSTAT], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_MSTAT], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_MSTAT], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_MSTAT], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_MSTAT], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_MSTAT], 1);

	MedRpG[MEDRP_G_LBL_DIAG] = TextDrawCreate(74.000, 362.000, "DIAGNOSIS / FINDINGS");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_DIAG], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_DIAG], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_DIAG], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_DIAG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_DIAG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_DIAG], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_DIAG], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_DIAG], 1);

	MedRpG[MEDRP_G_LBL_TREAT] = TextDrawCreate(74.000, 387.000, "TREATMENT / RECOMMENDATIONS");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_TREAT], 0.070, 0.450);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_TREAT], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_TREAT], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_TREAT], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_TREAT], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_TREAT], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_TREAT], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_TREAT], 1);

	MedRpG[MEDRP_G_RCARD_BORD] = TextDrawCreate(384.000, 138.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_RCARD_BORD], 188.000, 198.000);
	TextDrawAlignment(MedRpG[MEDRP_G_RCARD_BORD], 1);
	TextDrawColor(MedRpG[MEDRP_G_RCARD_BORD], MEDRP_C_BORDER);
	TextDrawSetShadow(MedRpG[MEDRP_G_RCARD_BORD], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_RCARD_BORD], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_RCARD_BORD], 255);
	TextDrawFont(MedRpG[MEDRP_G_RCARD_BORD], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_RCARD_BORD], 1);

	MedRpG[MEDRP_G_RCARD] = TextDrawCreate(386.000, 140.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_RCARD], 184.000, 194.000);
	TextDrawAlignment(MedRpG[MEDRP_G_RCARD], 1);
	TextDrawColor(MedRpG[MEDRP_G_RCARD], MEDRP_C_PANEL);
	TextDrawSetShadow(MedRpG[MEDRP_G_RCARD], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_RCARD], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_RCARD], 255);
	TextDrawFont(MedRpG[MEDRP_G_RCARD], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_RCARD], 1);

	MedRpG[MEDRP_G_AVATAR] = TextDrawCreate(396.000, 150.000, "LD_BEAT:chit");
	TextDrawTextSize(MedRpG[MEDRP_G_AVATAR], 34.000, 34.000);
	TextDrawAlignment(MedRpG[MEDRP_G_AVATAR], 1);
	TextDrawColor(MedRpG[MEDRP_G_AVATAR], 0x15313DFF);
	TextDrawSetShadow(MedRpG[MEDRP_G_AVATAR], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_AVATAR], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_AVATAR], 255);
	TextDrawFont(MedRpG[MEDRP_G_AVATAR], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_AVATAR], 1);

	MedRpG[MEDRP_G_AVATAR_PLUS] = TextDrawCreate(413.000, 153.000, "+");
	TextDrawLetterSize(MedRpG[MEDRP_G_AVATAR_PLUS], 0.300, 1.200);
	TextDrawAlignment(MedRpG[MEDRP_G_AVATAR_PLUS], 2);
	TextDrawColor(MedRpG[MEDRP_G_AVATAR_PLUS], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_AVATAR_PLUS], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_AVATAR_PLUS], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_AVATAR_PLUS], 255);
	TextDrawFont(MedRpG[MEDRP_G_AVATAR_PLUS], 2);
	TextDrawSetProportional(MedRpG[MEDRP_G_AVATAR_PLUS], 1);

	MedRpG[MEDRP_G_RCOND_BG] = TextDrawCreate(396.000, 194.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_RCOND_BG], 164.000, 42.000);
	TextDrawAlignment(MedRpG[MEDRP_G_RCOND_BG], 1);
	TextDrawColor(MedRpG[MEDRP_G_RCOND_BG], 0x132637FF);
	TextDrawSetShadow(MedRpG[MEDRP_G_RCOND_BG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_RCOND_BG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_RCOND_BG], 255);
	TextDrawFont(MedRpG[MEDRP_G_RCOND_BG], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_RCOND_BG], 1);

	MedRpG[MEDRP_G_LBL_RCOND] = TextDrawCreate(402.000, 198.000, "CURRENT CONDITION");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_RCOND], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_RCOND], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_RCOND], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_RCOND], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_RCOND], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_RCOND], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_RCOND], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_RCOND], 1);

	MedRpG[MEDRP_G_RINFO_BG] = TextDrawCreate(396.000, 244.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_RINFO_BG], 164.000, 80.000);
	TextDrawAlignment(MedRpG[MEDRP_G_RINFO_BG], 1);
	TextDrawColor(MedRpG[MEDRP_G_RINFO_BG], MEDRP_C_PANEL2);
	TextDrawSetShadow(MedRpG[MEDRP_G_RINFO_BG], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_RINFO_BG], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_RINFO_BG], 255);
	TextDrawFont(MedRpG[MEDRP_G_RINFO_BG], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_RINFO_BG], 1);

	MedRpG[MEDRP_G_RINFO_TITLE] = TextDrawCreate(402.000, 250.000, "DOCUMENT INFO");
	TextDrawLetterSize(MedRpG[MEDRP_G_RINFO_TITLE], 0.080, 0.500);
	TextDrawAlignment(MedRpG[MEDRP_G_RINFO_TITLE], 1);
	TextDrawColor(MedRpG[MEDRP_G_RINFO_TITLE], MEDRP_C_CYAN);
	TextDrawSetShadow(MedRpG[MEDRP_G_RINFO_TITLE], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_RINFO_TITLE], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_RINFO_TITLE], 255);
	TextDrawFont(MedRpG[MEDRP_G_RINFO_TITLE], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_RINFO_TITLE], 1);

	MedRpG[MEDRP_G_LBL_DOCNO] = TextDrawCreate(402.000, 262.000, "NO. SURAT");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_DOCNO], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_DOCNO], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_DOCNO], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_DOCNO], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_DOCNO], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_DOCNO], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_DOCNO], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_DOCNO], 1);

	MedRpG[MEDRP_G_LBL_EXAMINER] = TextDrawCreate(402.000, 282.000, "EXAMINER");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_EXAMINER], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_EXAMINER], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_EXAMINER], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_EXAMINER], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_EXAMINER], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_EXAMINER], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_EXAMINER], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_EXAMINER], 1);

	MedRpG[MEDRP_G_LBL_ISSUE] = TextDrawCreate(402.000, 302.000, "TANGGAL");
	TextDrawLetterSize(MedRpG[MEDRP_G_LBL_ISSUE], 0.065, 0.400);
	TextDrawAlignment(MedRpG[MEDRP_G_LBL_ISSUE], 1);
	TextDrawColor(MedRpG[MEDRP_G_LBL_ISSUE], MEDRP_C_MUTED);
	TextDrawSetShadow(MedRpG[MEDRP_G_LBL_ISSUE], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_LBL_ISSUE], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_LBL_ISSUE], 255);
	TextDrawFont(MedRpG[MEDRP_G_LBL_ISSUE], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_LBL_ISSUE], 1);

	MedRpG[MEDRP_G_FTR_DIV] = TextDrawCreate(74.000, 410.000, "LD_SPAC:white");
	TextDrawTextSize(MedRpG[MEDRP_G_FTR_DIV], 492.000, 1.000);
	TextDrawAlignment(MedRpG[MEDRP_G_FTR_DIV], 1);
	TextDrawColor(MedRpG[MEDRP_G_FTR_DIV], MEDRP_C_BORDER);
	TextDrawSetShadow(MedRpG[MEDRP_G_FTR_DIV], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_FTR_DIV], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_FTR_DIV], 255);
	TextDrawFont(MedRpG[MEDRP_G_FTR_DIV], 4);
	TextDrawSetProportional(MedRpG[MEDRP_G_FTR_DIV], 1);

	MedRpG[MEDRP_G_FTR] = TextDrawCreate(74.000, 415.000, "MEDICAL DEPARTMENT  |  HBE SYSTEM V1.0");
	TextDrawLetterSize(MedRpG[MEDRP_G_FTR], 0.075, 0.500);
	TextDrawAlignment(MedRpG[MEDRP_G_FTR], 1);
	TextDrawColor(MedRpG[MEDRP_G_FTR], MEDRP_C_DIM);
	TextDrawSetShadow(MedRpG[MEDRP_G_FTR], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_FTR], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_FTR], 255);
	TextDrawFont(MedRpG[MEDRP_G_FTR], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_FTR], 1);

	MedRpG[MEDRP_G_FTR_SCAN] = TextDrawCreate(570.000, 415.000, "HBE SCAN");
	TextDrawLetterSize(MedRpG[MEDRP_G_FTR_SCAN], 0.075, 0.500);
	TextDrawAlignment(MedRpG[MEDRP_G_FTR_SCAN], 3);
	TextDrawColor(MedRpG[MEDRP_G_FTR_SCAN], MEDRP_C_DIM);
	TextDrawSetShadow(MedRpG[MEDRP_G_FTR_SCAN], 0);
	TextDrawSetOutline(MedRpG[MEDRP_G_FTR_SCAN], 0);
	TextDrawBackgroundColor(MedRpG[MEDRP_G_FTR_SCAN], 255);
	TextDrawFont(MedRpG[MEDRP_G_FTR_SCAN], 1);
	TextDrawSetProportional(MedRpG[MEDRP_G_FTR_SCAN], 1);
}

CreateMedicalReportPTD(playerid)
{
	pMedRpOpen[playerid] = false;
	pMedRpTarget[playerid] = INVALID_PLAYER_ID;

	MedRpP[playerid][MEDRP_P_NAME] = CreatePlayerTextDraw(playerid, 74.000, 157.000, "Nama Pasien");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_NAME], 0.130, 0.800);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_NAME], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_NAME], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_NAME], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_NAME], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_NAME], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_NAME], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_NAME], 1);

	MedRpP[playerid][MEDRP_P_PID] = CreatePlayerTextDraw(playerid, 224.000, 157.000, "#0");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_PID], 0.130, 0.800);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_PID], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_PID], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_PID], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_PID], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_PID], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_PID], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_PID], 1);

	MedRpP[playerid][MEDRP_P_DOCTOR] = CreatePlayerTextDraw(playerid, 74.000, 178.000, "Dokter");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], 0.115, 0.700);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_DOCTOR], 1);

	MedRpP[playerid][MEDRP_P_DATE] = CreatePlayerTextDraw(playerid, 224.000, 178.000, "01/01/2026");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_DATE], 0.105, 0.650);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_DATE], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_DATE], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_DATE], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_DATE], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_DATE], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_DATE], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_DATE], 1);

	MedRpP[playerid][MEDRP_P_GENDER] = CreatePlayerTextDraw(playerid, 74.000, 199.000, "-");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_GENDER], 0.115, 0.700);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_GENDER], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_GENDER], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_GENDER], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_GENDER], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_GENDER], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_GENDER], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_GENDER], 1);

	MedRpP[playerid][MEDRP_P_AGE] = CreatePlayerTextDraw(playerid, 224.000, 199.000, "-");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_AGE], 0.115, 0.700);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_AGE], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_AGE], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_AGE], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_AGE], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_AGE], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_AGE], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_AGE], 1);

	MedRpP[playerid][MEDRP_P_HEART] = CreatePlayerTextDraw(playerid, 81.000, 243.000, "72 BPM");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_HEART], 0.140, 0.900);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_HEART], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_HEART], MEDRP_C_CYAN);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_HEART], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_HEART], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_HEART], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_HEART], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_HEART], 1);

	MedRpP[playerid][MEDRP_P_PRESSURE] = CreatePlayerTextDraw(playerid, 155.000, 243.000, "120/80");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], 0.140, 0.900);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], MEDRP_C_CYAN);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_PRESSURE], 1);

	MedRpP[playerid][MEDRP_P_TEMP] = CreatePlayerTextDraw(playerid, 229.000, 243.000, "36.5 C");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_TEMP], 0.140, 0.900);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_TEMP], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_TEMP], MEDRP_C_CYAN);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_TEMP], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_TEMP], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_TEMP], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_TEMP], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_TEMP], 1);

	MedRpP[playerid][MEDRP_P_OXYGEN] = CreatePlayerTextDraw(playerid, 303.000, 243.000, "98 %");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], 0.140, 0.900);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], MEDRP_C_CYAN);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_OXYGEN], 1);

	MedRpP[playerid][MEDRP_P_BODY1] = CreatePlayerTextDraw(playerid, 208.000, 284.000, "Normal");
	MedRpP[playerid][MEDRP_P_BODY2] = CreatePlayerTextDraw(playerid, 358.000, 284.000, "Normal");
	MedRpP[playerid][MEDRP_P_BODY3] = CreatePlayerTextDraw(playerid, 208.000, 295.000, "Normal");
	MedRpP[playerid][MEDRP_P_BODY4] = CreatePlayerTextDraw(playerid, 358.000, 295.000, "Normal");
	MedRpP[playerid][MEDRP_P_BODY5] = CreatePlayerTextDraw(playerid, 208.000, 306.000, "Normal");
	MedRpP[playerid][MEDRP_P_BODY6] = CreatePlayerTextDraw(playerid, 358.000, 306.000, "Normal");
	MedRpP[playerid][MEDRP_P_BODY7] = CreatePlayerTextDraw(playerid, 208.000, 317.000, "Normal");
	MedRpP[playerid][MEDRP_P_BODY8] = CreatePlayerTextDraw(playerid, 358.000, 317.000, "Normal");

	for(new i = MEDRP_P_BODY1; i <= MEDRP_P_BODY8; i++)
	{
		PlayerTextDrawLetterSize(playerid, MedRpP[playerid][i], 0.090, 0.550);
		PlayerTextDrawAlignment(playerid, MedRpP[playerid][i], 3);
		PlayerTextDrawColor(playerid, MedRpP[playerid][i], MEDRP_C_GREEN);
		PlayerTextDrawSetShadow(playerid, MedRpP[playerid][i], 0);
		PlayerTextDrawSetOutline(playerid, MedRpP[playerid][i], 0);
		PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][i], 255);
		PlayerTextDrawFont(playerid, MedRpP[playerid][i], 1);
		PlayerTextDrawSetProportional(playerid, MedRpP[playerid][i], 1);
	}

	MedRpP[playerid][MEDRP_P_COND] = CreatePlayerTextDraw(playerid, 74.000, 350.000, "Stable");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_COND], 0.120, 0.750);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_COND], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_COND], MEDRP_C_GREEN);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_COND], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_COND], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_COND], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_COND], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_COND], 1);

	MedRpP[playerid][MEDRP_P_MSTAT] = CreatePlayerTextDraw(playerid, 224.000, 350.000, "Healthy");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_MSTAT], 0.120, 0.750);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_MSTAT], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_MSTAT], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_MSTAT], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_MSTAT], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_MSTAT], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_MSTAT], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_MSTAT], 1);

	MedRpP[playerid][MEDRP_P_DIAG1] = CreatePlayerTextDraw(playerid, 74.000, 369.000, "-");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 0.085, 0.550);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 0xCBD5E1FF);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_DIAG1], 1);

	MedRpP[playerid][MEDRP_P_DIAG2] = CreatePlayerTextDraw(playerid, 74.000, 377.000, "");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 0.085, 0.550);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 0xCBD5E1FF);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_DIAG2], 1);

	MedRpP[playerid][MEDRP_P_TREAT1] = CreatePlayerTextDraw(playerid, 74.000, 394.000, "-");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 0.085, 0.550);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 0xCBD5E1FF);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_TREAT1], 1);

	MedRpP[playerid][MEDRP_P_TREAT2] = CreatePlayerTextDraw(playerid, 74.000, 402.000, "");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 0.085, 0.550);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 0xCBD5E1FF);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_TREAT2], 1);

	MedRpP[playerid][MEDRP_P_RNAME] = CreatePlayerTextDraw(playerid, 438.000, 151.000, "Nama Pasien");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_RNAME], 0.160, 0.900);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_RNAME], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_RNAME], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_RNAME], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_RNAME], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_RNAME], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_RNAME], 2);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_RNAME], 1);

	MedRpP[playerid][MEDRP_P_RID] = CreatePlayerTextDraw(playerid, 438.000, 165.000, "ID: 0");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_RID], 0.100, 0.550);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_RID], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_RID], MEDRP_C_MUTED);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_RID], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_RID], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_RID], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_RID], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_RID], 1);

	MedRpP[playerid][MEDRP_P_RCOND] = CreatePlayerTextDraw(playerid, 402.000, 207.000, "STABLE");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_RCOND], 0.145, 0.850);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_RCOND], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_RCOND], MEDRP_C_GREEN);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_RCOND], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_RCOND], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_RCOND], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_RCOND], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_RCOND], 1);

	MedRpP[playerid][MEDRP_P_DOCNO] = CreatePlayerTextDraw(playerid, 402.000, 269.000, "HBE-00000");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_DOCNO], 0.100, 0.600);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_DOCNO], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_DOCNO], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_DOCNO], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_DOCNO], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_DOCNO], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_DOCNO], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_DOCNO], 1);

	MedRpP[playerid][MEDRP_P_DEXAMINER] = CreatePlayerTextDraw(playerid, 402.000, 289.000, "Dokter");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], 0.100, 0.600);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], MEDRP_C_TEXT);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_DEXAMINER], 1);

	MedRpP[playerid][MEDRP_P_DDATE] = CreatePlayerTextDraw(playerid, 402.000, 309.000, "01/01/2026 00:00:00");
	PlayerTextDrawLetterSize(playerid, MedRpP[playerid][MEDRP_P_DDATE], 0.090, 0.550);
	PlayerTextDrawAlignment(playerid, MedRpP[playerid][MEDRP_P_DDATE], 1);
	PlayerTextDrawColor(playerid, MedRpP[playerid][MEDRP_P_DDATE], MEDRP_C_MUTED);
	PlayerTextDrawSetShadow(playerid, MedRpP[playerid][MEDRP_P_DDATE], 0);
	PlayerTextDrawSetOutline(playerid, MedRpP[playerid][MEDRP_P_DDATE], 0);
	PlayerTextDrawBackgroundColor(playerid, MedRpP[playerid][MEDRP_P_DDATE], 255);
	PlayerTextDrawFont(playerid, MedRpP[playerid][MEDRP_P_DDATE], 1);
	PlayerTextDrawSetProportional(playerid, MedRpP[playerid][MEDRP_P_DDATE], 1);
}

MedRp_GetAge(playerid)
{
	new day, month, year;
	if(sscanf(AccountData[playerid][pBirthday], "p</>ddd", day, month, year)) return 0;

	new todayYear, todayMonth, todayDay;
	getdate(todayYear, todayMonth, todayDay);

	new age = todayYear - year;
	if(todayMonth < month || (todayMonth == month && todayDay < day)) age--;
	if(age < 0 || age > 120) return 0;
	return age;
}

MedRp_SevColor(const value[])
{
	if(!strcmp(value, "Critical", true) || !strcmp(value, "Injured", true) || !strcmp(value, "Requires Hospitalization", true))
		return MEDRP_C_RED;

	if(!strcmp(value, "Needs Treatment", true) || !strcmp(value, "Minor Injury", true) || !strcmp(value, "Abnormal", true))
		return MEDRP_C_YELLOW;

	if(!strcmp(value, "Stable", true) || !strcmp(value, "Healthy", true) || !strcmp(value, "Normal", true))
		return MEDRP_C_GREEN;

	return MEDRP_C_CYAN;
}

MedRp_Wrap(const source[], line1[], line2[], cut)
{
	new len = strlen(source);
	line2[0] = EOS;

	if(len <= cut)
	{
		strmid(line1, source, 0, len, 64);
		return 1;
	}

	new split = cut;
	while(split > 0 && source[split] != ' ') split--;
	if(split <= 0) split = cut;

	strmid(line1, source, 0, split, 64);
	strmid(line2, source, split + 1, len, 64);
	return 1;
}

MedRp_ValidTarget(playerid)
{
	new targetid = pMedRpTarget[playerid];

	if(!IsPlayerConnected(targetid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pasien tersebut sudah tidak terkoneksi!");
		return 0;
	}

	if(!AccountData[targetid][pSpawned])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pasien tersebut belum spawn!");
		return 0;
	}

	if(!IsPlayerNearPlayer(playerid, targetid, 3.0))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah tidak dekat dengan pasien tersebut!");
		return 0;
	}
	return 1;
}

MedRp_Build(doctorid, targetid, const condition[], const status[], const diagnosis[], const treatment[])
{
	new r = doctorid;
	new Float:health = AccountData[targetid][pHealth];

	strcopy(MedRpData[r][mrPatient], GetPlayerRoleplayName(targetid));
	MedRpData[r][mrPatientID] = AccountData[targetid][pID];
	strcopy(MedRpData[r][mrDoctor], GetPlayerRoleplayName(doctorid));
	strcopy(MedRpData[r][mrDate], GetSimpleDate());
	strcopy(MedRpData[r][mrDocDate], GetSimpleTime());
	strcopy(MedRpData[r][mrGender], (AccountData[targetid][pGender] == 1) ? ("Laki-Laki") : ("Perempuan"));
	MedRpData[r][mrAge] = MedRp_GetAge(targetid);
	strcopy(MedRpData[r][mrCondition], condition);
	strcopy(MedRpData[r][mrStatus], status);

	MedRp_Wrap(diagnosis, MedRpData[r][mrDiagL1], MedRpData[r][mrDiagL2], 62);
	MedRp_Wrap(treatment, MedRpData[r][mrTreatL1], MedRpData[r][mrTreatL2], 62);

	new heart = 72 + random(9);
	new sys = 112 + random(13);
	new dia = 72 + random(9);
	new oxy = 96 + random(4);
	new Float:temp = 36.4 + (float(random(6)) / 10.0);

	if(health < 85.0)
	{
		heart += 6;
		temp += 0.3;
	}
	if(health < 60.0)
	{
		heart += 10;
		sys -= 12;
		dia -= 6;
		oxy -= 2;
		temp += 0.4;
	}
	if(health < 35.0)
	{
		heart += 12;
		sys -= 12;
		oxy -= 3;
		temp += 0.5;
	}
	if(AccountData[targetid][pHunger] < 30)
	{
		heart += 3;
		sys -= 4;
	}
	if(AccountData[targetid][pThirst] < 30)
	{
		heart += 4;
		temp += 0.2;
	}
	if(AccountData[targetid][pStress] > 60)
	{
		heart += 5;
		sys += 6;
	}

	if(heart > 145) heart = 145;
	if(sys < 80) sys = 80;
	if(dia < 50) dia = 50;
	if(oxy < 85) oxy = 85;
	if(temp > 40.0) temp = 40.0;

	MedRpData[r][mrHeart] = heart;
	format(MedRpData[r][mrPressure], 12, "%d/%d", sys, dia);
	format(MedRpData[r][mrTemp], 8, "%.1f C", temp);
	MedRpData[r][mrOxygen] = oxy;

	for(new i = 0; i < 8; i++)
		strcopy(MedRpBody[r][i], "Normal");

	if(health < 90.0)
	{
		strcopy(MedRpBody[r][2], "Injured");
		strcopy(MedRpBody[r][4], "Injured");
	}
	if(health < 65.0)
	{
		strcopy(MedRpBody[r][0], "Injured");
		strcopy(MedRpBody[r][5], "Injured");
		strcopy(MedRpBody[r][6], "Injured");
	}
	if(health < 40.0)
	{
		strcopy(MedRpBody[r][1], "Injured");
		strcopy(MedRpBody[r][3], "Abnormal");
		strcopy(MedRpBody[r][7], "Injured");
	}

	if(DeathCause[targetid][Shoted]) strcopy(MedRpBody[r][2], "Injured");
	if(DeathCause[targetid][Bruised])
	{
		strcopy(MedRpBody[r][4], "Injured");
		strcopy(MedRpBody[r][5], "Injured");
	}
	if(DeathCause[targetid][Burns]) strcopy(MedRpBody[r][3], "Injured");
	if(DeathCause[targetid][Fallen])
	{
		strcopy(MedRpBody[r][6], "Injured");
		strcopy(MedRpBody[r][7], "Injured");
	}

	MedRpSerial++;
	format(MedRpData[r][mrDocNo], 16, "HBE-%05d", MedRpSerial);
	return 1;
}

MedRp_ShowTo(viewerid, doctorid)
{
	new r = doctorid;
	new string[96];

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_NAME], MedRpData[r][mrPatient]);

	format(string, sizeof(string), "#%d", MedRpData[r][mrPatientID]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_PID], string);

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_DOCTOR], MedRpData[r][mrDoctor]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_DATE], MedRpData[r][mrDate]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_GENDER], MedRpData[r][mrGender]);

	if(MedRpData[r][mrAge] > 0) format(string, sizeof(string), "%d Tahun", MedRpData[r][mrAge]);
	else format(string, sizeof(string), "-");
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_AGE], string);

	format(string, sizeof(string), "%d BPM", MedRpData[r][mrHeart]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_HEART], string);

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_PRESSURE], MedRpData[r][mrPressure]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_TEMP], MedRpData[r][mrTemp]);

	format(string, sizeof(string), "%d %%", MedRpData[r][mrOxygen]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_OXYGEN], string);

	for(new i = 0; i < 8; i++)
	{
		PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_BODY1 + i], MedRpBody[r][i]);
		PlayerTextDrawColor(viewerid, MedRpP[viewerid][MEDRP_P_BODY1 + i], MedRp_SevColor(MedRpBody[r][i]));
	}

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_COND], MedRpData[r][mrCondition]);
	PlayerTextDrawColor(viewerid, MedRpP[viewerid][MEDRP_P_COND], MedRp_SevColor(MedRpData[r][mrCondition]));
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_MSTAT], MedRpData[r][mrStatus]);

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_DIAG1], MedRpData[r][mrDiagL1]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_DIAG2], MedRpData[r][mrDiagL2]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_TREAT1], MedRpData[r][mrTreatL1]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_TREAT2], MedRpData[r][mrTreatL2]);

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_RNAME], MedRpData[r][mrPatient]);
	format(string, sizeof(string), "ID: %d", MedRpData[r][mrPatientID]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_RID], string);

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_RCOND], MedRpData[r][mrCondition]);
	PlayerTextDrawColor(viewerid, MedRpP[viewerid][MEDRP_P_RCOND], MedRp_SevColor(MedRpData[r][mrCondition]));

	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_DOCNO], MedRpData[r][mrDocNo]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_DEXAMINER], MedRpData[r][mrDoctor]);
	PlayerTextDrawSetString(viewerid, MedRpP[viewerid][MEDRP_P_DDATE], MedRpData[r][mrDocDate]);

	for(new i = 0; i < MEDRP_G_COUNT; i++)
		TextDrawShowForPlayer(viewerid, MedRpG[i]);

	for(new i = 0; i < MEDRP_P_COUNT; i++)
		PlayerTextDrawShow(viewerid, MedRpP[viewerid][i]);

	pMedRpOpen[viewerid] = true;
	return 1;
}

MedRp_Hide(playerid)
{
	if(!pMedRpOpen[playerid]) return 0;

	for(new i = 0; i < MEDRP_G_COUNT; i++)
		TextDrawHideForPlayer(playerid, MedRpG[i]);

	for(new i = 0; i < MEDRP_P_COUNT; i++)
		PlayerTextDrawHide(playerid, MedRpP[playerid][i]);

	pMedRpOpen[playerid] = false;
	return 1;
}

YCMD:medreport(playerid, params[], help)
{
	if(pMedRpOpen[playerid])
	{
		MedRp_Hide(playerid);
		ShowTDN(playerid, NOTIFICATION_INFO, "Surat laporan pemeriksaan ditutup.");
		return 1;
	}

	if(AccountData[playerid][pFaction] != FACTION_LSFD)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Paramedis HopePride!");

	if(help)
	{
		SendClientMessage(playerid, 0x37D6E8FF, "USAGE: /medreport [playerid] - membuat surat laporan pemeriksaan pasien.");
		SendClientMessage(playerid, 0x37D6E8FF, "Ketik /medreport tanpa parameter saat surat terbuka untuk menutupnya.");
		return 1;
	}

	static targetid;
	if(sscanf(params, "i", targetid))
		return SUM(playerid, "/medreport [playerid]");

	if(!IsPlayerConnected(targetid) || targetid == playerid)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pasien tersebut tidak valid!");

	if(!AccountData[targetid][pSpawned])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pasien tersebut belum spawn!");

	if(!IsPlayerNearPlayer(playerid, targetid, 3.0))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada dekat dengan pasien tersebut!");

	pMedRpTarget[playerid] = targetid;

	Dialog_Show(playerid, "MedRpCondition", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Medical Examination",
		"Stable\nNeeds Treatment\nCritical\nUnder Observation", "Pilih", "Batal");
	return 1;
}

Dialog:MedRpCondition(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Pembuatan surat dibatalkan!");

	if(!MedRp_ValidTarget(playerid)) return 1;

	strcopy(pMedRpCond[playerid], inputtext);

	Dialog_Show(playerid, "MedRpStatus", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Medical Examination",
		"Healthy\nMinor Injury\nInjured\nRequires Hospitalization", "Pilih", "Batal");
	return 1;
}

Dialog:MedRpStatus(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Pembuatan surat dibatalkan!");

	if(!MedRp_ValidTarget(playerid)) return 1;

	strcopy(pMedRpStatus[playerid], inputtext);

	Dialog_Show(playerid, "MedRpDiagnosis", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Diagnosis",
		"Masukkan hasil diagnosis / temuan pemeriksaan pasien:\n(Maksimal 110 karakter)", "Input", "Batal");
	return 1;
}

Dialog:MedRpDiagnosis(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Pembuatan surat dibatalkan!");

	if(!MedRp_ValidTarget(playerid)) return 1;

	if(isnull(inputtext) || strlen(inputtext) < 3)
	{
		Dialog_Show(playerid, "MedRpDiagnosis", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Diagnosis",
			"Error: Diagnosis tidak boleh kosong!\nMasukkan hasil diagnosis / temuan pemeriksaan pasien:", "Input", "Batal");
		return 1;
	}

	if(strlen(inputtext) > 110)
	{
		Dialog_Show(playerid, "MedRpDiagnosis", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Diagnosis",
			"Error: Diagnosis terlalu panjang (maksimal 110 karakter)!\nMasukkan kembali hasil diagnosis:", "Input", "Batal");
		return 1;
	}

	strcopy(pMedRpDiag[playerid], inputtext, 112);

	new info[256];
	format(info, sizeof(info), "Diagnosis: %s\n\nMasukkan tindakan / rekomendasi penanganan:\n(Maksimal 110 karakter)", pMedRpDiag[playerid]);
	Dialog_Show(playerid, "MedRpTreatmentInput", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Treatment", info, "Input", "Batal");
	return 1;
}

Dialog:MedRpTreatmentInput(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Pembuatan surat dibatalkan!");

	if(!MedRp_ValidTarget(playerid)) return 1;

	if(isnull(inputtext) || strlen(inputtext) < 3)
	{
		Dialog_Show(playerid, "MedRpTreatmentInput", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Treatment",
			"Error: Tindakan tidak boleh kosong!\nMasukkan tindakan / rekomendasi penanganan:", "Input", "Batal");
		return 1;
	}

	if(strlen(inputtext) > 110)
	{
		Dialog_Show(playerid, "MedRpTreatmentInput", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Treatment",
			"Error: Tindakan terlalu panjang (maksimal 110 karakter)!\nMasukkan kembali tindakan / rekomendasi:", "Input", "Batal");
		return 1;
	}

	strcopy(pMedRpTreat[playerid], inputtext, 112);

	new targetid = pMedRpTarget[playerid];
	MedRp_Build(playerid, targetid, pMedRpCond[playerid], pMedRpStatus[playerid], pMedRpDiag[playerid], pMedRpTreat[playerid]);

	MedRp_ShowTo(playerid, playerid);
	MedRp_ShowTo(targetid, playerid);

	PlayerPlaySound(playerid, 1057, 0.0, 0.0, 0.0);
	PlayerPlaySound(targetid, 1057, 0.0, 0.0, 0.0);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Surat laporan pemeriksaan berhasil dibuat.");
	ShowTDN(targetid, NOTIFICATION_INFO, "Anda menerima surat laporan pemeriksaan dari Paramedis HopePride.");

	SendClientMessage(playerid, 0x37D6E8FF, "Surat terbuka. Ketik /medreport untuk menutup surat.");
	SendClientMessage(targetid, 0x37D6E8FF, "Surat terbuka. Ketik /medreport untuk menutup surat.");
	return 1;
}
