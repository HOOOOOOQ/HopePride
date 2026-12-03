/* Surat tilang lalu lintas (Traffic Citation - LSPD) */

#define TKT_G_COUNT 50
#define TKT_P_COUNT 20

#define TKT_G_DIM         0
#define TKT_G_CARD_BORDER 1
#define TKT_G_CARD        2
#define TKT_G_ACCENT_TOP  3
#define TKT_G_ACCENT_BOT  4
#define TKT_G_HDR_DIV     5
#define TKT_G_LOGO_BG     6
#define TKT_G_LOGO        7
#define TKT_G_BRAND       8
#define TKT_G_BRAND_SUB   9
#define TKT_G_STATUS_DOT  10
#define TKT_G_STATUS_TXT  11
#define TKT_G_TITLE       12
#define TKT_G_SUBTITLE    13
#define TKT_G_SEC1        14
#define TKT_G_SEC1_TAG    15
#define TKT_G_LBL_NAME    16
#define TKT_G_LBL_ID      17
#define TKT_G_LBL_GENDER  18
#define TKT_G_LBL_AGE     19
#define TKT_G_LBL_VEHICLE 20
#define TKT_G_LBL_PLATE   21
#define TKT_G_LBL_LICENSE 22
#define TKT_G_LBL_LICSTAT 23
#define TKT_G_DIV1        24
#define TKT_G_SEC2        25
#define TKT_G_SEC2_TAG    26
#define TKT_G_LBL_VIOL    27
#define TKT_G_LBL_CODE    28
#define TKT_G_LBL_LOC     29
#define TKT_G_LBL_DTIME   30
#define TKT_G_DIV2        31
#define TKT_G_SEC3        32
#define TKT_G_SEC3_TAG    33
#define TKT_G_RCARD_BORD  34
#define TKT_G_RCARD       35
#define TKT_G_R_LBL_FINE  36
#define TKT_G_R_DIV1      37
#define TKT_G_R_LBL_STAT  38
#define TKT_G_R_DIV2      39
#define TKT_G_R_LBL_CITE  40
#define TKT_G_R_LBL_ISSUE 41
#define TKT_G_R_DIV3      42
#define TKT_G_R_LBL_OFF   43
#define TKT_G_R_LBL_BADGE 44
#define TKT_G_R_SIG_LINE  45
#define TKT_G_R_LBL_SIG   46
#define TKT_G_FTR_DIV     47
#define TKT_G_FTR         48
#define TKT_G_FTR_SCAN    49

#define TKT_P_NAME        0
#define TKT_P_ID          1
#define TKT_P_GENDER      2
#define TKT_P_AGE         3
#define TKT_P_VEHICLE     4
#define TKT_P_PLATE       5
#define TKT_P_LICENSE     6
#define TKT_P_LICSTAT     7
#define TKT_P_VIOLATION   8
#define TKT_P_CODE        9
#define TKT_P_LOCATION    10
#define TKT_P_DTIME       11
#define TKT_P_REASON1     12
#define TKT_P_REASON2     13
#define TKT_P_FINE        14
#define TKT_P_STATUS      15
#define TKT_P_CITE        16
#define TKT_P_ISSUE       17
#define TKT_P_OFFICER     18
#define TKT_P_BADGE       19

#define TKT_C_BLUE      0x3B9EFFFF
#define TKT_C_BLUE_SOFT 0x7DD3FCFF
#define TKT_C_RED       0xFF6474FF
#define TKT_C_GREEN     0x43D69BFF
#define TKT_C_YELLOW    0xF5BD58FF
#define TKT_C_TEXT      0xE9F0F8FF
#define TKT_C_MUTED     0x8291A5FF
#define TKT_C_DIM       0x526276FF
#define TKT_C_BORDER    0x233143FF
#define TKT_C_PANEL     0x101925FF
#define TKT_C_PANEL2    0x0B1520FF
#define TKT_C_CARD      0x0A101CFF

enum e_TrafficTicket
{
	ttValid,
	ttPaid,
	ttOffenderName[MAX_PLAYER_NAME + 1],
	ttOffenderID,
	ttOfficerName[MAX_PLAYER_NAME + 1],
	ttBadge,
	ttCitation[16],
	ttDateTime[24],
	ttIssueDate[12],
	ttVehicle[32],
	ttPlate[16],
	ttViolation[32],
	ttCode[12],
	ttFine,
	ttLocation[32],
	ttGender[12],
	ttAge,
	ttLicense[24],
	ttLicStatus[8],
	ttReasonL1[64],
	ttReasonL2[64]
};

new Text:TktG[TKT_G_COUNT];
new PlayerText:TktP[MAX_PLAYERS][TKT_P_COUNT];
new TrafficTicket[MAX_PLAYERS][e_TrafficTicket];

new bool:pTktOpen[MAX_PLAYERS];
new pTktView[MAX_PLAYERS];
new pTktTarget[MAX_PLAYERS];
new pTktFine[MAX_PLAYERS];
new pTktViolation[MAX_PLAYERS][32];
new pTktCode[MAX_PLAYERS][12];
new pTktReason[MAX_PLAYERS][112];
new pTktVehicle[MAX_PLAYERS][32];
new pTktPlate[MAX_PLAYERS][16];
new pTktLocation[MAX_PLAYERS][32];
new TktSerial;

#define TKT_ITEM_NAME  "Surat Tilang"
#define TKT_ITEM_MODEL 19873

new pTktCurrentID[MAX_PLAYERS];
new pTktListID[MAX_PLAYERS][30];
new pTktListCount[MAX_PLAYERS];

static const TktViolationNames[][] =
{
	"Speeding",
	"Illegal Parking",
	"Running Red Light",
	"Reckless Driving",
	"Driving Without License",
	"Hit and Run",
	"Other Violation"
};

static const TktViolationCodes[][] =
{
	"TRF-001",
	"TRF-002",
	"TRF-003",
	"TRF-004",
	"TRF-005",
	"TRF-006",
	"TRF-999"
};

static const TktViolationFines[] =
{
	5000,
	2500,
	3500,
	7500,
	6000,
	15000,
	5000
};

