/*
 * HOPEPRIDE EX - Trading Terminal
 * Port textdraw dari mockup HTML (chart candlestick, order book,
 * panel order market/limit, open orders, recent trades).
 */

#if defined _INC_SYSTEMS_STOCK
	#endinput
#endif
#define _INC_SYSTEMS_STOCK

#define ST_BG                0x080A10EE
#define ST_HEADER            0x0B0E17FF
#define ST_PANEL             0x0E121CFF
#define ST_PANEL2            0x121826FF
#define ST_BORDER            0x20283AFF
#define ST_TEXT              0xE6E9F2FF
#define ST_MUTED             0x778197FF
#define ST_GREEN             0x00D69AFF
#define ST_RED               0xFF5470FF
#define ST_PURPLE            0x9974FFFF
#define ST_PURPLE_SOFT       0xC2AAFFFF
#define ST_GRID              0x141C28FF
#define ST_RED_DIM           0x3A0E18FF
#define ST_GREEN_DIM         0x0A3A2BFF
#define ST_INPUT             0x090D15FF
#define ST_QUICK             0x1B2130FF
#define ST_AMBER             0xF59E0BFF

#define STOCK_CANDLES        30
#define STOCK_HIST_MAX       480
#define STOCK_TRADES         6
#define STOCK_MAX_ORDERS     5
#define STOCK_MAX_GLOBALS    200
#define STOCK_MAX_PTD        64

#define STOCK_CHART_X        12.0
#define STOCK_CHART_Y        110.0
#define STOCK_CHART_H        196.0
#define STOCK_CANDLE_STEP    9.6

#define STOCK_SIDE_BUY       0
#define STOCK_SIDE_SELL      1

#define STOCK_TYPE_MARKET    0
#define STOCK_TYPE_LIMIT     1

#define STOCK_ORDER_NONE     0
#define STOCK_ORDER_OPEN     1
#define STOCK_ORDER_FILLED   2
#define STOCK_ORDER_CANCELLED 3

#define STOCK_START_PRICE    2450.0
#define STOCK_FEE            0.001
#define STOCK_TICK_MS        2500

new Text:gStockTD[STOCK_MAX_GLOBALS];
new gStockTDCount;
new bool:gStockInited;

new Float:gStockPrice;
new Float:gStockOpen;
new Float:gStockHigh;
new Float:gStockLow;
new gStockVolume;
new gStockTF;
new Float:gStockHist[STOCK_HIST_MAX];
new Float:gStockChart[STOCK_CANDLES][4];
new Float:gStockTradePrice[STOCK_TRADES];
new Float:gStockTradeAmount[STOCK_TRADES];
new gStockTradeTime[STOCK_TRADES][9];
new bool:gStockTradeUp[STOCK_TRADES];

new Text:gS_Price, Text:gS_Change, Text:gS_High, Text:gS_Low, Text:gS_Vol;
new Text:gS_TFChip[6], Text:gS_TFLabel[6];
new Text:gS_Axis[5];
new Text:gS_Depth[2][5];
new Text:gS_Book[2][5][3];
new Text:gS_Mid;
new Text:gS_Trade[STOCK_TRADES][3];
new Text:gS_BestBid, Text:gS_BestAsk;
new Text:gS_CandleBody[STOCK_CANDLES], Text:gS_CandleWick[STOCK_CANDLES];
new bool:gStockCandles;

new bool:pStockOpen[MAX_PLAYERS];
new pStockOpenedAt[MAX_PLAYERS];
new Float:pStockShares[MAX_PLAYERS];
new pStockSide[MAX_PLAYERS];
new pStockType[MAX_PLAYERS];
new Float:pStockPriceInput[MAX_PLAYERS];
new Float:pStockQtyInput[MAX_PLAYERS];
new pStockOrderSide[MAX_PLAYERS][STOCK_MAX_ORDERS];
new Float:pStockOrderPrice[MAX_PLAYERS][STOCK_MAX_ORDERS];
new Float:pStockOrderQty[MAX_PLAYERS][STOCK_MAX_ORDERS];
new pStockOrderStatus[MAX_PLAYERS][STOCK_MAX_ORDERS];

new PlayerText:pStockAll[MAX_PLAYERS][STOCK_MAX_PTD];
new pStockAllCount[MAX_PLAYERS];

new PlayerText:pS_Wallet[MAX_PLAYERS];
new PlayerText:pS_Close[MAX_PLAYERS];
new PlayerText:pS_TabBg[MAX_PLAYERS][2];
new PlayerText:pS_TabTx[MAX_PLAYERS][2];
new PlayerText:pS_TypeBg[MAX_PLAYERS][2];
new PlayerText:pS_TypeTx[MAX_PLAYERS][2];
new PlayerText:pS_PriceTx[MAX_PLAYERS];
new PlayerText:pS_QtyTx[MAX_PLAYERS];
new PlayerText:pS_PriceBox[MAX_PLAYERS];
new PlayerText:pS_QtyBox[MAX_PLAYERS];
new PlayerText:pS_QuickBg[MAX_PLAYERS][4];
new PlayerText:pS_QuickTx[MAX_PLAYERS][4];
new PlayerText:pS_InfoTx[MAX_PLAYERS][3];
new PlayerText:pS_SubmitBg[MAX_PLAYERS];
new PlayerText:pS_SubmitTx[MAX_PLAYERS];
new PlayerText:pS_OrderTx[MAX_PLAYERS][STOCK_MAX_ORDERS][6];

static const gStockTFSteps[6] = {1, 5, 15, 60, 240, 480};
static const gStockTFLabels[6][4] = {"1m", "5m", "15m", "1H", "4H", "1D"};
static const gStockQuickLabels[4][5] = {"25%", "50%", "75%", "100%"};

forward Stock_Tick();

Stock_FormatUSD(Float:value, dest[], size)
{
	if(value < 0.0) value = 0.0;

	new whole = floatround(value, floatround_floor);
	new cents = floatround((value - float(whole)) * 100.0, floatround_round);

	if(cents >= 100)
	{
		cents = 0;
		whole++;
	}

	new raw[16], out[24], len, pos;

	format(raw, sizeof(raw), "%d", whole);
	len = strlen(raw);
	pos = 0;

	for(new i = 0; i < len; i++)
	{
		if(i > 0 && ((len - i) % 3 == 0)) out[pos++] = ',';
		out[pos++] = raw[i];
	}
	out[pos] = 0;

	format(dest, size, "$%s.%02d", out, cents);
	return 1;
}

Stock_FormatVolume(value, dest[], size)
{
	if(value >= 1000000)
		format(dest, size, "%.2fM NXTC", float(value) / 1000000.0);
	else if(value >= 1000)
		format(dest, size, "%.1fK NXTC", float(value) / 1000.0);
	else
		format(dest, size, "%d NXTC", value);
	return 1;
}

Stock_FormatClock(dest[], size)
{
	new h, m, s;
	gettime(h, m, s);
	format(dest, size, "%02d:%02d:%02d", h, m, s);
	return 1;
}

static Text:stock_register(Text:td)
{
	if(gStockTDCount < STOCK_MAX_GLOBALS) gStockTD[gStockTDCount++] = td;
	return td;
}

static Text:StockG_Box(Float:x, Float:y, Float:w, Float:h, color)
{
	new Text:td = TextDrawCreate(x, y, "LD_SPAC:white");

	TextDrawTextSize(td, w, h);
	TextDrawAlignment(td, 1);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, 4);
	TextDrawSetProportional(td, 1);
	return stock_register(td);
}

static Text:StockG_Text(Float:x, Float:y, const text[], Float:sx, Float:sy, color, font, align)
{
	new Text:td = TextDrawCreate(x, y, text);

	TextDrawLetterSize(td, sx, sy);
	TextDrawAlignment(td, align);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 1);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, font);
	TextDrawSetProportional(td, 1);
	return stock_register(td);
}

static PlayerText:stock_pregister(playerid, PlayerText:td)
{
	if(pStockAllCount[playerid] < STOCK_MAX_PTD)
		pStockAll[playerid][pStockAllCount[playerid]++] = td;
	return td;
}

static PlayerText:StockP_Box(playerid, Float:x, Float:y, Float:w, Float:h, color, bool:selectable)
{
	new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, "LD_SPAC:white");

	PlayerTextDrawTextSize(playerid, td, w, h);
	PlayerTextDrawAlignment(playerid, td, 1);
	PlayerTextDrawColor(playerid, td, color);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawBackgroundColor(playerid, td, 255);
	PlayerTextDrawFont(playerid, td, 4);
	PlayerTextDrawSetProportional(playerid, td, 1);
	PlayerTextDrawSetSelectable(playerid, td, selectable);
	return stock_pregister(playerid, td);
}

static PlayerText:StockP_Text(playerid, Float:x, Float:y, const text[], Float:sx, Float:sy, color, font, align, bool:selectable = false, Float:clickW = 0.0, Float:clickH = 0.0)
{
	new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, text);

	PlayerTextDrawLetterSize(playerid, td, sx, sy);
	PlayerTextDrawAlignment(playerid, td, align);
	PlayerTextDrawColor(playerid, td, color);
	PlayerTextDrawSetShadow(playerid, td, 1);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawBackgroundColor(playerid, td, 255);
	PlayerTextDrawFont(playerid, td, font);
	PlayerTextDrawSetProportional(playerid, td, 1);
	PlayerTextDrawSetSelectable(playerid, td, selectable);

	if(clickW > 0.0)
		PlayerTextDrawTextSize(playerid, td, clickW, clickH);
	return stock_pregister(playerid, td);
}

static bool:Stock_HasViewers()
{
	foreach(new i : Player) if(pStockOpen[i]) return true;
	return false;
}