CreateTrafficTicketTD()
{
	TktG[TKT_G_DIM] = TextDrawCreate(0.000, 0.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_DIM], 640.000, 480.000);
	TextDrawAlignment(TktG[TKT_G_DIM], 1);
	TextDrawColor(TktG[TKT_G_DIM], 0x05080FEE);
	TextDrawSetShadow(TktG[TKT_G_DIM], 0);
	TextDrawSetOutline(TktG[TKT_G_DIM], 0);
	TextDrawBackgroundColor(TktG[TKT_G_DIM], 255);
	TextDrawFont(TktG[TKT_G_DIM], 4);
	TextDrawSetProportional(TktG[TKT_G_DIM], 1);

	TktG[TKT_G_CARD_BORDER] = TextDrawCreate(52.000, 36.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_CARD_BORDER], 536.000, 408.000);
	TextDrawAlignment(TktG[TKT_G_CARD_BORDER], 1);
	TextDrawColor(TktG[TKT_G_CARD_BORDER], 0x3B9EFF33);
	TextDrawSetShadow(TktG[TKT_G_CARD_BORDER], 0);
	TextDrawSetOutline(TktG[TKT_G_CARD_BORDER], 0);
	TextDrawBackgroundColor(TktG[TKT_G_CARD_BORDER], 255);
	TextDrawFont(TktG[TKT_G_CARD_BORDER], 4);
	TextDrawSetProportional(TktG[TKT_G_CARD_BORDER], 1);

	TktG[TKT_G_CARD] = TextDrawCreate(54.000, 38.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_CARD], 532.000, 404.000);
	TextDrawAlignment(TktG[TKT_G_CARD], 1);
	TextDrawColor(TktG[TKT_G_CARD], TKT_C_CARD);
	TextDrawSetShadow(TktG[TKT_G_CARD], 0);
	TextDrawSetOutline(TktG[TKT_G_CARD], 0);
	TextDrawBackgroundColor(TktG[TKT_G_CARD], 255);
	TextDrawFont(TktG[TKT_G_CARD], 4);
	TextDrawSetProportional(TktG[TKT_G_CARD], 1);

	TktG[TKT_G_ACCENT_TOP] = TextDrawCreate(54.000, 38.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_ACCENT_TOP], 532.000, 3.000);
	TextDrawAlignment(TktG[TKT_G_ACCENT_TOP], 1);
	TextDrawColor(TktG[TKT_G_ACCENT_TOP], TKT_C_BLUE);
	TextDrawSetShadow(TktG[TKT_G_ACCENT_TOP], 0);
	TextDrawSetOutline(TktG[TKT_G_ACCENT_TOP], 0);
	TextDrawBackgroundColor(TktG[TKT_G_ACCENT_TOP], 255);
	TextDrawFont(TktG[TKT_G_ACCENT_TOP], 4);
	TextDrawSetProportional(TktG[TKT_G_ACCENT_TOP], 1);

	TktG[TKT_G_ACCENT_BOT] = TextDrawCreate(54.000, 439.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_ACCENT_BOT], 532.000, 3.000);
	TextDrawAlignment(TktG[TKT_G_ACCENT_BOT], 1);
	TextDrawColor(TktG[TKT_G_ACCENT_BOT], 0x3B9EFFAA);
	TextDrawSetShadow(TktG[TKT_G_ACCENT_BOT], 0);
	TextDrawSetOutline(TktG[TKT_G_ACCENT_BOT], 0);
	TextDrawBackgroundColor(TktG[TKT_G_ACCENT_BOT], 255);
	TextDrawFont(TktG[TKT_G_ACCENT_BOT], 4);
	TextDrawSetProportional(TktG[TKT_G_ACCENT_BOT], 1);

	TktG[TKT_G_HDR_DIV] = TextDrawCreate(70.000, 94.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_HDR_DIV], 500.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_HDR_DIV], 1);
	TextDrawColor(TktG[TKT_G_HDR_DIV], TKT_C_BORDER);
	TextDrawSetShadow(TktG[TKT_G_HDR_DIV], 0);
	TextDrawSetOutline(TktG[TKT_G_HDR_DIV], 0);
	TextDrawBackgroundColor(TktG[TKT_G_HDR_DIV], 255);
	TextDrawFont(TktG[TKT_G_HDR_DIV], 4);
	TextDrawSetProportional(TktG[TKT_G_HDR_DIV], 1);

	TktG[TKT_G_LOGO_BG] = TextDrawCreate(70.000, 54.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_LOGO_BG], 34.000, 34.000);
	TextDrawAlignment(TktG[TKT_G_LOGO_BG], 1);
	TextDrawColor(TktG[TKT_G_LOGO_BG], 0x17335AFF);
	TextDrawSetShadow(TktG[TKT_G_LOGO_BG], 0);
	TextDrawSetOutline(TktG[TKT_G_LOGO_BG], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LOGO_BG], 255);
	TextDrawFont(TktG[TKT_G_LOGO_BG], 4);
	TextDrawSetProportional(TktG[TKT_G_LOGO_BG], 1);

	TktG[TKT_G_LOGO] = TextDrawCreate(87.000, 64.000, "LSPD");
	TextDrawLetterSize(TktG[TKT_G_LOGO], 0.130, 0.750);
	TextDrawAlignment(TktG[TKT_G_LOGO], 2);
	TextDrawColor(TktG[TKT_G_LOGO], TKT_C_BLUE_SOFT);
	TextDrawSetShadow(TktG[TKT_G_LOGO], 0);
	TextDrawSetOutline(TktG[TKT_G_LOGO], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LOGO], 255);
	TextDrawFont(TktG[TKT_G_LOGO], 2);
	TextDrawSetProportional(TktG[TKT_G_LOGO], 1);

	TktG[TKT_G_BRAND] = TextDrawCreate(112.000, 52.000, "LOS SANTOS POLICE DEPARTMENT");
	TextDrawLetterSize(TktG[TKT_G_BRAND], 0.200, 1.100);
	TextDrawAlignment(TktG[TKT_G_BRAND], 1);
	TextDrawColor(TktG[TKT_G_BRAND], TKT_C_TEXT);
	TextDrawSetShadow(TktG[TKT_G_BRAND], 0);
	TextDrawSetOutline(TktG[TKT_G_BRAND], 0);
	TextDrawBackgroundColor(TktG[TKT_G_BRAND], 255);
	TextDrawFont(TktG[TKT_G_BRAND], 2);
	TextDrawSetProportional(TktG[TKT_G_BRAND], 1);

	TktG[TKT_G_BRAND_SUB] = TextDrawCreate(112.000, 68.000, "TRAFFIC DIVISION  |  HOPEPRIDE ROLEPLAY");
	TextDrawLetterSize(TktG[TKT_G_BRAND_SUB], 0.085, 0.550);
	TextDrawAlignment(TktG[TKT_G_BRAND_SUB], 1);
	TextDrawColor(TktG[TKT_G_BRAND_SUB], TKT_C_BLUE);
	TextDrawSetShadow(TktG[TKT_G_BRAND_SUB], 0);
	TextDrawSetOutline(TktG[TKT_G_BRAND_SUB], 0);
	TextDrawBackgroundColor(TktG[TKT_G_BRAND_SUB], 255);
	TextDrawFont(TktG[TKT_G_BRAND_SUB], 1);
	TextDrawSetProportional(TktG[TKT_G_BRAND_SUB], 1);

	TktG[TKT_G_STATUS_DOT] = TextDrawCreate(526.000, 57.000, "LD_BEAT:chit");
	TextDrawTextSize(TktG[TKT_G_STATUS_DOT], 5.000, 5.000);
	TextDrawAlignment(TktG[TKT_G_STATUS_DOT], 1);
	TextDrawColor(TktG[TKT_G_STATUS_DOT], TKT_C_GREEN);
	TextDrawSetShadow(TktG[TKT_G_STATUS_DOT], 0);
	TextDrawSetOutline(TktG[TKT_G_STATUS_DOT], 0);
	TextDrawBackgroundColor(TktG[TKT_G_STATUS_DOT], 255);
	TextDrawFont(TktG[TKT_G_STATUS_DOT], 4);
	TextDrawSetProportional(TktG[TKT_G_STATUS_DOT], 1);

	TktG[TKT_G_STATUS_TXT] = TextDrawCreate(534.000, 55.000, "OFFICIAL COPY");
	TextDrawLetterSize(TktG[TKT_G_STATUS_TXT], 0.080, 0.550);
	TextDrawAlignment(TktG[TKT_G_STATUS_TXT], 1);
	TextDrawColor(TktG[TKT_G_STATUS_TXT], TKT_C_GREEN);
	TextDrawSetShadow(TktG[TKT_G_STATUS_TXT], 0);
	TextDrawSetOutline(TktG[TKT_G_STATUS_TXT], 0);
	TextDrawBackgroundColor(TktG[TKT_G_STATUS_TXT], 255);
	TextDrawFont(TktG[TKT_G_STATUS_TXT], 1);
	TextDrawSetProportional(TktG[TKT_G_STATUS_TXT], 1);

	TktG[TKT_G_TITLE] = TextDrawCreate(70.000, 99.000, "TRAFFIC CITATION");
	TextDrawLetterSize(TktG[TKT_G_TITLE], 0.420, 1.750);
	TextDrawAlignment(TktG[TKT_G_TITLE], 1);
	TextDrawColor(TktG[TKT_G_TITLE], TKT_C_TEXT);
	TextDrawSetShadow(TktG[TKT_G_TITLE], 0);
	TextDrawSetOutline(TktG[TKT_G_TITLE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_TITLE], 255);
	TextDrawFont(TktG[TKT_G_TITLE], 2);
	TextDrawSetProportional(TktG[TKT_G_TITLE], 1);

	TktG[TKT_G_SUBTITLE] = TextDrawCreate(70.000, 122.000, "Notice of Traffic Violation  |  San Andreas Vehicle Code");
	TextDrawLetterSize(TktG[TKT_G_SUBTITLE], 0.085, 0.550);
	TextDrawAlignment(TktG[TKT_G_SUBTITLE], 1);
	TextDrawColor(TktG[TKT_G_SUBTITLE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_SUBTITLE], 0);
	TextDrawSetOutline(TktG[TKT_G_SUBTITLE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_SUBTITLE], 255);
	TextDrawFont(TktG[TKT_G_SUBTITLE], 1);
	TextDrawSetProportional(TktG[TKT_G_SUBTITLE], 1);

	TktG[TKT_G_SEC1] = TextDrawCreate(70.000, 140.000, "01 / VIOLATOR INFORMATION");
	TextDrawLetterSize(TktG[TKT_G_SEC1], 0.100, 0.650);
	TextDrawAlignment(TktG[TKT_G_SEC1], 1);
	TextDrawColor(TktG[TKT_G_SEC1], TKT_C_BLUE);
	TextDrawSetShadow(TktG[TKT_G_SEC1], 0);
	TextDrawSetOutline(TktG[TKT_G_SEC1], 0);
	TextDrawBackgroundColor(TktG[TKT_G_SEC1], 255);
	TextDrawFont(TktG[TKT_G_SEC1], 1);
	TextDrawSetProportional(TktG[TKT_G_SEC1], 1);

	TktG[TKT_G_SEC1_TAG] = TextDrawCreate(366.000, 140.000, "IDENTIFICATION");
	TextDrawLetterSize(TktG[TKT_G_SEC1_TAG], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_SEC1_TAG], 3);
	TextDrawColor(TktG[TKT_G_SEC1_TAG], TKT_C_DIM);
	TextDrawSetShadow(TktG[TKT_G_SEC1_TAG], 0);
	TextDrawSetOutline(TktG[TKT_G_SEC1_TAG], 0);
	TextDrawBackgroundColor(TktG[TKT_G_SEC1_TAG], 255);
	TextDrawFont(TktG[TKT_G_SEC1_TAG], 1);
	TextDrawSetProportional(TktG[TKT_G_SEC1_TAG], 1);

	TktG[TKT_G_LBL_NAME] = TextDrawCreate(70.000, 152.000, "FULL NAME");
	TextDrawLetterSize(TktG[TKT_G_LBL_NAME], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_NAME], 1);
	TextDrawColor(TktG[TKT_G_LBL_NAME], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_NAME], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_NAME], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_NAME], 255);
	TextDrawFont(TktG[TKT_G_LBL_NAME], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_NAME], 1);

	TktG[TKT_G_LBL_ID] = TextDrawCreate(232.000, 152.000, "ID CARD");
	TextDrawLetterSize(TktG[TKT_G_LBL_ID], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_ID], 1);
	TextDrawColor(TktG[TKT_G_LBL_ID], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_ID], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_ID], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_ID], 255);
	TextDrawFont(TktG[TKT_G_LBL_ID], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_ID], 1);

	TktG[TKT_G_LBL_GENDER] = TextDrawCreate(70.000, 176.000, "GENDER");
	TextDrawLetterSize(TktG[TKT_G_LBL_GENDER], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_GENDER], 1);
	TextDrawColor(TktG[TKT_G_LBL_GENDER], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_GENDER], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_GENDER], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_GENDER], 255);
	TextDrawFont(TktG[TKT_G_LBL_GENDER], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_GENDER], 1);

	TktG[TKT_G_LBL_AGE] = TextDrawCreate(232.000, 176.000, "AGE");
	TextDrawLetterSize(TktG[TKT_G_LBL_AGE], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_AGE], 1);
	TextDrawColor(TktG[TKT_G_LBL_AGE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_AGE], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_AGE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_AGE], 255);
	TextDrawFont(TktG[TKT_G_LBL_AGE], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_AGE], 1);

	TktG[TKT_G_LBL_VEHICLE] = TextDrawCreate(70.000, 200.000, "VEHICLE");
	TextDrawLetterSize(TktG[TKT_G_LBL_VEHICLE], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_VEHICLE], 1);
	TextDrawColor(TktG[TKT_G_LBL_VEHICLE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_VEHICLE], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_VEHICLE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_VEHICLE], 255);
	TextDrawFont(TktG[TKT_G_LBL_VEHICLE], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_VEHICLE], 1);

	TktG[TKT_G_LBL_PLATE] = TextDrawCreate(232.000, 200.000, "PLATE NUMBER");
	TextDrawLetterSize(TktG[TKT_G_LBL_PLATE], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_PLATE], 1);
	TextDrawColor(TktG[TKT_G_LBL_PLATE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_PLATE], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_PLATE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_PLATE], 255);
	TextDrawFont(TktG[TKT_G_LBL_PLATE], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_PLATE], 1);

	TktG[TKT_G_LBL_LICENSE] = TextDrawCreate(70.000, 224.000, "DRIVER LICENSE");
	TextDrawLetterSize(TktG[TKT_G_LBL_LICENSE], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_LICENSE], 1);
	TextDrawColor(TktG[TKT_G_LBL_LICENSE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_LICENSE], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_LICENSE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_LICENSE], 255);
	TextDrawFont(TktG[TKT_G_LBL_LICENSE], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_LICENSE], 1);

	TktG[TKT_G_LBL_LICSTAT] = TextDrawCreate(232.000, 224.000, "LICENSE STATUS");
	TextDrawLetterSize(TktG[TKT_G_LBL_LICSTAT], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_LICSTAT], 1);
	TextDrawColor(TktG[TKT_G_LBL_LICSTAT], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_LICSTAT], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_LICSTAT], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_LICSTAT], 255);
	TextDrawFont(TktG[TKT_G_LBL_LICSTAT], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_LICSTAT], 1);

	TktG[TKT_G_DIV1] = TextDrawCreate(70.000, 246.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_DIV1], 296.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_DIV1], 1);
	TextDrawColor(TktG[TKT_G_DIV1], 0x1E293BFF);
	TextDrawSetShadow(TktG[TKT_G_DIV1], 0);
	TextDrawSetOutline(TktG[TKT_G_DIV1], 0);
	TextDrawBackgroundColor(TktG[TKT_G_DIV1], 255);
	TextDrawFont(TktG[TKT_G_DIV1], 4);
	TextDrawSetProportional(TktG[TKT_G_DIV1], 1);

	TktG[TKT_G_SEC2] = TextDrawCreate(70.000, 252.000, "02 / VIOLATION DETAILS");
	TextDrawLetterSize(TktG[TKT_G_SEC2], 0.100, 0.650);
	TextDrawAlignment(TktG[TKT_G_SEC2], 1);
	TextDrawColor(TktG[TKT_G_SEC2], TKT_C_BLUE);
	TextDrawSetShadow(TktG[TKT_G_SEC2], 0);
	TextDrawSetOutline(TktG[TKT_G_SEC2], 0);
	TextDrawBackgroundColor(TktG[TKT_G_SEC2], 255);
	TextDrawFont(TktG[TKT_G_SEC2], 1);
	TextDrawSetProportional(TktG[TKT_G_SEC2], 1);

	TktG[TKT_G_SEC2_TAG] = TextDrawCreate(366.000, 252.000, "INFRACTION");
	TextDrawLetterSize(TktG[TKT_G_SEC2_TAG], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_SEC2_TAG], 3);
	TextDrawColor(TktG[TKT_G_SEC2_TAG], TKT_C_DIM);
	TextDrawSetShadow(TktG[TKT_G_SEC2_TAG], 0);
	TextDrawSetOutline(TktG[TKT_G_SEC2_TAG], 0);
	TextDrawBackgroundColor(TktG[TKT_G_SEC2_TAG], 255);
	TextDrawFont(TktG[TKT_G_SEC2_TAG], 1);
	TextDrawSetProportional(TktG[TKT_G_SEC2_TAG], 1);

	TktG[TKT_G_LBL_VIOL] = TextDrawCreate(70.000, 266.000, "VIOLATION");
	TextDrawLetterSize(TktG[TKT_G_LBL_VIOL], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_VIOL], 1);
	TextDrawColor(TktG[TKT_G_LBL_VIOL], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_VIOL], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_VIOL], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_VIOL], 255);
	TextDrawFont(TktG[TKT_G_LBL_VIOL], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_VIOL], 1);

	TktG[TKT_G_LBL_CODE] = TextDrawCreate(232.000, 266.000, "CODE");
	TextDrawLetterSize(TktG[TKT_G_LBL_CODE], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_CODE], 1);
	TextDrawColor(TktG[TKT_G_LBL_CODE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_CODE], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_CODE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_CODE], 255);
	TextDrawFont(TktG[TKT_G_LBL_CODE], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_CODE], 1);

	TktG[TKT_G_LBL_LOC] = TextDrawCreate(70.000, 290.000, "LOCATION");
	TextDrawLetterSize(TktG[TKT_G_LBL_LOC], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_LOC], 1);
	TextDrawColor(TktG[TKT_G_LBL_LOC], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_LOC], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_LOC], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_LOC], 255);
	TextDrawFont(TktG[TKT_G_LBL_LOC], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_LOC], 1);

	TktG[TKT_G_LBL_DTIME] = TextDrawCreate(232.000, 290.000, "DATE & TIME");
	TextDrawLetterSize(TktG[TKT_G_LBL_DTIME], 0.070, 0.450);
	TextDrawAlignment(TktG[TKT_G_LBL_DTIME], 1);
	TextDrawColor(TktG[TKT_G_LBL_DTIME], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_LBL_DTIME], 0);
	TextDrawSetOutline(TktG[TKT_G_LBL_DTIME], 0);
	TextDrawBackgroundColor(TktG[TKT_G_LBL_DTIME], 255);
	TextDrawFont(TktG[TKT_G_LBL_DTIME], 1);
	TextDrawSetProportional(TktG[TKT_G_LBL_DTIME], 1);

	TktG[TKT_G_DIV2] = TextDrawCreate(70.000, 316.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_DIV2], 296.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_DIV2], 1);
	TextDrawColor(TktG[TKT_G_DIV2], 0x1E293BFF);
	TextDrawSetShadow(TktG[TKT_G_DIV2], 0);
	TextDrawSetOutline(TktG[TKT_G_DIV2], 0);
	TextDrawBackgroundColor(TktG[TKT_G_DIV2], 255);
	TextDrawFont(TktG[TKT_G_DIV2], 4);
	TextDrawSetProportional(TktG[TKT_G_DIV2], 1);

	TktG[TKT_G_SEC3] = TextDrawCreate(70.000, 322.000, "03 / OFFICER NOTES");
	TextDrawLetterSize(TktG[TKT_G_SEC3], 0.100, 0.650);
	TextDrawAlignment(TktG[TKT_G_SEC3], 1);
	TextDrawColor(TktG[TKT_G_SEC3], TKT_C_BLUE);
	TextDrawSetShadow(TktG[TKT_G_SEC3], 0);
	TextDrawSetOutline(TktG[TKT_G_SEC3], 0);
	TextDrawBackgroundColor(TktG[TKT_G_SEC3], 255);
	TextDrawFont(TktG[TKT_G_SEC3], 1);
	TextDrawSetProportional(TktG[TKT_G_SEC3], 1);

	TktG[TKT_G_SEC3_TAG] = TextDrawCreate(366.000, 322.000, "REASON FOR CITATION");
	TextDrawLetterSize(TktG[TKT_G_SEC3_TAG], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_SEC3_TAG], 3);
	TextDrawColor(TktG[TKT_G_SEC3_TAG], TKT_C_DIM);
	TextDrawSetShadow(TktG[TKT_G_SEC3_TAG], 0);
	TextDrawSetOutline(TktG[TKT_G_SEC3_TAG], 0);
	TextDrawBackgroundColor(TktG[TKT_G_SEC3_TAG], 255);
	TextDrawFont(TktG[TKT_G_SEC3_TAG], 1);
	TextDrawSetProportional(TktG[TKT_G_SEC3_TAG], 1);

	TktG[TKT_G_RCARD_BORD] = TextDrawCreate(384.000, 140.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_RCARD_BORD], 188.000, 280.000);
	TextDrawAlignment(TktG[TKT_G_RCARD_BORD], 1);
	TextDrawColor(TktG[TKT_G_RCARD_BORD], TKT_C_BORDER);
	TextDrawSetShadow(TktG[TKT_G_RCARD_BORD], 0);
	TextDrawSetOutline(TktG[TKT_G_RCARD_BORD], 0);
	TextDrawBackgroundColor(TktG[TKT_G_RCARD_BORD], 255);
	TextDrawFont(TktG[TKT_G_RCARD_BORD], 4);
	TextDrawSetProportional(TktG[TKT_G_RCARD_BORD], 1);

	TktG[TKT_G_RCARD] = TextDrawCreate(386.000, 142.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_RCARD], 184.000, 276.000);
	TextDrawAlignment(TktG[TKT_G_RCARD], 1);
	TextDrawColor(TktG[TKT_G_RCARD], TKT_C_PANEL);
	TextDrawSetShadow(TktG[TKT_G_RCARD], 0);
	TextDrawSetOutline(TktG[TKT_G_RCARD], 0);
	TextDrawBackgroundColor(TktG[TKT_G_RCARD], 255);
	TextDrawFont(TktG[TKT_G_RCARD], 4);
	TextDrawSetProportional(TktG[TKT_G_RCARD], 1);

	TktG[TKT_G_R_LBL_FINE] = TextDrawCreate(396.000, 150.000, "FINE AMOUNT");
	TextDrawLetterSize(TktG[TKT_G_R_LBL_FINE], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_R_LBL_FINE], 1);
	TextDrawColor(TktG[TKT_G_R_LBL_FINE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_R_LBL_FINE], 0);
	TextDrawSetOutline(TktG[TKT_G_R_LBL_FINE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_LBL_FINE], 255);
	TextDrawFont(TktG[TKT_G_R_LBL_FINE], 1);
	TextDrawSetProportional(TktG[TKT_G_R_LBL_FINE], 1);

	TktG[TKT_G_R_DIV1] = TextDrawCreate(396.000, 196.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_R_DIV1], 164.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_R_DIV1], 1);
	TextDrawColor(TktG[TKT_G_R_DIV1], 0x1E293BFF);
	TextDrawSetShadow(TktG[TKT_G_R_DIV1], 0);
	TextDrawSetOutline(TktG[TKT_G_R_DIV1], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_DIV1], 255);
	TextDrawFont(TktG[TKT_G_R_DIV1], 4);
	TextDrawSetProportional(TktG[TKT_G_R_DIV1], 1);

	TktG[TKT_G_R_LBL_STAT] = TextDrawCreate(396.000, 202.000, "PAYMENT STATUS");
	TextDrawLetterSize(TktG[TKT_G_R_LBL_STAT], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_R_LBL_STAT], 1);
	TextDrawColor(TktG[TKT_G_R_LBL_STAT], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_R_LBL_STAT], 0);
	TextDrawSetOutline(TktG[TKT_G_R_LBL_STAT], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_LBL_STAT], 255);
	TextDrawFont(TktG[TKT_G_R_LBL_STAT], 1);
	TextDrawSetProportional(TktG[TKT_G_R_LBL_STAT], 1);

	TktG[TKT_G_R_DIV2] = TextDrawCreate(396.000, 230.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_R_DIV2], 164.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_R_DIV2], 1);
	TextDrawColor(TktG[TKT_G_R_DIV2], 0x1E293BFF);
	TextDrawSetShadow(TktG[TKT_G_R_DIV2], 0);
	TextDrawSetOutline(TktG[TKT_G_R_DIV2], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_DIV2], 255);
	TextDrawFont(TktG[TKT_G_R_DIV2], 4);
	TextDrawSetProportional(TktG[TKT_G_R_DIV2], 1);

	TktG[TKT_G_R_LBL_CITE] = TextDrawCreate(396.000, 236.000, "CITATION NO.");
	TextDrawLetterSize(TktG[TKT_G_R_LBL_CITE], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_R_LBL_CITE], 1);
	TextDrawColor(TktG[TKT_G_R_LBL_CITE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_R_LBL_CITE], 0);
	TextDrawSetOutline(TktG[TKT_G_R_LBL_CITE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_LBL_CITE], 255);
	TextDrawFont(TktG[TKT_G_R_LBL_CITE], 1);
	TextDrawSetProportional(TktG[TKT_G_R_LBL_CITE], 1);

	TktG[TKT_G_R_LBL_ISSUE] = TextDrawCreate(396.000, 258.000, "ISSUED ON");
	TextDrawLetterSize(TktG[TKT_G_R_LBL_ISSUE], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_R_LBL_ISSUE], 1);
	TextDrawColor(TktG[TKT_G_R_LBL_ISSUE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_R_LBL_ISSUE], 0);
	TextDrawSetOutline(TktG[TKT_G_R_LBL_ISSUE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_LBL_ISSUE], 255);
	TextDrawFont(TktG[TKT_G_R_LBL_ISSUE], 1);
	TextDrawSetProportional(TktG[TKT_G_R_LBL_ISSUE], 1);

	TktG[TKT_G_R_DIV3] = TextDrawCreate(396.000, 284.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_R_DIV3], 164.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_R_DIV3], 1);
	TextDrawColor(TktG[TKT_G_R_DIV3], 0x1E293BFF);
	TextDrawSetShadow(TktG[TKT_G_R_DIV3], 0);
	TextDrawSetOutline(TktG[TKT_G_R_DIV3], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_DIV3], 255);
	TextDrawFont(TktG[TKT_G_R_DIV3], 4);
	TextDrawSetProportional(TktG[TKT_G_R_DIV3], 1);

	TktG[TKT_G_R_LBL_OFF] = TextDrawCreate(396.000, 290.000, "ISSUING OFFICER");
	TextDrawLetterSize(TktG[TKT_G_R_LBL_OFF], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_R_LBL_OFF], 1);
	TextDrawColor(TktG[TKT_G_R_LBL_OFF], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_R_LBL_OFF], 0);
	TextDrawSetOutline(TktG[TKT_G_R_LBL_OFF], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_LBL_OFF], 255);
	TextDrawFont(TktG[TKT_G_R_LBL_OFF], 1);
	TextDrawSetProportional(TktG[TKT_G_R_LBL_OFF], 1);

	TktG[TKT_G_R_LBL_BADGE] = TextDrawCreate(396.000, 314.000, "BADGE NUMBER");
	TextDrawLetterSize(TktG[TKT_G_R_LBL_BADGE], 0.075, 0.500);
	TextDrawAlignment(TktG[TKT_G_R_LBL_BADGE], 1);
	TextDrawColor(TktG[TKT_G_R_LBL_BADGE], TKT_C_MUTED);
	TextDrawSetShadow(TktG[TKT_G_R_LBL_BADGE], 0);
	TextDrawSetOutline(TktG[TKT_G_R_LBL_BADGE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_LBL_BADGE], 255);
	TextDrawFont(TktG[TKT_G_R_LBL_BADGE], 1);
	TextDrawSetProportional(TktG[TKT_G_R_LBL_BADGE], 1);

	TktG[TKT_G_R_SIG_LINE] = TextDrawCreate(396.000, 348.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_R_SIG_LINE], 164.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_R_SIG_LINE], 1);
	TextDrawColor(TktG[TKT_G_R_SIG_LINE], TKT_C_BORDER);
	TextDrawSetShadow(TktG[TKT_G_R_SIG_LINE], 0);
	TextDrawSetOutline(TktG[TKT_G_R_SIG_LINE], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_SIG_LINE], 255);
	TextDrawFont(TktG[TKT_G_R_SIG_LINE], 4);
	TextDrawSetProportional(TktG[TKT_G_R_SIG_LINE], 1);

	TktG[TKT_G_R_LBL_SIG] = TextDrawCreate(396.000, 352.000, "AUTHORIZED SIGNATURE");
	TextDrawLetterSize(TktG[TKT_G_R_LBL_SIG], 0.065, 0.400);
	TextDrawAlignment(TktG[TKT_G_R_LBL_SIG], 1);
	TextDrawColor(TktG[TKT_G_R_LBL_SIG], TKT_C_DIM);
	TextDrawSetShadow(TktG[TKT_G_R_LBL_SIG], 0);
	TextDrawSetOutline(TktG[TKT_G_R_LBL_SIG], 0);
	TextDrawBackgroundColor(TktG[TKT_G_R_LBL_SIG], 255);
	TextDrawFont(TktG[TKT_G_R_LBL_SIG], 1);
	TextDrawSetProportional(TktG[TKT_G_R_LBL_SIG], 1);

	TktG[TKT_G_FTR_DIV] = TextDrawCreate(70.000, 424.000, "LD_SPAC:white");
	TextDrawTextSize(TktG[TKT_G_FTR_DIV], 500.000, 1.000);
	TextDrawAlignment(TktG[TKT_G_FTR_DIV], 1);
	TextDrawColor(TktG[TKT_G_FTR_DIV], TKT_C_BORDER);
	TextDrawSetShadow(TktG[TKT_G_FTR_DIV], 0);
	TextDrawSetOutline(TktG[TKT_G_FTR_DIV], 0);
	TextDrawBackgroundColor(TktG[TKT_G_FTR_DIV], 255);
	TextDrawFont(TktG[TKT_G_FTR_DIV], 4);
	TextDrawSetProportional(TktG[TKT_G_FTR_DIV], 1);

	TktG[TKT_G_FTR] = TextDrawCreate(70.000, 428.000, "LOS SANTOS POLICE DEPARTMENT  |  TRAFFIC DIVISION");
	TextDrawLetterSize(TktG[TKT_G_FTR], 0.065, 0.400);
	TextDrawAlignment(TktG[TKT_G_FTR], 1);
	TextDrawColor(TktG[TKT_G_FTR], TKT_C_DIM);
	TextDrawSetShadow(TktG[TKT_G_FTR], 0);
	TextDrawSetOutline(TktG[TKT_G_FTR], 0);
	TextDrawBackgroundColor(TktG[TKT_G_FTR], 255);
	TextDrawFont(TktG[TKT_G_FTR], 1);
	TextDrawSetProportional(TktG[TKT_G_FTR], 1);

	TktG[TKT_G_FTR_SCAN] = TextDrawCreate(570.000, 428.000, "LSPD TRAFFIC SYSTEM V1.0");
	TextDrawLetterSize(TktG[TKT_G_FTR_SCAN], 0.065, 0.400);
	TextDrawAlignment(TktG[TKT_G_FTR_SCAN], 3);
	TextDrawColor(TktG[TKT_G_FTR_SCAN], TKT_C_DIM);
	TextDrawSetShadow(TktG[TKT_G_FTR_SCAN], 0);
	TextDrawSetOutline(TktG[TKT_G_FTR_SCAN], 0);
	TextDrawBackgroundColor(TktG[TKT_G_FTR_SCAN], 255);
	TextDrawFont(TktG[TKT_G_FTR_SCAN], 1);
	TextDrawSetProportional(TktG[TKT_G_FTR_SCAN], 1);
}