Stock_Init()
{
	if(gStockInited) return 0;
	gStockInited = true;

	gStockPrice = STOCK_START_PRICE;
	gStockOpen = STOCK_START_PRICE;
	gStockHigh = STOCK_START_PRICE;
	gStockLow = STOCK_START_PRICE;
	gStockVolume = 1250000;
	gStockTF = 0;

	new Float:p = STOCK_START_PRICE;
	for(new i = 0; i < STOCK_HIST_MAX; i++)
	{
		p += float(random(1601) - 760) / 100.0;
		if(p < 500.0) p = 500.0;
		gStockHist[i] = p;
	}

	gStockPrice = gStockHist[STOCK_HIST_MAX - 1];
	gStockHigh = gStockPrice + 60.0;
	gStockLow = gStockPrice - 70.0;

	for(new i = 0; i < STOCK_TRADES; i++)
	{
		gStockTradePrice[i] = gStockPrice + float(random(1200) - 600) / 100.0;
		gStockTradeAmount[i] = float(random(300) + 10) / 100.0;
		gStockTradeUp[i] = (gStockTradePrice[i] >= gStockPrice);
		Stock_FormatClock(gStockTradeTime[i], sizeof(gStockTradeTime[]));
	}

	// Latar & panel
	StockG_Box(0.0, 0.0, 640.0, 480.0, ST_BG);
	StockG_Box(0.0, 0.0, 640.0, 26.0, ST_HEADER);
	StockG_Box(0.0, 25.0, 640.0, 1.0, ST_BORDER);
	StockG_Box(0.0, 26.0, 640.0, 42.0, ST_PANEL);
	StockG_Box(0.0, 67.0, 640.0, 1.0, ST_BORDER);

	StockG_Box(6.0, 72.0, 348.0, 248.0, ST_PANEL);
	StockG_Box(6.0, 72.0, 348.0, 15.0, ST_PANEL2);
	StockG_Box(358.0, 72.0, 136.0, 248.0, ST_PANEL);
	StockG_Box(358.0, 72.0, 136.0, 15.0, ST_PANEL2);
	StockG_Box(498.0, 72.0, 136.0, 248.0, ST_PANEL);
	StockG_Box(498.0, 72.0, 136.0, 15.0, ST_PANEL2);
	StockG_Box(6.0, 324.0, 348.0, 148.0, ST_PANEL);
	StockG_Box(6.0, 324.0, 348.0, 15.0, ST_PANEL2);
	StockG_Box(358.0, 324.0, 280.0, 148.0, ST_PANEL);
	StockG_Box(358.0, 324.0, 280.0, 15.0, ST_PANEL2);

	// Header
	StockG_Text(10.0, 3.0, "HOPEPRIDE", 0.24, 1.15, -1, 2, 1);
	StockG_Text(56.0, 3.0, "EX", 0.24, 1.15, ST_PURPLE, 2, 1);
	StockG_Text(10.0, 16.0, "TRADING TERMINAL", 0.07, 0.45, ST_MUTED, 1, 1);
	StockG_Text(292.0, 7.0, "EXCHANGE", 0.11, 0.70, -1, 1, 1);
	StockG_Text(344.0, 7.0, "MARKETS       PORTFOLIO", 0.11, 0.70, ST_MUTED, 1, 1);
	StockG_Box(458.0, 9.0, 4.0, 4.0, ST_GREEN);
	StockG_Text(465.0, 7.0, "MARKET LIVE", 0.09, 0.65, ST_GREEN, 1, 1);
	StockG_Box(546.0, 4.0, 88.0, 18.0, ST_BORDER);
	StockG_Box(547.0, 5.0, 86.0, 16.0, ST_HEADER);

	// Market bar
	StockG_Text(10.0, 28.0, "NXTC", 0.21, 1.10, -1, 2, 1);
	StockG_Text(42.0, 32.0, "/ USD", 0.09, 0.65, ST_MUTED, 1, 1);
	gS_Price = StockG_Text(10.0, 41.0, "$2,450.00", 0.25, 1.25, -1, 2, 1);
	StockG_Text(120.0, 29.0, "24H CHANGE", 0.07, 0.50, ST_MUTED, 1, 1);
	gS_Change = StockG_Text(120.0, 37.0, "+0.00%", 0.11, 0.75, ST_GREEN, 1, 1);
	StockG_Text(186.0, 29.0, "24H HIGH", 0.07, 0.50, ST_MUTED, 1, 1);
	gS_High = StockG_Text(186.0, 37.0, "$0.00", 0.11, 0.75, -1, 1, 1);
	StockG_Text(246.0, 29.0, "24H LOW", 0.07, 0.50, ST_MUTED, 1, 1);
	gS_Low = StockG_Text(246.0, 37.0, "$0.00", 0.11, 0.75, -1, 1, 1);
	StockG_Text(306.0, 29.0, "24H VOLUME", 0.07, 0.50, ST_MUTED, 1, 1);
	gS_Vol = StockG_Text(306.0, 37.0, "0 NXTC", 0.11, 0.75, -1, 1, 1);
	StockG_Text(392.0, 29.0, "MARKET STATUS", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(392.0, 37.0, "OPEN", 0.11, 0.75, ST_GREEN, 1, 1);

	// Chart header & toolbar
	StockG_Text(10.0, 74.0, "NXTC / USD", 0.10, 0.70, -1, 1, 1);
	StockG_Text(348.0, 75.0, "PRICE CHART", 0.07, 0.50, ST_MUTED, 1, 3);

	for(new i = 0; i < 6; i++)
	{
		gS_TFChip[i] = StockG_Box(10.0 + i * 24.0, 90.0, 22.0, 12.0, ST_PANEL2);
		TextDrawSetSelectable(gS_TFChip[i], 1);
		gS_TFLabel[i] = StockG_Text(21.0 + i * 24.0, 91.0, gStockTFLabels[i], 0.075, 0.55, ST_MUTED, 1, 2);
	}

	StockG_Box(210.0, 94.0, 4.0, 4.0, ST_MUTED);
	StockG_Text(217.0, 91.0, "CANDLESTICK", 0.07, 0.50, ST_MUTED, 1, 1);

	for(new i = 0; i < 4; i++)
		StockG_Box(12.0, 148.0 + i * 38.0, 288.0, 1.0, ST_GRID);
	for(new i = 0; i < 4; i++)
		StockG_Box(80.0 + i * 70.0, 110.0, 1.0, 196.0, ST_GRID);
	for(new i = 0; i < 5; i++)
		gS_Axis[i] = StockG_Text(352.0, 106.0 + i * 48.0, "$0.00", 0.07, 0.50, ST_MUTED, 1, 3);

	// Order book
	StockG_Text(362.0, 74.0, "ORDER BOOK", 0.09, 0.70, -1, 1, 1);
	StockG_Text(490.0, 75.0, "NXTC/USD", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(362.0, 90.0, "PRICE", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(445.0, 90.0, "AMOUNT", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(490.0, 90.0, "TOTAL", 0.07, 0.50, ST_MUTED, 1, 3);

	for(new r = 0; r < 5; r++)
		gS_Depth[0][r] = StockG_Box(362.0, 101.0 + r * 14.0, 12.0, 12.0, ST_RED_DIM);

	for(new r = 0; r < 5; r++)
	{
		gS_Book[0][r][0] = StockG_Text(362.0, 102.0 + r * 14.0, "-", 0.075, 0.55, ST_RED, 1, 1);
		gS_Book[0][r][1] = StockG_Text(445.0, 102.0 + r * 14.0, "-", 0.075, 0.55, ST_RED, 1, 3);
		gS_Book[0][r][2] = StockG_Text(490.0, 102.0 + r * 14.0, "-", 0.075, 0.55, ST_RED, 1, 3);
	}

	StockG_Box(362.0, 172.0, 132.0, 1.0, ST_BORDER);
	gS_Mid = StockG_Text(427.0, 174.0, "$0.00", 0.15, 1.05, -1, 2, 2);
	StockG_Box(362.0, 190.0, 132.0, 1.0, ST_BORDER);

	for(new r = 0; r < 5; r++)
		gS_Depth[1][r] = StockG_Box(362.0, 193.0 + r * 14.0, 12.0, 12.0, ST_GREEN_DIM);

	for(new r = 0; r < 5; r++)
	{
		gS_Book[1][r][0] = StockG_Text(362.0, 194.0 + r * 14.0, "-", 0.075, 0.55, ST_GREEN, 1, 1);
		gS_Book[1][r][1] = StockG_Text(445.0, 194.0 + r * 14.0, "-", 0.075, 0.55, ST_GREEN, 1, 3);
		gS_Book[1][r][2] = StockG_Text(490.0, 194.0 + r * 14.0, "-", 0.075, 0.55, ST_GREEN, 1, 3);
	}

	StockG_Text(362.0, 270.0, "PRICE", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(445.0, 270.0, "AMOUNT", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(490.0, 270.0, "TOTAL", 0.07, 0.50, ST_MUTED, 1, 3);

	// Trade panel (bagian statis)
	StockG_Text(502.0, 74.0, "PLACE ORDER", 0.09, 0.70, -1, 1, 1);
	StockG_Text(502.0, 110.0, "ORDER TYPE", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(502.0, 138.0, "PRICE (USD)", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Box(502.0, 146.0, 128.0, 15.0, ST_INPUT);
	StockG_Text(627.0, 148.0, "USD", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(502.0, 166.0, "QUANTITY (NXTC)", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Box(502.0, 174.0, 128.0, 15.0, ST_INPUT);
	StockG_Text(627.0, 176.0, "NXTC", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(502.0, 212.0, "Available Balance", 0.07, 0.48, ST_MUTED, 1, 1);
	StockG_Text(502.0, 224.0, "Estimated Total", 0.07, 0.48, ST_MUTED, 1, 1);
	StockG_Text(502.0, 236.0, "Fee (0.1%)", 0.07, 0.48, ST_MUTED, 1, 1);
	StockG_Text(502.0, 284.0, "BEST BID", 0.07, 0.50, ST_MUTED, 1, 1);
	gS_BestBid = StockG_Text(502.0, 294.0, "$0.00", 0.09, 0.62, ST_GREEN, 1, 1);
	StockG_Text(568.0, 284.0, "BEST ASK", 0.07, 0.50, ST_MUTED, 1, 1);
	gS_BestAsk = StockG_Text(568.0, 294.0, "$0.00", 0.09, 0.62, ST_RED, 1, 1);

	// Open orders
	StockG_Text(10.0, 327.0, "OPEN ORDERS", 0.09, 0.70, -1, 1, 1);
	StockG_Text(348.0, 328.0, "YOUR ACTIVE ORDERS", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(10.0, 342.0, "TYPE", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(70.0, 342.0, "PRICE", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(130.0, 342.0, "AMOUNT", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(200.0, 342.0, "TOTAL", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(270.0, 342.0, "STATUS", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(348.0, 342.0, "CLOSE", 0.07, 0.50, ST_MUTED, 1, 3);

	// Recent trades
	StockG_Text(362.0, 327.0, "RECENT TRADES", 0.09, 0.70, -1, 1, 1);
	StockG_Text(628.0, 328.0, "LIVE FEED", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(362.0, 342.0, "PRICE", 0.07, 0.50, ST_MUTED, 1, 1);
	StockG_Text(500.0, 342.0, "AMOUNT", 0.07, 0.50, ST_MUTED, 1, 3);
	StockG_Text(628.0, 342.0, "TIME", 0.07, 0.50, ST_MUTED, 1, 3);

	for(new r = 0; r < STOCK_TRADES; r++)
	{
		gS_Trade[r][0] = StockG_Text(362.0, 356.0 + r * 15.0, "-", 0.075, 0.55, ST_GREEN, 1, 1);
		gS_Trade[r][1] = StockG_Text(500.0, 356.0 + r * 15.0, "-", 0.075, 0.55, 0x9CA6BAFF, 1, 3);
		gS_Trade[r][2] = StockG_Text(628.0, 356.0 + r * 15.0, "-", 0.075, 0.55, ST_MUTED, 1, 3);
	}

	Stock_UpdateTFLabels();
	Stock_BuildChart();
	Stock_UpdateGlobals();

	SetTimer("Stock_Tick", STOCK_TICK_MS, true);
	return 1;
}

Stock_CreatePlayerTD(playerid)
{
	pStockAllCount[playerid] = 0;

	pS_Wallet[playerid] = StockP_Text(playerid, 632.0, 7.0, "$0.00", 0.10, 0.72, -1, 1, 3);
	pS_Close[playerid] = StockP_Text(playerid, 630.0, 74.0, "X", 0.10, 0.70, ST_MUTED, 1, 3, true, 12.0, 14.0);

	pS_TabBg[playerid][0] = StockP_Box(playerid, 498.0, 90.0, 68.0, 14.0, ST_PANEL2, true);
	pS_TabBg[playerid][1] = StockP_Box(playerid, 566.0, 90.0, 68.0, 14.0, ST_PANEL2, true);
	pS_TabTx[playerid][0] = StockP_Text(playerid, 532.0, 92.0, "BUY / LONG", 0.075, 0.55, ST_MUTED, 1, 2, true, 68.0, 14.0);
	pS_TabTx[playerid][1] = StockP_Text(playerid, 600.0, 92.0, "SELL", 0.075, 0.55, ST_MUTED, 1, 2, true, 68.0, 14.0);

	pS_TypeBg[playerid][0] = StockP_Box(playerid, 502.0, 120.0, 61.0, 12.0, ST_PANEL2, true);
	pS_TypeBg[playerid][1] = StockP_Box(playerid, 567.0, 120.0, 61.0, 12.0, ST_PANEL2, true);
	pS_TypeTx[playerid][0] = StockP_Text(playerid, 532.0, 121.0, "Market", 0.075, 0.55, ST_MUTED, 1, 2, true, 61.0, 12.0);
	pS_TypeTx[playerid][1] = StockP_Text(playerid, 597.0, 121.0, "Limit", 0.075, 0.55, ST_MUTED, 1, 2, true, 61.0, 12.0);

	pS_PriceTx[playerid] = StockP_Text(playerid, 507.0, 148.0, "0.00", 0.10, 0.70, -1, 1, 1);
	pS_QtyTx[playerid] = StockP_Text(playerid, 507.0, 176.0, "0.00", 0.10, 0.70, -1, 1, 1);
	pS_PriceBox[playerid] = StockP_Box(playerid, 502.0, 146.0, 128.0, 15.0, 0x00000000, true);
	pS_QtyBox[playerid] = StockP_Box(playerid, 502.0, 174.0, 128.0, 15.0, 0x00000000, true);

	for(new i = 0; i < 4; i++)
	{
		pS_QuickBg[playerid][i] = StockP_Box(playerid, 502.0 + i * 33.0, 194.0, 31.0, 12.0, ST_QUICK, true);
		pS_QuickTx[playerid][i] = StockP_Text(playerid, 517.5 + i * 33.0, 195.0, gStockQuickLabels[i], 0.075, 0.55, 0x9CA6BAFF, 1, 2, true, 31.0, 12.0);
	}

	for(new i = 0; i < 3; i++)
		pS_InfoTx[playerid][i] = StockP_Text(playerid, 630.0, 213.0 + i * 12.0, "$0.00", 0.085, 0.58, -1, 1, 3);

	pS_SubmitBg[playerid] = StockP_Box(playerid, 502.0, 252.0, 128.0, 17.0, ST_GREEN, true);
	pS_SubmitTx[playerid] = StockP_Text(playerid, 566.0, 256.0, "BUY NXTC", 0.10, 0.70, 0x06120EFF, 2, 2, true, 128.0, 17.0);

	for(new r = 0; r < STOCK_MAX_ORDERS; r++)
	{
		pS_OrderTx[playerid][r][0] = StockP_Text(playerid, 10.0, 356.0 + r * 16.0, "", 0.075, 0.55, -1, 1, 1, false, 55.0, 15.0);
		pS_OrderTx[playerid][r][1] = StockP_Text(playerid, 70.0, 356.0 + r * 16.0, "", 0.075, 0.55, -1, 1, 1, false, 55.0, 15.0);
		pS_OrderTx[playerid][r][2] = StockP_Text(playerid, 130.0, 356.0 + r * 16.0, "", 0.075, 0.55, -1, 1, 1, false, 65.0, 15.0);
		pS_OrderTx[playerid][r][3] = StockP_Text(playerid, 200.0, 356.0 + r * 16.0, "", 0.075, 0.55, -1, 1, 1, false, 65.0, 15.0);
		pS_OrderTx[playerid][r][4] = StockP_Text(playerid, 270.0, 356.0 + r * 16.0, "", 0.075, 0.55, -1, 1, 1, false, 65.0, 15.0);
		pS_OrderTx[playerid][r][5] = StockP_Text(playerid, 348.0, 356.0 + r * 16.0, "", 0.075, 0.55, ST_RED, 1, 3, true, 14.0, 15.0);
	}

	Stock_Reset(playerid);
	return 1;
}

Stock_Reset(playerid)
{
	pStockOpen[playerid] = false;
	pStockSide[playerid] = STOCK_SIDE_BUY;
	pStockType[playerid] = STOCK_TYPE_MARKET;
	pStockPriceInput[playerid] = 0.0;
	pStockQtyInput[playerid] = 0.0;
	pStockShares[playerid] = 0.0;

	for(new r = 0; r < STOCK_MAX_ORDERS; r++)
	{
		pStockOrderSide[playerid][r] = STOCK_SIDE_BUY;
		pStockOrderPrice[playerid][r] = 0.0;
		pStockOrderQty[playerid][r] = 0.0;
		pStockOrderStatus[playerid][r] = STOCK_ORDER_NONE;
	}
	return 1;
}

Stock_UpdateTFLabels()
{
	for(new i = 0; i < 6; i++)
	{
		TextDrawColor(gS_TFLabel[i], (i == gStockTF) ? ST_PURPLE_SOFT : ST_MUTED);
		TextDrawColor(gS_TFChip[i], (i == gStockTF) ? 0x9974FF33 : ST_PANEL2);
	}
	return 1;
}

Stock_BuildChart()
{
	new step = gStockTFSteps[gStockTF];
	new need = step * STOCK_CANDLES;

	while(step > 1 && need > STOCK_HIST_MAX)
	{
		step /= 2;
		if(step < 1) step = 1;
		need = step * STOCK_CANDLES;
	}

	new start = STOCK_HIST_MAX - need;
	if(start < 0) start = 0;

	for(new c = 0; c < STOCK_CANDLES; c++)
	{
		new from = start + (c * step);
		new to = from + step - 1;

		if(from >= STOCK_HIST_MAX) from = STOCK_HIST_MAX - 1;
		if(to >= STOCK_HIST_MAX) to = STOCK_HIST_MAX - 1;

		gStockChart[c][0] = gStockHist[from];
		gStockChart[c][3] = gStockHist[to];
		gStockChart[c][1] = gStockHist[from];
		gStockChart[c][2] = gStockHist[from];

		for(new h = from; h <= to; h++)
		{
			if(gStockHist[h] > gStockChart[c][1]) gStockChart[c][1] = gStockHist[h];
			if(gStockHist[h] < gStockChart[c][2]) gStockChart[c][2] = gStockHist[h];
		}
	}
	return 1;
}

Stock_ChartRedraw()
{
	if(!Stock_HasViewers()) return 0;

	if(gStockCandles)
	{
		for(new i = 0; i < STOCK_CANDLES; i++)
		{
			TextDrawDestroy(gS_CandleBody[i]);
			TextDrawDestroy(gS_CandleWick[i]);
		}
		gStockCandles = false;
	}

	new Float:minP = gStockChart[0][2], Float:maxP = gStockChart[0][1];
	for(new i = 1; i < STOCK_CANDLES; i++)
	{
		if(gStockChart[i][1] > maxP) maxP = gStockChart[i][1];
		if(gStockChart[i][2] < minP) minP = gStockChart[i][2];
	}

	new Float:pad = (maxP - minP) * 0.08;
	if(pad < 1.0) pad = 1.0;
	minP -= pad;
	maxP += pad;

	new Float:range = maxP - minP;
	if(range < 1.0) range = 1.0;

	new str[24];
	for(new i = 0; i < 5; i++)
	{
		Stock_FormatUSD(maxP - (range * float(i) / 4.0), str, sizeof(str));
		TextDrawSetString(gS_Axis[i], str);
	}

	for(new c = 0; c < STOCK_CANDLES; c++)
	{
		new Float:x = STOCK_CHART_X + float(c) * STOCK_CANDLE_STEP;
		new Float:open = gStockChart[c][0];
		new Float:close = gStockChart[c][3];
		new Float:high = gStockChart[c][1];
		new Float:low = gStockChart[c][2];

		new Float:yWickTop = STOCK_CHART_Y + ((maxP - high) / range) * STOCK_CHART_H;
		new Float:yWickBot = STOCK_CHART_Y + ((maxP - low) / range) * STOCK_CHART_H;
		new Float:bodyTop = (open > close) ? open : close;
		new Float:bodyBot = (open > close) ? close : open;
		new Float:yBodyTop = STOCK_CHART_Y + ((maxP - bodyTop) / range) * STOCK_CHART_H;
		new Float:yBodyBot = STOCK_CHART_Y + ((maxP - bodyBot) / range) * STOCK_CHART_H;

		new Float:wickH = yWickBot - yWickTop;
		if(wickH < 1.0) wickH = 1.0;

		new Float:bodyH = yBodyBot - yBodyTop;
		if(bodyH < 2.0) bodyH = 2.0;

		new color = (close >= open) ? ST_GREEN : ST_RED;

		gS_CandleWick[c] = TextDrawCreate(x + 1.5, yWickTop, "LD_SPAC:white");
		TextDrawTextSize(gS_CandleWick[c], 1.0, wickH);
		TextDrawAlignment(gS_CandleWick[c], 1);
		TextDrawColor(gS_CandleWick[c], color);
		TextDrawSetShadow(gS_CandleWick[c], 0);
		TextDrawSetOutline(gS_CandleWick[c], 0);
		TextDrawBackgroundColor(gS_CandleWick[c], 255);
		TextDrawFont(gS_CandleWick[c], 4);
		TextDrawSetProportional(gS_CandleWick[c], 1);

		gS_CandleBody[c] = TextDrawCreate(x, yBodyTop, "LD_SPAC:white");
		TextDrawTextSize(gS_CandleBody[c], 4.0, bodyH);
		TextDrawAlignment(gS_CandleBody[c], 1);
		TextDrawColor(gS_CandleBody[c], color);
		TextDrawSetShadow(gS_CandleBody[c], 0);
		TextDrawSetOutline(gS_CandleBody[c], 0);
		TextDrawBackgroundColor(gS_CandleBody[c], 255);
		TextDrawFont(gS_CandleBody[c], 4);
		TextDrawSetProportional(gS_CandleBody[c], 1);
	}

	gStockCandles = true;

	foreach(new i : Player)
	{
		if(!pStockOpen[i]) continue;
		for(new c = 0; c < STOCK_CANDLES; c++)
		{
			TextDrawShowForPlayer(i, gS_CandleWick[c]);
			TextDrawShowForPlayer(i, gS_CandleBody[c]);
		}
	}
	return 1;
}

Stock_MarketStep()
{
	new Float:delta = float(random(1601) - 760) / 100.0;
	gStockPrice += delta;

	if(gStockPrice < 500.0) gStockPrice = 500.0;
	if(gStockPrice > 90000.0) gStockPrice = 90000.0;

	if(gStockPrice > gStockHigh) gStockHigh = gStockPrice;
	if(gStockPrice < gStockLow) gStockLow = gStockPrice;

	gStockVolume += 500 + random(4500);

	for(new i = 0; i < STOCK_HIST_MAX - 1; i++)
		gStockHist[i] = gStockHist[i + 1];
	gStockHist[STOCK_HIST_MAX - 1] = gStockPrice;

	for(new i = STOCK_TRADES - 1; i > 0; i--)
	{
		gStockTradePrice[i] = gStockTradePrice[i - 1];
		gStockTradeAmount[i] = gStockTradeAmount[i - 1];
		gStockTradeUp[i] = gStockTradeUp[i - 1];
		gStockTradeTime[i] = gStockTradeTime[i - 1];
	}

	gStockTradePrice[0] = gStockPrice;
	gStockTradeAmount[0] = float(random(300) + 10) / 100.0;
	gStockTradeUp[0] = (delta >= 0.0);
	Stock_FormatClock(gStockTradeTime[0], sizeof(gStockTradeTime[]));
	return 1;
}

Stock_UpdateGlobals()
{
	new str[64];

	Stock_FormatUSD(gStockPrice, str, sizeof(str));
	TextDrawSetString(gS_Price, str);

	new Float:change = 0.0;
	if(gStockOpen > 0.0) change = (gStockPrice - gStockOpen) / gStockOpen * 100.0;

	format(str, sizeof(str), "%s%.2f%%", (change >= 0.0) ? "+" : "", change);
	TextDrawSetString(gS_Change, str);
	TextDrawColor(gS_Change, (change >= 0.0) ? ST_GREEN : ST_RED);
	TextDrawColor(gS_Price, (change >= 0.0) ? ST_GREEN : ST_RED);

	Stock_FormatUSD(gStockHigh, str, sizeof(str));
	TextDrawSetString(gS_High, str);
	Stock_FormatUSD(gStockLow, str, sizeof(str));
	TextDrawSetString(gS_Low, str);

	Stock_FormatVolume(gStockVolume, str, sizeof(str));
	TextDrawSetString(gS_Vol, str);

	for(new r = 0; r < 5; r++)
	{
		new Float:p = gStockPrice + float((5 - r) * 25) / 10.0;
		new Float:amount = float(random(800) + 100) / 100.0;

		Stock_FormatUSD(p, str, sizeof(str));
		TextDrawSetString(gS_Book[0][r][0], str);
		format(str, sizeof(str), "%.2f", amount);
		TextDrawSetString(gS_Book[0][r][1], str);
		Stock_FormatUSD(p * amount, str, sizeof(str));
		TextDrawSetString(gS_Book[0][r][2], str);
		TextDrawTextSize(gS_Depth[0][r], 12.0 + float(random(80)), 12.0);
	}

	for(new r = 0; r < 5; r++)
	{
		new Float:p = gStockPrice - float((r + 1) * 25) / 10.0;
		new Float:amount = float(random(800) + 100) / 100.0;

		Stock_FormatUSD(p, str, sizeof(str));
		TextDrawSetString(gS_Book[1][r][0], str);
		format(str, sizeof(str), "%.2f", amount);
		TextDrawSetString(gS_Book[1][r][1], str);
		Stock_FormatUSD(p * amount, str, sizeof(str));
		TextDrawSetString(gS_Book[1][r][2], str);
		TextDrawTextSize(gS_Depth[1][r], 12.0 + float(random(80)), 12.0);
	}

	Stock_FormatUSD(gStockPrice, str, sizeof(str));
	TextDrawSetString(gS_Mid, str);

	Stock_FormatUSD(gStockPrice - 2.5, str, sizeof(str));
	TextDrawSetString(gS_BestBid, str);
	Stock_FormatUSD(gStockPrice + 2.5, str, sizeof(str));
	TextDrawSetString(gS_BestAsk, str);

	for(new r = 0; r < STOCK_TRADES; r++)
	{
		Stock_FormatUSD(gStockTradePrice[r], str, sizeof(str));
		TextDrawSetString(gS_Trade[r][0], str);
		TextDrawColor(gS_Trade[r][0], gStockTradeUp[r] ? ST_GREEN : ST_RED);
		format(str, sizeof(str), "%.2f", gStockTradeAmount[r]);
		TextDrawSetString(gS_Trade[r][1], str);
		TextDrawSetString(gS_Trade[r][2], gStockTradeTime[r]);
	}
	return 1;
}

Stock_UpdateOrderRow(playerid, r)
{
	if(pStockOrderStatus[playerid][r] == STOCK_ORDER_NONE)
	{
		for(new c = 0; c < 6; c++)
			PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][c], "");
		return 1;
	}

	new str[48];
	new bool:isBuy = (pStockOrderSide[playerid][r] == STOCK_SIDE_BUY);

	PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][0], isBuy ? "BUY" : "SELL");
	PlayerTextDrawColor(playerid, pS_OrderTx[playerid][r][0], isBuy ? ST_GREEN : ST_RED);

	Stock_FormatUSD(pStockOrderPrice[playerid][r], str, sizeof(str));
	PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][1], str);

	format(str, sizeof(str), "%.2f", pStockOrderQty[playerid][r]);
	PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][2], str);

	Stock_FormatUSD(pStockOrderPrice[playerid][r] * pStockOrderQty[playerid][r], str, sizeof(str));
	PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][3], str);

	switch(pStockOrderStatus[playerid][r])
	{
		case STOCK_ORDER_OPEN:
		{
			PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][4], "OPEN");
			PlayerTextDrawColor(playerid, pS_OrderTx[playerid][r][4], ST_AMBER);
			PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][5], "X");
			PlayerTextDrawColor(playerid, pS_OrderTx[playerid][r][5], ST_RED);
		}
		case STOCK_ORDER_FILLED:
		{
			PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][4], "FILLED");
			PlayerTextDrawColor(playerid, pS_OrderTx[playerid][r][4], ST_GREEN);
			PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][5], "");
		}
		default:
		{
			PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][4], "CANCELLED");
			PlayerTextDrawColor(playerid, pS_OrderTx[playerid][r][4], ST_RED);
			PlayerTextDrawSetString(playerid, pS_OrderTx[playerid][r][5], "");
		}
	}
	return 1;
}

Stock_UpdatePlayer(playerid)
{
	if(!pStockOpen[playerid]) return 0;

	new str[64];
	new money = GetPlayerMoney(playerid);

	Stock_FormatUSD(float(money), str, sizeof(str));
	PlayerTextDrawSetString(playerid, pS_Wallet[playerid], str);

	new Float:price = (pStockType[playerid] == STOCK_TYPE_MARKET) ? gStockPrice : pStockPriceInput[playerid];
	new Float:qty = pStockQtyInput[playerid];
	new Float:total = qty * price;
	new fee = floatround(total * STOCK_FEE, floatround_ceil);

	if(pStockSide[playerid] == STOCK_SIDE_BUY)
		Stock_FormatUSD(float(money), str, sizeof(str));
	else
		format(str, sizeof(str), "%.2f NXTC", pStockShares[playerid]);
	PlayerTextDrawSetString(playerid, pS_InfoTx[playerid][0], str);

	Stock_FormatUSD(total, str, sizeof(str));
	PlayerTextDrawSetString(playerid, pS_InfoTx[playerid][1], str);
	Stock_FormatUSD(float(fee), str, sizeof(str));
	PlayerTextDrawSetString(playerid, pS_InfoTx[playerid][2], str);

	Stock_FormatUSD(price, str, sizeof(str));
	PlayerTextDrawSetString(playerid, pS_PriceTx[playerid], str);
	format(str, sizeof(str), "%.2f", qty);
	PlayerTextDrawSetString(playerid, pS_QtyTx[playerid], str);

	if(pStockSide[playerid] == STOCK_SIDE_BUY)
	{
		PlayerTextDrawColor(playerid, pS_TabBg[playerid][0], 0x00D69A22);
		PlayerTextDrawColor(playerid, pS_TabTx[playerid][0], ST_GREEN);
		PlayerTextDrawColor(playerid, pS_TabBg[playerid][1], ST_PANEL2);
		PlayerTextDrawColor(playerid, pS_TabTx[playerid][1], ST_MUTED);
	}
	else
	{
		PlayerTextDrawColor(playerid, pS_TabBg[playerid][0], ST_PANEL2);
		PlayerTextDrawColor(playerid, pS_TabTx[playerid][0], ST_MUTED);
		PlayerTextDrawColor(playerid, pS_TabBg[playerid][1], 0xFF547022);
		PlayerTextDrawColor(playerid, pS_TabTx[playerid][1], ST_RED);
	}

	for(new i = 0; i < 2; i++)
	{
		if(pStockType[playerid] == i)
		{
			PlayerTextDrawColor(playerid, pS_TypeBg[playerid][i], 0x9974FF33);
			PlayerTextDrawColor(playerid, pS_TypeTx[playerid][i], ST_PURPLE_SOFT);
		}
		else
		{
			PlayerTextDrawColor(playerid, pS_TypeBg[playerid][i], ST_PANEL2);
			PlayerTextDrawColor(playerid, pS_TypeTx[playerid][i], ST_MUTED);
		}
	}

	PlayerTextDrawColor(playerid, pS_SubmitBg[playerid], (pStockSide[playerid] == STOCK_SIDE_BUY) ? ST_GREEN : ST_RED);
	PlayerTextDrawSetString(playerid, pS_SubmitTx[playerid], (pStockSide[playerid] == STOCK_SIDE_BUY) ? "BUY NXTC" : "SELL NXTC");
	PlayerTextDrawColor(playerid, pS_SubmitTx[playerid], (pStockSide[playerid] == STOCK_SIDE_BUY) ? 0x06120EFF : -1);

	for(new r = 0; r < STOCK_MAX_ORDERS; r++)
		Stock_UpdateOrderRow(playerid, r);
	return 1;
}