CreateTrafficTicketPTD(playerid)
{
	pTktOpen[playerid] = false;
	pTktView[playerid] = INVALID_PLAYER_ID;
	pTktTarget[playerid] = INVALID_PLAYER_ID;
	pTktFine[playerid] = 0;
	pTktReason[playerid][0] = EOS;
	pTktCurrentID[playerid] = 0;
	pTktListCount[playerid] = 0;

	TrafficTicket[playerid][ttValid] = 0;
	TrafficTicket[playerid][ttPaid] = 0;

	TktP[playerid][TKT_P_NAME] = CreatePlayerTextDraw(playerid, 70.000, 157.000, "Nama Pelanggar");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_NAME], 0.130, 0.800);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_NAME], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_NAME], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_NAME], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_NAME], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_NAME], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_NAME], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_NAME], 1);

	TktP[playerid][TKT_P_ID] = CreatePlayerTextDraw(playerid, 232.000, 157.000, "#0");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_ID], 0.120, 0.700);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_ID], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_ID], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_ID], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_ID], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_ID], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_ID], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_ID], 1);

	TktP[playerid][TKT_P_GENDER] = CreatePlayerTextDraw(playerid, 70.000, 181.000, "-");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_GENDER], 0.120, 0.700);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_GENDER], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_GENDER], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_GENDER], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_GENDER], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_GENDER], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_GENDER], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_GENDER], 1);

	TktP[playerid][TKT_P_AGE] = CreatePlayerTextDraw(playerid, 232.000, 181.000, "-");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_AGE], 0.120, 0.700);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_AGE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_AGE], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_AGE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_AGE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_AGE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_AGE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_AGE], 1);

	TktP[playerid][TKT_P_VEHICLE] = CreatePlayerTextDraw(playerid, 70.000, 205.000, "-");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_VEHICLE], 0.120, 0.700);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_VEHICLE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_VEHICLE], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_VEHICLE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_VEHICLE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_VEHICLE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_VEHICLE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_VEHICLE], 1);

	TktP[playerid][TKT_P_PLATE] = CreatePlayerTextDraw(playerid, 232.000, 205.000, "-");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_PLATE], 0.120, 0.700);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_PLATE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_PLATE], TKT_C_BLUE_SOFT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_PLATE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_PLATE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_PLATE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_PLATE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_PLATE], 1);

	TktP[playerid][TKT_P_LICENSE] = CreatePlayerTextDraw(playerid, 70.000, 229.000, "NONE");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_LICENSE], 0.110, 0.650);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_LICENSE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_LICENSE], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_LICENSE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_LICENSE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_LICENSE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_LICENSE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_LICENSE], 1);

	TktP[playerid][TKT_P_LICSTAT] = CreatePlayerTextDraw(playerid, 232.000, 229.000, "NONE");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_LICSTAT], 0.110, 0.650);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_LICSTAT], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_LICSTAT], TKT_C_RED);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_LICSTAT], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_LICSTAT], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_LICSTAT], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_LICSTAT], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_LICSTAT], 1);

	TktP[playerid][TKT_P_VIOLATION] = CreatePlayerTextDraw(playerid, 70.000, 271.000, "Speeding");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_VIOLATION], 0.130, 0.800);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_VIOLATION], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_VIOLATION], TKT_C_YELLOW);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_VIOLATION], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_VIOLATION], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_VIOLATION], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_VIOLATION], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_VIOLATION], 1);

	TktP[playerid][TKT_P_CODE] = CreatePlayerTextDraw(playerid, 232.000, 271.000, "TRF-001");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_CODE], 0.110, 0.650);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_CODE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_CODE], TKT_C_BLUE);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_CODE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_CODE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_CODE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_CODE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_CODE], 1);

	TktP[playerid][TKT_P_LOCATION] = CreatePlayerTextDraw(playerid, 70.000, 295.000, "Los Santos");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_LOCATION], 0.100, 0.600);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_LOCATION], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_LOCATION], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_LOCATION], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_LOCATION], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_LOCATION], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_LOCATION], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_LOCATION], 1);

	TktP[playerid][TKT_P_DTIME] = CreatePlayerTextDraw(playerid, 232.000, 295.000, "01/01/2026 00:00:00");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_DTIME], 0.090, 0.550);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_DTIME], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_DTIME], TKT_C_MUTED);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_DTIME], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_DTIME], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_DTIME], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_DTIME], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_DTIME], 1);

	TktP[playerid][TKT_P_REASON1] = CreatePlayerTextDraw(playerid, 70.000, 334.000, "-");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_REASON1], 0.100, 0.650);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_REASON1], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_REASON1], 0xCBD5E1FF);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_REASON1], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_REASON1], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_REASON1], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_REASON1], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_REASON1], 1);

	TktP[playerid][TKT_P_REASON2] = CreatePlayerTextDraw(playerid, 70.000, 345.000, "");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_REASON2], 0.100, 0.650);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_REASON2], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_REASON2], 0xCBD5E1FF);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_REASON2], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_REASON2], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_REASON2], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_REASON2], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_REASON2], 1);

	TktP[playerid][TKT_P_FINE] = CreatePlayerTextDraw(playerid, 396.000, 162.000, "$5,000");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_FINE], 0.620, 2.400);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_FINE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_FINE], TKT_C_RED);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_FINE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_FINE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_FINE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_FINE], 2);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_FINE], 1);

	TktP[playerid][TKT_P_STATUS] = CreatePlayerTextDraw(playerid, 396.000, 212.000, "UNPAID");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_STATUS], 0.200, 1.000);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_STATUS], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_STATUS], TKT_C_YELLOW);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_STATUS], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_STATUS], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_STATUS], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_STATUS], 2);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_STATUS], 1);

	TktP[playerid][TKT_P_CITE] = CreatePlayerTextDraw(playerid, 396.000, 244.000, "LS-2026-00001");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_CITE], 0.100, 0.650);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_CITE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_CITE], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_CITE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_CITE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_CITE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_CITE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_CITE], 1);

	TktP[playerid][TKT_P_ISSUE] = CreatePlayerTextDraw(playerid, 396.000, 266.000, "01/01/2026");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_ISSUE], 0.085, 0.550);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_ISSUE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_ISSUE], TKT_C_MUTED);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_ISSUE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_ISSUE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_ISSUE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_ISSUE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_ISSUE], 1);

	TktP[playerid][TKT_P_OFFICER] = CreatePlayerTextDraw(playerid, 396.000, 298.000, "Nama Petugas");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_OFFICER], 0.150, 0.900);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_OFFICER], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_OFFICER], TKT_C_TEXT);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_OFFICER], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_OFFICER], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_OFFICER], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_OFFICER], 2);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_OFFICER], 1);

	TktP[playerid][TKT_P_BADGE] = CreatePlayerTextDraw(playerid, 396.000, 322.000, "LSPD-000");
	PlayerTextDrawLetterSize(playerid, TktP[playerid][TKT_P_BADGE], 0.100, 0.650);
	PlayerTextDrawAlignment(playerid, TktP[playerid][TKT_P_BADGE], 1);
	PlayerTextDrawColor(playerid, TktP[playerid][TKT_P_BADGE], TKT_C_MUTED);
	PlayerTextDrawSetShadow(playerid, TktP[playerid][TKT_P_BADGE], 0);
	PlayerTextDrawSetOutline(playerid, TktP[playerid][TKT_P_BADGE], 0);
	PlayerTextDrawBackgroundColor(playerid, TktP[playerid][TKT_P_BADGE], 255);
	PlayerTextDrawFont(playerid, TktP[playerid][TKT_P_BADGE], 1);
	PlayerTextDrawSetProportional(playerid, TktP[playerid][TKT_P_BADGE], 1);
}