Stock_PushOrder(playerid, side, Float:price, Float:qty, status)
{
	for(new i = STOCK_MAX_ORDERS - 1; i > 0; i--)
	{
		pStockOrderSide[playerid][i] = pStockOrderSide[playerid][i - 1];
		pStockOrderPrice[playerid][i] = pStockOrderPrice[playerid][i - 1];
		pStockOrderQty[playerid][i] = pStockOrderQty[playerid][i - 1];
		pStockOrderStatus[playerid][i] = pStockOrderStatus[playerid][i - 1];
	}

	pStockOrderSide[playerid][0] = side;
	pStockOrderPrice[playerid][0] = price;
	pStockOrderQty[playerid][0] = qty;
	pStockOrderStatus[playerid][0] = status;
	return 1;
}

Stock_ApplyPercent(playerid, percent)
{
	new Float:price = (pStockType[playerid] == STOCK_TYPE_MARKET) ? gStockPrice : pStockPriceInput[playerid];
	if(price <= 0.0) return 0;

	new Float:maxQty;
	if(pStockSide[playerid] == STOCK_SIDE_BUY)
		maxQty = float(GetPlayerMoney(playerid)) / (price * (1.0 + STOCK_FEE));
	else
		maxQty = pStockShares[playerid];

	pStockQtyInput[playerid] = maxQty * float(percent) / 100.0;
	Stock_UpdatePlayer(playerid);
	return 1;
}