Tkt_GetAge(playerid)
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

Tkt_LicenseText(playerid, dest[], size)
{
	dest[0] = EOS;

	if(AccountData[playerid][pGVL1Lic]) strcat(dest, "GVL-1", size);
	if(AccountData[playerid][pGVL2Lic])
	{
		if(dest[0] != EOS) strcat(dest, ", ", size);
		strcat(dest, "GVL-2", size);
	}
	if(AccountData[playerid][pMBLic])
	{
		if(dest[0] != EOS) strcat(dest, ", ", size);
		strcat(dest, "MOTOR", size);
	}

	if(dest[0] == EOS)
	{
		strcopy(dest, "NONE", size);
		return 0;
	}
	return 1;
}

Tkt_Wrap(const source[], line1[], line2[], cut)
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

Tkt_ValidTarget(playerid)
{
	new targetid = pTktTarget[playerid];

	if(!IsPlayerConnected(targetid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pelanggar tersebut sudah tidak terkoneksi!");
		return 0;
	}

	if(!AccountData[targetid][pSpawned])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pelanggar tersebut belum spawn!");
		return 0;
	}

	if(!IsPlayerNearPlayer(playerid, targetid, 4.0))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah tidak dekat dengan pelanggar tersebut!");
		return 0;
	}
	return 1;
}