Stock_FillLimit(playerid, idx)
{
	new Float:price = pStockOrderPrice[playerid][idx];
	new Float:qty = pStockOrderQty[playerid][idx];
	new Float:total = price * qty;
	new fee = floatround(total * STOCK_FEE, floatround_ceil);

	if(pStockOrderSide[playerid][idx] == STOCK_SIDE_BUY)
	{
		if(GetPlayerMoney(playerid) < floatround(total) + fee)
		{
			pStockOrderStatus[playerid][idx] = STOCK_ORDER_CANCELLED;
			ShowTDN(playerid, NOTIFICATION_ERROR, "Limit buy dibatalkan: saldo tidak cukup.");
			return 0;
		}

		TakePlayerMoneyEx(playerid, floatround(total) + fee);
		pStockShares[playerid] += qty;
		pStockOrderStatus[playerid][idx] = STOCK_ORDER_FILLED;
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Limit BUY %.2f NXTC terisi di $%.2f.", qty, price));
	}
	else
	{
		if(pStockShares[playerid] < qty)
		{
			pStockOrderStatus[playerid][idx] = STOCK_ORDER_CANCELLED;
			ShowTDN(playerid, NOTIFICATION_ERROR, "Limit sell dibatalkan: NXTC tidak cukup.");
			return 0;
		}

		pStockShares[playerid] -= qty;
		GivePlayerMoneyEx(playerid, floatround(total) - fee);
		pStockOrderStatus[playerid][idx] = STOCK_ORDER_FILLED;
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Limit SELL %.2f NXTC terisi di $%.2f.", qty, price));
	}
	return 1;
}