Tkt_CaptureVehicle(sourceid, storeid)
{
	new vehid = INVALID_VEHICLE_ID;

	if(IsPlayerInAnyVehicle(sourceid))
		vehid = GetPlayerVehicleID(sourceid);
	else
		vehid = GetNearestVehicleToPlayer(sourceid, 6.0, false);

	pTktVehicle[storeid][0] = EOS;
	pTktPlate[storeid][0] = EOS;

	if(vehid == INVALID_VEHICLE_ID || !IsValidVehicle(vehid))
	{
		strcopy(pTktVehicle[storeid], "Tidak Ada", 32);
		strcopy(pTktPlate[storeid], "-", 16);
		return 0;
	}

	strcopy(pTktVehicle[storeid], GetVehicleModelName(GetVehicleModel(vehid)), 32);
	strcopy(pTktPlate[storeid], "Tidak Diketahui", 16);

	foreach(new i : PvtVehicles)
	{
		if(PlayerVehicle[i][pVehPhysic] == vehid)
		{
			strcopy(pTktPlate[storeid], PlayerVehicle[i][pVehPlate], 16);
			break;
		}
	}
	return 1;
}

Tkt_Build(officerid, targetid)
{
	new r = targetid;

	TrafficTicket[r][ttValid] = 1;
	TrafficTicket[r][ttPaid] = 0;

	strcopy(TrafficTicket[r][ttOffenderName], GetPlayerRoleplayName(targetid));
	TrafficTicket[r][ttOffenderID] = AccountData[targetid][pID];
	strcopy(TrafficTicket[r][ttOfficerName], GetPlayerRoleplayName(officerid));
	TrafficTicket[r][ttBadge] = AccountData[officerid][pBadge];
	strcopy(TrafficTicket[r][ttDateTime], GetSimpleTime());
	strcopy(TrafficTicket[r][ttIssueDate], GetSimpleDate());
	strcopy(TrafficTicket[r][ttVehicle], pTktVehicle[officerid]);
	strcopy(TrafficTicket[r][ttPlate], pTktPlate[officerid]);
	strcopy(TrafficTicket[r][ttViolation], pTktViolation[officerid]);
	strcopy(TrafficTicket[r][ttCode], pTktCode[officerid]);
	TrafficTicket[r][ttFine] = pTktFine[officerid];
	strcopy(TrafficTicket[r][ttLocation], pTktLocation[officerid]);
	strcopy(TrafficTicket[r][ttGender], (AccountData[targetid][pGender] == 1) ? ("Laki-Laki") : ("Perempuan"));
	TrafficTicket[r][ttAge] = Tkt_GetAge(targetid);

	new haslic = Tkt_LicenseText(targetid, TrafficTicket[r][ttLicense], 24);
	strcopy(TrafficTicket[r][ttLicStatus], haslic ? ("VALID") : ("NONE"));
	Tkt_Wrap(pTktReason[officerid], TrafficTicket[r][ttReasonL1], TrafficTicket[r][ttReasonL2], 62);

	TktSerial++;

	new year, month, day;
	getdate(year, month, day);
	format(TrafficTicket[r][ttCitation], 16, "LS-%04d-%05d", year, TktSerial);
	return 1;
}

Tkt_ShowTo(viewerid, recordid)
{
	if(!TrafficTicket[recordid][ttValid]) return 0;

	new r = recordid;
	new string[80];
	new money[32];

	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_NAME], TrafficTicket[r][ttOffenderName]);

	format(string, sizeof(string), "#%d", TrafficTicket[r][ttOffenderID]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_ID], string);

	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_GENDER], TrafficTicket[r][ttGender]);

	if(TrafficTicket[r][ttAge] > 0) format(string, sizeof(string), "%d Tahun", TrafficTicket[r][ttAge]);
	else format(string, sizeof(string), "-");
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_AGE], string);

	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_VEHICLE], TrafficTicket[r][ttVehicle]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_PLATE], TrafficTicket[r][ttPlate]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_LICENSE], TrafficTicket[r][ttLicense]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_LICSTAT], TrafficTicket[r][ttLicStatus]);
	PlayerTextDrawColor(viewerid, TktP[viewerid][TKT_P_LICSTAT], (TrafficTicket[r][ttLicense][0] == 'N') ? TKT_C_RED : TKT_C_GREEN);

	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_VIOLATION], TrafficTicket[r][ttViolation]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_CODE], TrafficTicket[r][ttCode]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_LOCATION], TrafficTicket[r][ttLocation]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_DTIME], TrafficTicket[r][ttDateTime]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_REASON1], TrafficTicket[r][ttReasonL1]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_REASON2], TrafficTicket[r][ttReasonL2]);

	format(money, sizeof(money), "$%s", FormatMoney(TrafficTicket[r][ttFine]));
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_FINE], money);

	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_STATUS], TrafficTicket[r][ttPaid] ? ("PAID") : ("UNPAID"));
	PlayerTextDrawColor(viewerid, TktP[viewerid][TKT_P_STATUS], TrafficTicket[r][ttPaid] ? TKT_C_GREEN : TKT_C_YELLOW);

	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_CITE], TrafficTicket[r][ttCitation]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_ISSUE], TrafficTicket[r][ttIssueDate]);
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_OFFICER], TrafficTicket[r][ttOfficerName]);

	if(TrafficTicket[r][ttBadge] > 0) format(string, sizeof(string), "LSPD-%03d", TrafficTicket[r][ttBadge]);
	else format(string, sizeof(string), "LSPD-000");
	PlayerTextDrawSetString(viewerid, TktP[viewerid][TKT_P_BADGE], string);

	for(new i = 0; i < TKT_G_COUNT; i++)
		TextDrawShowForPlayer(viewerid, TktG[i]);

	for(new i = 0; i < TKT_P_COUNT; i++)
		PlayerTextDrawShow(viewerid, TktP[viewerid][i]);

	pTktOpen[viewerid] = true;
	pTktView[viewerid] = recordid;
	return 1;
}

Tkt_Hide(playerid)
{
	if(!pTktOpen[playerid]) return 0;

	for(new i = 0; i < TKT_G_COUNT; i++)
		TextDrawHideForPlayer(playerid, TktG[i]);

	for(new i = 0; i < TKT_P_COUNT; i++)
		PlayerTextDrawHide(playerid, TktP[playerid][i]);

	pTktOpen[playerid] = false;
	pTktView[playerid] = INVALID_PLAYER_ID;
	pTktCurrentID[playerid] = 0;
	return 1;
}