Stock_MatchOrders()
{
	foreach(new i : Player)
	{
		for(new o = 0; o < STOCK_MAX_ORDERS; o++)
		{
			if(pStockOrderStatus[i][o] != STOCK_ORDER_OPEN) continue;

			if(pStockOrderSide[i][o] == STOCK_SIDE_BUY)
			{
				if(gStockPrice <= pStockOrderPrice[i][o]) Stock_FillLimit(i, o);
			}
			else
			{
				if(gStockPrice >= pStockOrderPrice[i][o]) Stock_FillLimit(i, o);
			}
		}
	}
	return 1;
}

Stock_Submit(playerid)
{
	new Float:qty = pStockQtyInput[playerid];
	if(qty <= 0.0)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah NXTC tidak valid.");

	new Float:price = (pStockType[playerid] == STOCK_TYPE_MARKET) ? gStockPrice : pStockPriceInput[playerid];
	if(price <= 0.0)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Harga tidak valid.");

	new Float:total = qty * price;
	new fee = floatround(total * STOCK_FEE, floatround_ceil);

	if(pStockType[playerid] == STOCK_TYPE_LIMIT)
	{
		if(pStockSide[playerid] == STOCK_SIDE_BUY)
		{
			if(GetPlayerMoney(playerid) < floatround(total) + fee)
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Saldo tidak cukup untuk limit buy ini.");
		}
		else
		{
			if(pStockShares[playerid] < qty)
				return ShowTDN(playerid, NOTIFICATION_ERROR, "NXTC milikmu tidak cukup untuk limit sell ini.");
		}

		Stock_PushOrder(playerid, pStockSide[playerid], price, qty, STOCK_ORDER_OPEN);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Limit order %.2f NXTC dipasang di $%.2f.", qty, price));
		Stock_UpdatePlayer(playerid);
		return 1;
	}

	if(pStockSide[playerid] == STOCK_SIDE_BUY)
	{
		if(GetPlayerMoney(playerid) < floatround(total) + fee)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Saldo tidak cukup untuk order ini.");

		TakePlayerMoneyEx(playerid, floatround(total) + fee);
		pStockShares[playerid] += qty;
		Stock_PushOrder(playerid, STOCK_SIDE_BUY, price, qty, STOCK_ORDER_FILLED);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("BUY %.2f NXTC terisi di $%.2f.", qty, price));
	}
	else
	{
		if(pStockShares[playerid] < qty)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "NXTC milikmu tidak cukup.");

		pStockShares[playerid] -= qty;
		GivePlayerMoneyEx(playerid, floatround(total) - fee);
		Stock_PushOrder(playerid, STOCK_SIDE_SELL, price, qty, STOCK_ORDER_FILLED);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("SELL %.2f NXTC terisi di $%.2f.", qty, price));
	}

	pStockQtyInput[playerid] = 0.0;
	Stock_UpdatePlayer(playerid);
	return 1;
}