Tkt_LoadFromCache(viewerid)
{
	TrafficTicket[viewerid][ttValid] = 1;

	cache_get_value_name_int(0, "tt_OffenderID", TrafficTicket[viewerid][ttOffenderID]);
	cache_get_value_name_int(0, "tt_Badge", TrafficTicket[viewerid][ttBadge]);
	cache_get_value_name_int(0, "tt_Fine", TrafficTicket[viewerid][ttFine]);
	cache_get_value_name_int(0, "tt_Age", TrafficTicket[viewerid][ttAge]);
	cache_get_value_name_int(0, "tt_Paid", TrafficTicket[viewerid][ttPaid]);

	cache_get_value_name(0, "tt_OffenderName", TrafficTicket[viewerid][ttOffenderName]);
	cache_get_value_name(0, "tt_OfficerName", TrafficTicket[viewerid][ttOfficerName]);
	cache_get_value_name(0, "tt_Citation", TrafficTicket[viewerid][ttCitation]);
	cache_get_value_name(0, "tt_DateTime", TrafficTicket[viewerid][ttDateTime]);
	cache_get_value_name(0, "tt_IssueDate", TrafficTicket[viewerid][ttIssueDate]);
	cache_get_value_name(0, "tt_Vehicle", TrafficTicket[viewerid][ttVehicle]);
	cache_get_value_name(0, "tt_Plate", TrafficTicket[viewerid][ttPlate]);
	cache_get_value_name(0, "tt_Violation", TrafficTicket[viewerid][ttViolation]);
	cache_get_value_name(0, "tt_Code", TrafficTicket[viewerid][ttCode]);
	cache_get_value_name(0, "tt_Location", TrafficTicket[viewerid][ttLocation]);
	cache_get_value_name(0, "tt_Gender", TrafficTicket[viewerid][ttGender]);
	cache_get_value_name(0, "tt_License", TrafficTicket[viewerid][ttLicense]);
	cache_get_value_name(0, "tt_LicStatus", TrafficTicket[viewerid][ttLicStatus]);
	cache_get_value_name(0, "tt_Reason1", TrafficTicket[viewerid][ttReasonL1]);
	cache_get_value_name(0, "tt_Reason2", TrafficTicket[viewerid][ttReasonL2]);
	return 1;
}

Tkt_LoadTicket(playerid, ticketid)
{
	static query[160];

	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `traffic_tickets` WHERE `tt_ID` = %d AND `tt_Deleted` = 0", ticketid);
	mysql_query(g_SQL, query);

	if(cache_num_rows() < 1) return 0;

	Tkt_LoadFromCache(playerid);
	pTktCurrentID[playerid] = ticketid;
	Tkt_ShowTo(playerid, playerid);
	return 1;
}

Tkt_SaveToDB(holderid)
{
	static query[1024];

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `traffic_tickets` (`tt_Citation`, `tt_OffenderID`, `tt_OffenderName`, `tt_OfficerName`, `tt_Badge`, `tt_DateTime`, `tt_IssueDate`, `tt_Vehicle`, `tt_Plate`, `tt_Violation`, `tt_Code`, `tt_Fine`, `tt_Location`, `tt_Gender`, `tt_Age`, `tt_License`, `tt_LicStatus`, `tt_Reason1`, `tt_Reason2`, `tt_Paid`, `tt_Deleted`, `tt_Holder`, `tt_Created`) VALUES ('%e', %d, '%e', '%e', %d, '%e', '%e', '%e', '%e', '%e', '%e', %d, '%e', '%e', %d, '%e', '%e', '%e', '%e', 0, 0, %d, %d)",
		TrafficTicket[holderid][ttCitation],
		TrafficTicket[holderid][ttOffenderID],
		TrafficTicket[holderid][ttOffenderName],
		TrafficTicket[holderid][ttOfficerName],
		TrafficTicket[holderid][ttBadge],
		TrafficTicket[holderid][ttDateTime],
		TrafficTicket[holderid][ttIssueDate],
		TrafficTicket[holderid][ttVehicle],
		TrafficTicket[holderid][ttPlate],
		TrafficTicket[holderid][ttViolation],
		TrafficTicket[holderid][ttCode],
		TrafficTicket[holderid][ttFine],
		TrafficTicket[holderid][ttLocation],
		TrafficTicket[holderid][ttGender],
		TrafficTicket[holderid][ttAge],
		TrafficTicket[holderid][ttLicense],
		TrafficTicket[holderid][ttLicStatus],
		TrafficTicket[holderid][ttReasonL1],
		TrafficTicket[holderid][ttReasonL2],
		AccountData[holderid][pID],
		gettime());
	mysql_query(g_SQL, query);

	if(cache_affected_rows() < 1) return 0;

	new ticketid = cache_insert_id();
	if(ticketid > 0)
		Inventory_Add(holderid, TKT_ITEM_NAME, TKT_ITEM_MODEL, 1);
	return ticketid;
}

Tkt_GiveTo(giverid, targetid, amount)
{
	static query[256];

	if(amount < 1) return 0;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `tt_ID` FROM `traffic_tickets` WHERE `tt_Holder` = %d AND `tt_Deleted` = 0 ORDER BY `tt_ID` ASC LIMIT %d", AccountData[giverid][pID], amount);
	mysql_query(g_SQL, query);

	if(cache_num_rows() < amount)
	{
		ShowTDN(giverid, NOTIFICATION_ERROR, "Jumlah surat tilang di inventory tidak sesuai data server.");
		return 0;
	}

	mysql_format(g_SQL, query, sizeof(query), "UPDATE `traffic_tickets` SET `tt_Holder` = %d WHERE `tt_Holder` = %d AND `tt_Deleted` = 0 ORDER BY `tt_ID` ASC LIMIT %d", AccountData[targetid][pID], AccountData[giverid][pID], amount);
	mysql_query(g_SQL, query);

	Inventory_Remove(giverid, TKT_ITEM_NAME, amount);
	Inventory_Add(targetid, TKT_ITEM_NAME, TKT_ITEM_MODEL, amount);

	ShowTDN(giverid, NOTIFICATION_SUCCESS, "Surat tilang berhasil diberikan.");
	ShowTDN(targetid, NOTIFICATION_INFO, "Anda menerima surat tilang.");
	return 1;
}

Tkt_ShowList(playerid)
{
	static str[2048], line[160], query[256];

	mysql_format(g_SQL, query, sizeof(query), "SELECT `tt_ID`, `tt_Citation`, `tt_Violation`, `tt_Fine`, `tt_Paid` FROM `traffic_tickets` WHERE `tt_Holder` = %d AND `tt_Deleted` = 0 ORDER BY `tt_ID` DESC LIMIT 30", AccountData[playerid][pID]);
	mysql_query(g_SQL, query);

	new rows = cache_num_rows();
	if(rows < 1) return 0;

	str[0] = EOS;
	strcat(str, "No. Surat\tPelanggaran\tDenda\tStatus\n", sizeof(str));

	pTktListCount[playerid] = rows;
	for(new i; i < rows; i++)
	{
		new ticketid, fine, paid;
		new citation[16], violation[32];

		cache_get_value_name_int(i, "tt_ID", ticketid);
		cache_get_value_name_int(i, "tt_Fine", fine);
		cache_get_value_name_int(i, "tt_Paid", paid);
		cache_get_value_name(i, "tt_Citation", citation, 16);
		cache_get_value_name(i, "tt_Violation", violation, 32);

		pTktListID[playerid][i] = ticketid;
		format(line, sizeof(line), "%s\t%s\t$%s\t%s\n", citation, violation, FormatMoney(fine), paid ? "PAID" : "UNPAID");
		strcat(str, line, sizeof(str));
	}

	Dialog_Show(playerid, "TktMyList", DIALOG_STYLE_TABLIST_HEADERS, ""HopePride"HopePride Roleplay "WHITE"- Surat Tilang", str, "Lihat", "Tutup");
	return 1;
}

Dialog:TktMyList(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(listitem < 0 || listitem >= pTktListCount[playerid]) return 1;

	if(!Tkt_LoadTicket(playerid, pTktListID[playerid][listitem]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Surat tilang tidak ditemukan!");

	return 1;
}

Tkt_PayTicket(playerid, ticketid)
{
	static query[192], citation[16], money[24], notice[160];
	new fine, paid, holder;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `tt_Holder`, `tt_Paid`, `tt_Fine`, `tt_Citation` FROM `traffic_tickets` WHERE `tt_ID` = %d AND `tt_Deleted` = 0", ticketid);
	mysql_query(g_SQL, query);

	if(cache_num_rows() < 1)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Surat tilang tidak ditemukan!");
		return 0;
	}

	cache_get_value_name_int(0, "tt_Holder", holder);
	cache_get_value_name_int(0, "tt_Paid", paid);
	cache_get_value_name_int(0, "tt_Fine", fine);
	cache_get_value_name(0, "tt_Citation", citation, 16);

	if(holder != AccountData[playerid][pID])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Surat tilang ini bukan milik Anda.");
		return 0;
	}

	if(paid)
	{
		ShowTDN(playerid, NOTIFICATION_INFO, "Denda surat tilang ini sudah dibayar.");
		return 0;
	}

	if(AccountData[playerid][pMoney] < fine)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup untuk membayar denda surat tilang ini!");
		return 0;
	}

	TakePlayerMoneyEx(playerid, fine);

	mysql_format(g_SQL, query, sizeof(query), "UPDATE `traffic_tickets` SET `tt_Paid` = 1 WHERE `tt_ID` = %d", ticketid);
	mysql_query(g_SQL, query);

	for(new i; i < MAX_PLAYERS; i++)
	{
		if(!IsPlayerConnected(i)) continue;
		if(pTktOpen[i] && pTktCurrentID[i] == ticketid) Tkt_LoadTicket(i, ticketid);
	}

	format(money, sizeof(money), "$%s", FormatMoney(fine));
	format(notice, sizeof(notice), "Denda surat tilang %s sebesar %s berhasil dibayar.", citation, money);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, notice);
	return 1;
}

Tkt_PayNewest(playerid)
{
	static query[192];
	new ticketid;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `tt_ID` FROM `traffic_tickets` WHERE `tt_Holder` = %d AND `tt_Paid` = 0 AND `tt_Deleted` = 0 ORDER BY `tt_ID` ASC LIMIT 1", AccountData[playerid][pID]);
	mysql_query(g_SQL, query);

	if(cache_num_rows() < 1)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki surat tilang yang belum dibayar.");
		return 0;
	}

	cache_get_value_name_int(0, "tt_ID", ticketid);
	return Tkt_PayTicket(playerid, ticketid);
}

Tkt_NewestID(playerid)
{
	static query[160];
	new ticketid;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `tt_ID` FROM `traffic_tickets` WHERE `tt_Holder` = %d AND `tt_Deleted` = 0 ORDER BY `tt_ID` DESC LIMIT 1", AccountData[playerid][pID]);
	mysql_query(g_SQL, query);

	if(cache_num_rows() < 1) return 0;

	cache_get_value_name_int(0, "tt_ID", ticketid);
	return ticketid;
}

YCMD:tilang(playerid, params[], help)
{
	if(pTktOpen[playerid])
	{
		Tkt_Hide(playerid);
		ShowTDN(playerid, NOTIFICATION_INFO, "Surat tilang ditutup.");
		return 1;
	}

	if(isnull(params))
	{
		if(Tkt_ShowList(playerid))
		{
			ShowTDN(playerid, NOTIFICATION_INFO, "Daftar surat tilang dibuka.");
			return 1;
		}

		if(AccountData[playerid][pFaction] != FACTION_LSPD)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki surat tilang.");

		return SUM(playerid, "/tilang [playerid] - membuat surat tilang untuk pelanggar.");
	}

	if(AccountData[playerid][pFaction] != FACTION_LSPD)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Kepolisian HopePride!");

	if(!AccountData[playerid][pOnDuty])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus on duty terlebih dahulu!");

	if(help)
	{
		SendClientMessage(playerid, 0x3B9EFFFF, "USAGE: /tilang [playerid] - membuat surat tilang untuk pelanggar.");
		SendClientMessage(playerid, 0x3B9EFFFF, "Ketik /tilang saat surat terbuka untuk menutupnya.");
		SendClientMessage(playerid, 0x3B9EFFFF, "Pelanggar dapat membuka suratnya dengan /tilang dan membayar denda dengan /bayartilang.");
		return 1;
	}

	new targetid;
	if(sscanf(params, "i", targetid))
		return SUM(playerid, "/tilang [playerid]");

	if(!IsPlayerConnected(targetid) || targetid == playerid)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pelanggar tersebut tidak valid!");

	if(!AccountData[targetid][pSpawned])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pelanggar tersebut belum spawn!");

	if(!IsPlayerNearPlayer(playerid, targetid, 4.0))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada dekat dengan pelanggar tersebut!");

	pTktTarget[playerid] = targetid;
	pTktFine[playerid] = 0;

	Tkt_CaptureVehicle(targetid, playerid);

	new Float:x, Float:y, Float:z;
	GetPlayerPos(targetid, x, y, z);
	strcopy(pTktLocation[playerid], GetLocation(x, y, z), 32);

	Dialog_Show(playerid, "TktViolation", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Traffic Citation",
		"Speeding (TRF-001) - suggested $5,000\n\
		Illegal Parking (TRF-002) - suggested $2,500\n\
		Running Red Light (TRF-003) - suggested $3,500\n\
		Reckless Driving (TRF-004) - suggested $7,500\n\
		Driving Without License (TRF-005) - suggested $6,000\n\
		Hit and Run (TRF-006) - suggested $15,000\n\
		Other Violation (TRF-999) - suggested $5,000", "Select", "Cancel");
	return 1;
}

YCMD:lihattilang(playerid, params[], help)
{
	#pragma unused help

	static targetid;
	if(sscanf(params, "i", targetid))
		return SUM(playerid, "/lihattilang [playerid] - menunjukkan surat tilang ke pemain terdekat.");

	if(!IsPlayerConnected(targetid) || targetid == playerid)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak valid!");

	if(!IsPlayerNearPlayer(playerid, targetid, 3.5))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	new ticketid = (pTktOpen[playerid] && pTktCurrentID[playerid] > 0) ? pTktCurrentID[playerid] : Tkt_NewestID(playerid);
	if(ticketid < 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki surat tilang.");

	if(!Tkt_LoadTicket(targetid, ticketid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Surat tilang tidak ditemukan!");

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Surat tilang ditunjukkan kepada pemain tersebut.");
	ShowTDN(targetid, NOTIFICATION_INFO, "Anda sedang melihat surat tilang milik orang lain. Ketik /tilang untuk menutupnya.");
	return 1;
}

Dialog:TktViolation(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Pembuatan surat tilang dibatalkan!");

	if(!Tkt_ValidTarget(playerid)) return 1;

	if(listitem < 0 || listitem >= sizeof(TktViolationNames)) return 1;

	strcopy(pTktViolation[playerid], TktViolationNames[listitem], 32);
	strcopy(pTktCode[playerid], TktViolationCodes[listitem], 12);
	pTktFine[playerid] = TktViolationFines[listitem];

	new info[192];
	new money[24];

	format(money, sizeof(money), "$%s", FormatMoney(pTktFine[playerid]));
	format(info, sizeof(info), "Pelanggaran: %s (%s)\nDenda disarankan: %s\n\nMasukkan nominal denda dalam dollar (tanpa titik atau koma):", pTktViolation[playerid], pTktCode[playerid], money);
	Dialog_Show(playerid, "TktFine", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Fine Amount", info, "Input", "Cancel");
	return 1;
}

Dialog:TktFine(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Pembuatan surat tilang dibatalkan!");

	if(!Tkt_ValidTarget(playerid)) return 1;

	new amount;
	if(sscanf(inputtext, "d", amount) || amount < 1 || amount > 1000000)
	{
		Dialog_Show(playerid, "TktFine", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Fine Amount",
			"Error: Nominal denda tidak valid!\nMasukkan nominal antara $1 - $1,000,000 (tanpa titik atau koma):", "Input", "Cancel");
		return 1;
	}

	pTktFine[playerid] = amount;

	Dialog_Show(playerid, "TktReason", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Violation Reason",
		"Masukkan alasan / kronologi pelanggaran:\n(Maksimal 110 karakter)", "Input", "Cancel");
	return 1;
}

Dialog:TktReason(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Pembuatan surat tilang dibatalkan!");

	if(!Tkt_ValidTarget(playerid)) return 1;

	if(isnull(inputtext) || strlen(inputtext) < 3)
	{
		Dialog_Show(playerid, "TktReason", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Violation Reason",
			"Error: Alasan tidak boleh kosong!\nMasukkan alasan / kronologi pelanggaran:", "Input", "Cancel");
		return 1;
	}

	if(strlen(inputtext) > 110)
	{
		Dialog_Show(playerid, "TktReason", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Violation Reason",
			"Error: Alasan terlalu panjang (maksimal 110 karakter)!\nMasukkan kembali alasan / kronologi pelanggaran:", "Input", "Cancel");
		return 1;
	}

	strcopy(pTktReason[playerid], inputtext, 112);

	new targetid = pTktTarget[playerid];
	Tkt_Build(playerid, targetid);

	new ticketid = Tkt_SaveToDB(targetid);
	if(ticketid < 1)
		ShowTDN(playerid, NOTIFICATION_ERROR, "Gagal menyimpan surat tilang ke database. Cek tabel traffic_tickets.");

	pTktCurrentID[playerid] = ticketid;
	pTktCurrentID[targetid] = ticketid;

	Tkt_ShowTo(playerid, targetid);
	Tkt_ShowTo(targetid, targetid);

	PlayerPlaySound(playerid, 1057, 0.0, 0.0, 0.0);
	PlayerPlaySound(targetid, 1057, 0.0, 0.0, 0.0);

	new money[24], notice[144];

	format(money, sizeof(money), "$%s", FormatMoney(TrafficTicket[targetid][ttFine]));
	format(notice, sizeof(notice), "Anda menerima surat tilang. Denda: %s. Surat masuk ke inventory dan bisa dilihat dengan /tilang.", money);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Surat tilang berhasil dibuat dan masuk ke inventory pelanggar.");
	ShowTDN(targetid, NOTIFICATION_WARNING, notice);

	SendClientMessage(playerid, 0x3B9EFFFF, "Surat terbuka. Ketik /tilang untuk menutup surat.");
	SendClientMessage(targetid, 0x3B9EFFFF, "Ketik /bayartilang untuk membayar denda surat tilang.");
	return 1;
}

YCMD:bayartilang(playerid, params[], help)
{
	if(help)
	{
		SendClientMessage(playerid, 0x3B9EFFFF, "USAGE: /bayartilang - membayar denda surat tilang di inventory Anda.");
		SendClientMessage(playerid, 0x3B9EFFFF, "Buka surat dengan /tilang untuk membayar surat tertentu, atau langsung ketik /bayartilang untuk surat tertua yang belum dibayar.");
		return 1;
	}

	if(pTktOpen[playerid] && pTktCurrentID[playerid] > 0)
	{
		Tkt_PayTicket(playerid, pTktCurrentID[playerid]);
		return 1;
	}

	Tkt_PayNewest(playerid);
	return 1;
}