Stock_Open(playerid)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum siap untuk melakukan ini.");

	if(pStockOpen[playerid]) return 1;

	pStockOpen[playerid] = true;
	pStockOpenedAt[playerid] = GetTickCount();

	if(pStockPriceInput[playerid] <= 0.0) pStockPriceInput[playerid] = gStockPrice;

	HideHBETD(playerid);
	HideRadioVoiceInfoTD(playerid);
	HideServerNameTD(playerid);
	HideSpeedoTD(playerid);

	for(new i = 0; i < gStockTDCount; i++)
		TextDrawShowForPlayer(playerid, gStockTD[i]);

	for(new i = 0; i < pStockAllCount[playerid]; i++)
		PlayerTextDrawShow(playerid, pStockAll[playerid][i]);

	Stock_UpdateGlobals();
	Stock_UpdatePlayer(playerid);
	Stock_ChartRedraw();

	SelectTextDraw(playerid, 0x9974FFAA);
	return 1;
}

Stock_Close(playerid)
{
	if(!pStockOpen[playerid]) return 0;

	pStockOpen[playerid] = false;

	for(new i = 0; i < pStockAllCount[playerid]; i++)
		PlayerTextDrawHide(playerid, pStockAll[playerid][i]);

	for(new i = 0; i < gStockTDCount; i++)
		TextDrawHideForPlayer(playerid, gStockTD[i]);

	if(gStockCandles)
	{
		for(new i = 0; i < STOCK_CANDLES; i++)
		{
			TextDrawHideForPlayer(playerid, gS_CandleWick[i]);
			TextDrawHideForPlayer(playerid, gS_CandleBody[i]);
		}
	}

	ShowHBETD(playerid);
	ShowRadioVoiceInfoTD(playerid);
	ShowServerNameTD(playerid);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) ShowSpeedoTD(playerid);

	CancelSelectTextDraw(playerid);
	return 1;
}

Stock_SetTimeframe(index)
{
	if(index < 0 || index > 5) return 0;

	gStockTF = index;
	Stock_BuildChart();
	Stock_UpdateTFLabels();
	Stock_ChartRedraw();
	return 1;
}

Stock_ReopenCursor(playerid)
{
	if(pStockOpen[playerid]) SelectTextDraw(playerid, 0x9974FFAA);
	return 1;
}

public Stock_Tick()
{
	Stock_MarketStep();
	Stock_MatchOrders();
	Stock_BuildChart();
	Stock_UpdateGlobals();
	Stock_ChartRedraw();

	foreach(new i : Player)
	{
		if(pStockOpen[i]) Stock_UpdatePlayer(i);
	}
	return 1;
}

Stock_OnClickTextDraw(playerid, Text:clickedid)
{
	if(clickedid == INVALID_TEXT_DRAW)
	{
		if(pStockOpen[playerid])
		{
			if(GetTickCount() - pStockOpenedAt[playerid] < 1000) return 1;
			Stock_Close(playerid);
			return 1;
		}
		return 0;
	}

	if(!pStockOpen[playerid]) return 0;

	for(new i = 0; i < 6; i++)
	{
		if(clickedid == gS_TFChip[i] || clickedid == gS_TFLabel[i])
		{
			Stock_SetTimeframe(i);
			return 1;
		}
	}
	return 0;
}

Stock_OnClickPlayerTD(playerid, PlayerText:clickedid)
{
	if(!pStockOpen[playerid] || clickedid == INVALID_PLAYER_TEXT_DRAW) return 0;

	if(clickedid == pS_Close[playerid])
	{
		Stock_Close(playerid);
		return 1;
	}

	for(new i = 0; i < 2; i++)
	{
		if(clickedid == pS_TabBg[playerid][i] || clickedid == pS_TabTx[playerid][i])
		{
			pStockSide[playerid] = i;
			Stock_UpdatePlayer(playerid);
			return 1;
		}
	}

	for(new i = 0; i < 2; i++)
	{
		if(clickedid == pS_TypeBg[playerid][i] || clickedid == pS_TypeTx[playerid][i])
		{
			pStockType[playerid] = i;
			if(i == STOCK_TYPE_MARKET)
				pStockPriceInput[playerid] = gStockPrice;
			else if(pStockPriceInput[playerid] <= 0.0)
				pStockPriceInput[playerid] = gStockPrice;
			Stock_UpdatePlayer(playerid);
			return 1;
		}
	}

	for(new i = 0; i < 4; i++)
	{
		if(clickedid == pS_QuickBg[playerid][i] || clickedid == pS_QuickTx[playerid][i])
		{
			Stock_ApplyPercent(playerid, (i + 1) * 25);
			return 1;
		}
	}

	if(clickedid == pS_PriceBox[playerid])
	{
		Dialog_Show(playerid, "StockPriceInput", DIALOG_STYLE_INPUT, ""HopePride"HopePride EX "WHITE"- Harga Order",
			"Masukkan harga order (USD):", "Set", "Batal");
		return 1;
	}

	if(clickedid == pS_QtyBox[playerid])
	{
		Dialog_Show(playerid, "StockQtyInput", DIALOG_STYLE_INPUT, ""HopePride"HopePride EX "WHITE"- Jumlah NXTC",
			"Masukkan jumlah NXTC yang ingin di-order:", "Set", "Batal");
		return 1;
	}

	if(clickedid == pS_SubmitBg[playerid] || clickedid == pS_SubmitTx[playerid])
	{
		Stock_Submit(playerid);
		return 1;
	}

	for(new r = 0; r < STOCK_MAX_ORDERS; r++)
	{
		if(clickedid == pS_OrderTx[playerid][r][5] && pStockOrderStatus[playerid][r] == STOCK_ORDER_OPEN)
		{
			pStockOrderStatus[playerid][r] = STOCK_ORDER_CANCELLED;
			Stock_UpdatePlayer(playerid);
			ShowTDN(playerid, NOTIFICATION_INFO, "Order dibatalkan.");
			return 1;
		}
	}
	return 0;
}

YCMD:saham(playerid, params[], help)
{
	#pragma unused params, help
	Stock_Open(playerid);
	return 1;
}

YCMD:stock(playerid, params[], help)
{
	#pragma unused params, help
	Stock_Open(playerid);
	return 1;
}

Dialog:StockPriceInput(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem

	if(!pStockOpen[playerid]) return 1;

	if(!response)
	{
		Stock_ReopenCursor(playerid);
		return 1;
	}

	new Float:value;
	if(sscanf(inputtext, "f", value) || value <= 0.0)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Harga tidak valid.");
		Stock_ReopenCursor(playerid);
		return 1;
	}

	if(value > 1000000.0) value = 1000000.0;

	pStockPriceInput[playerid] = value;
	pStockType[playerid] = STOCK_TYPE_LIMIT;
	Stock_UpdatePlayer(playerid);
	Stock_ReopenCursor(playerid);
	return 1;
}

Dialog:StockQtyInput(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem

	if(!pStockOpen[playerid]) return 1;

	if(!response)
	{
		Stock_ReopenCursor(playerid);
		return 1;
	}

	new Float:value;
	if(sscanf(inputtext, "f", value) || value <= 0.0)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah NXTC tidak valid.");
		Stock_ReopenCursor(playerid);
		return 1;
	}

	pStockQtyInput[playerid] = value;
	Stock_UpdatePlayer(playerid);
	Stock_ReopenCursor(playerid);
	return 1;
}
