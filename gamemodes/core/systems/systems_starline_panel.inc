/*
 * Starline Administration - dashboard panel (textdraw version)
 *
 * Panel memakai GLOBAL TextDraw (bukan PlayerTextDraw) karena slot
 * PlayerTextDraw per pemain sudah hampir penuh. Hanya satu pemain yang
 * boleh membuka panel pada satu waktu agar state halaman tetap konsisten.
 *
 * Command: /starline  (alias /slpanel)
 */

#include <YSI_Coding\y_hooks>

#define SLN_PAGE_DASHBOARD      0
#define SLN_PAGE_PLAYERS        1
#define SLN_PAGE_REPORTS        2
#define SLN_PAGE_DEVELOPER      3
#define SLN_PAGE_ADMIN          4
#define SLN_PAGE_GOODSIDE       5
#define SLN_PAGE_BADSIDE        6
#define SLN_PAGE_WORLD          7
#define SLN_PAGE_FACTION        8
#define SLN_PAGE_VEHICLE        9
#define SLN_PAGE_LOGS           10
#define SLN_PAGE_COUNT          11
#define SLN_NAV_COUNT           11

#define SLN_BOX_MAX             52
#define SLN_ICON_MAX            28
#define SLN_TEXT_MAX            110
#define SLN_LOG_MAX             16

/* chrome indices */
#define SLN_C_BG                0
#define SLN_C_SIDEBAR           1
#define SLN_C_ACTIVE            2
#define SLN_C_VLINE             3
#define SLN_C_TOPBAR            4
#define SLN_C_TOPLINE           5
#define SLN_C_LOGO_BOX          6
#define SLN_C_LOGO_TXT          7
#define SLN_C_BRAND             8
#define SLN_C_BRAND_SUB         9
#define SLN_C_SEC1              10
#define SLN_C_SEC2              11
#define SLN_C_SEC3              12
#define SLN_C_NAVBOX0           13
#define SLN_C_NAVICON0          (SLN_C_NAVBOX0 + SLN_NAV_COUNT)
#define SLN_C_NAVLBL0           (SLN_C_NAVICON0 + SLN_NAV_COUNT)
#define SLN_C_CNT1BOX           (SLN_C_NAVLBL0 + SLN_NAV_COUNT)
#define SLN_C_CNT1              47
#define SLN_C_CNT2BOX           48
#define SLN_C_CNT2              49
#define SLN_C_PDIV              50
#define SLN_C_AVBOX             51
#define SLN_C_AVTXT             52
#define SLN_C_PNAME             53
#define SLN_C_PROLE             54
#define SLN_C_CRUMB1            55
#define SLN_C_CRUMB2            56
#define SLN_C_SDOT              57
#define SLN_C_STXT              58
#define SLN_C_SPILL             59
#define SLN_C_RPILL             60
#define SLN_C_RTXT              61
#define SLN_C_VERSION           62
#define SLN_C_ACTBAR0           63
#define SLN_CHROME_COUNT        (SLN_C_ACTBAR0 + SLN_NAV_COUNT)

/* actions */
#define SLN_ACT_CLOSE           1
#define SLN_ACT_PREV            2
#define SLN_ACT_NEXT            3
#define SLN_ACT_VIEWALL         4
#define SLN_ACT_SEARCH          5
#define SLN_ACT_QUICK           200
#define SLN_ACT_PLAYER          1000
#define SLN_ACT_REPORT          1100
#define SLN_ACT_FEATURE         2000

/* target modes */
#define SLN_TM_ACTIONS          1
#define SLN_TM_GOTO             2
#define SLN_TM_BRING            3
#define SLN_TM_SPEC             4
#define SLN_TM_FREEZE           5
#define SLN_TM_WARN             6
#define SLN_TM_KICK             7
#define SLN_TM_BAN              8
#define SLN_TM_JAIL             9

/* input modes */
#define SLN_IN_HP               1
#define SLN_IN_ARMOR            2
#define SLN_IN_SKIN             3
#define SLN_IN_MONEY            4
#define SLN_IN_WARN             5
#define SLN_IN_KICK             6
#define SLN_IN_JAIL             7
#define SLN_IN_BAN              8
#define SLN_IN_ANNOUNCE         9
#define SLN_IN_STAFF            10
#define SLN_IN_REPORT           11
#define SLN_IN_HOUR             12
#define SLN_IN_VEH              13
#define SLN_IN_SEARCH           14

/* palette */
#define SLN_BG                  0x05070BFF
#define SLN_SIDE                0x0A0F18FF
#define SLN_PANEL               0x0C121CFF
#define SLN_CARD                0x101A28FF
#define SLN_CARD2               0x0A111BFF
#define SLN_LINE                0x1A2231FF
#define SLN_ACCENT              0x7C6CFFFF
#define SLN_ACCENT_SOFT         0xB9AEFFFF
#define SLN_ACCENT_DIM          0x2A2450FF
#define SLN_GREEN               0x43D69BFF
#define SLN_RED                 0xFF6474FF
#define SLN_YELLOW              0xF5BD58FF
#define SLN_BLUE                0x4DA3FFFF
#define SLN_TEXT                0xE9F0F8FF
#define SLN_MUTED               0x8291A5FF
#define SLN_DIM                 0x526276FF

new Text:SlnChrome[SLN_CHROME_COUNT];
new Text:SlnBox[SLN_BOX_MAX];
new Text:SlnIcon[SLN_ICON_MAX];
new Text:SlnText[SLN_TEXT_MAX];

new SlnBoxAct[SLN_BOX_MAX];
new SlnBoxUsed;
new SlnIconUsed;
new SlnTextUsed;

new SlnUser = INVALID_PLAYER_ID;
new bool:pSlnOpen[MAX_PLAYERS];
new pSlnPage[MAX_PLAYERS];
new pSlnPlayerPage[MAX_PLAYERS];
new pSlnTargetID[MAX_PLAYERS];
new pSlnTargetMode[MAX_PLAYERS];
new pSlnInputMode[MAX_PLAYERS];
new pSlnJailMinutes[MAX_PLAYERS];
new pSlnBanDays[MAX_PLAYERS];
new pSlnReportID[MAX_PLAYERS];

new SlnRowMap[16];
new SlnRepMap[8];
new SlnTargetMap[30];
new SlnTargetCount;

new SlnBoot;
new SlnLogTitle[SLN_LOG_MAX][48];
new SlnLogDetail[SLN_LOG_MAX][64];
new SlnLogTime[SLN_LOG_MAX];
new SlnLogHead;
new SlnLogCount;

static const SlnPageName[SLN_PAGE_COUNT][] =
{
	"Dashboard",
	"Player Management",
	"Reports Center",
	"Developer",
	"Admin Tools",
	"Goodside",
	"Badside",
	"World Management",
	"Faction Management",
	"Vehicle Management",
	"System Logs"
};

static const SlnPageSub[SLN_PAGE_COUNT][] =
{
	"Ringkasan operasional server secara real-time.",
	"Kelola seluruh pemain yang terhubung.",
	"Tangani laporan pemain yang masuk.",
	"Perkakas inti, database & resource server.",
	"Aksi administratif cepat untuk staff.",
	"Modul penanganan sisi baik (kepolisian).",
	"Modul penanganan sisi gelap (family).",
	"Kendali cuaca, waktu & wilayah dunia.",
	"Data faction, pangkat & anggota.",
	"Database, editor & pelacak kendaraan.",
	"Riwayat aktivitas panel Starline."
};

static const SlnNavGlyph[SLN_NAV_COUNT][] =
{
	"D", "P", "R", "D", "A", "G", "B", "W", "F", "V", "L"
};

static const SLN_NAV_Y[SLN_NAV_COUNT] =
{
	60, 76, 92, 122, 138, 154, 170, 200, 216, 232, 248
};

static const SlnAdminRanks[9][] =
{
	"PLAYER", "ADMIN I", "ADMIN II", "ADMIN III", "ADMIN IV",
	"MANAGEMENT", "CO FOUNDER", "FOUNDER", "SCRIPTER"
};

static const SlnFactionShort[15][] =
{
	"None", "LSPD", "LSFD", "Pringsewu", "SAGOV", "Bennys", "Uber",
	"DinarBucks", "Fox11", "DriftKing", "JayaAbadi", "SriMersing",
	"BintangKejora", "Federal", "JPJ"
};

static const SlnQuickTitle[6][] =
{
	"Announcement", "Staff Chat", "Go To Player",
	"Reports Center", "Set Weather", "Set Time"
};

static const SlnQuickSub[6][] =
{
	"Broadcast ke semua", "Pesan ke staff", "Teleport ke pemain",
	"Buka daftar report", "Ubah cuaca dunia", "Ubah waktu dunia"
};

static const SlnQuickGlyph[6][] =
{
	"A", "S", "G", "R", "W", "T"
};

static const SlnWeatherIds[7] =
{
	1, 0, 4, 8, 16, 19, 20
};

static const SlnTimeIds[5] =
{
	6, 12, 17, 20, 0
};

static const SlnJailDurs[5] =
{
	5, 15, 30, 60, 120
};

static const SlnBanDurs[4] =
{
	0, 1, 7, 30
};

/* 54 modul fitur: 0-8 developer, 9-17 admin, 18-26 goodside,
 * 27-35 badside, 36-41 world, 42-47 faction, 48-53 vehicle */
static const SlnFeatIcon[][] =
{
	"SV", "DB", "RS", "DC", "PF", "SM", "PM", "BK", "EL",
	"PA", "TP", "SP", "FR", "JL", "AN", "SC", "RC", "AL",
	"PD", "FD", "GV", "SD", "DB", "OP", "RK", "EM", "EV",
	"FL", "SG", "MF", "CT", "TR", "FM", "LG", "RK", "AL",
	"WT", "TM", "IN", "MP", "CP", "AR",
	"FC", "RE", "MR", "FS", "ST", "AP",
	"VD", "VE", "VT", "VO", "VL", "VS"
};

static const SlnFeatTitle[][] =
{
	"Server Info", "Database", "Resources", "Debug Console", "Performance",
	"Script Management", "Permissions", "Backup Data", "Error Logs",
	"Player Actions", "Teleport", "Spectate", "Freeze Player", "Jail Management",
	"Announcement", "Staff Chat", "Report Handling", "Admin List",
	"LSPD Online", "LSFD Online", "Government", "Staff Duty", "Police Database",
	"Operation Reports", "LSPD Ranks", "Emergency Summary", "Evidence Locker",
	"Family List", "Street Gangs", "Mafia Families", "Cartel", "Territory",
	"Family Members", "Family Logs", "Family Ranks", "Alliances",
	"Weather", "World Time", "Interiors", "Mapping", "Checkpoints", "Areas",
	"Faction List", "Rank Editor", "Member Records", "Faction Settings",
	"Statistics", "Applications",
	"Vehicle Database", "Vehicle Editor", "Tracker", "Ownership",
	"Vehicle Logs", "Spawn Vehicle"
};

static const SlnFeatDesc[][] =
{
	"Build, slot & versi mode.", "Status koneksi MySQL.", "Pemakaian entitas server.",
	"Perintah debug server.", "Beban server saat ini.", "Mode & include aktif.",
	"Daftar staff & hak akses.", "Simpan seluruh data server.", "Lihat activity stream.",
	"Kelola pemain online.", "Pindah ke posisi pemain.", "Pantau pemain secara live.",
	"Kunci pergerakan pemain.", "Penjara OOC pemain.", "Broadcast ke seluruh server.",
	"Kirim pesan internal staff.", "Tangani laporan pemain.", "Staff yang sedang bertugas.",
	"Personel kepolisian aktif.", "Personel paramedis aktif.", "Personel pemerintah aktif.",
	"Admin yang sedang duty.", "Akses basis data kepolisian.", "Laporan operasi lapangan.",
	"Struktur pangkat kepolisian.", "Ringkasan keadaan darurat.", "Inventaris barang bukti.",
	"Seluruh family terdaftar.", "Family bertipe Street Gang.", "Family bertipe Mafia.",
	"Family bertipe Cartel.", "Wilayah kekuasaan family.", "Anggota family anda online.",
	"Riwayat aktivitas family.", "Struktur pangkat family.", "Aliansi antar family.",
	"Ubah cuaca seluruh dunia.", "Ubah waktu server.", "Daftar interior aktif.",
	"Informasi mapping server.", "Titik checkpoint aktif.", "Zona & wilayah server.",
	"Seluruh faction & personel.", "Atur pangkat faction.", "Anggota faction anda.",
	"Konfigurasi faction.", "Statistik faction server.", "Lamaran anggota baru.",
	"Data seluruh kendaraan.", "Edit kendaraan terdekat.", "Lacak kendaraan pemain.",
	"Kepemilikan kendaraan.", "Riwayat aktivitas kendaraan.", "Spawn kendaraan admin."
};

/* forwards */
forward Sln_Render(playerid);
forward Sln_Return(playerid);
forward Sln_GotoPage(playerid, page);
forward Sln_Close(playerid);
forward Sln_CountFactionEx(fid);
forward Sln_CountFactionPersonnel();

/* ------------------------------------------------------------------ */
/* textdraw helpers                                                    */
/* ------------------------------------------------------------------ */

Text:Sln_MakeBox(Float:x, Float:y, Float:w, Float:h, color)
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
	return td;
}

Text:Sln_MakeText(Float:x, Float:y, const str[], color, font, Float:sx, Float:sy, align)
{
	new Text:td = TextDrawCreate(x, y, str);
	TextDrawLetterSize(td, sx, sy);
	TextDrawAlignment(td, align);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, font);
	TextDrawSetProportional(td, 1);
	return td;
}

Sln_AddBox(Float:x, Float:y, Float:w, Float:h, color, action)
{
	if(SlnBoxUsed >= SLN_BOX_MAX) return 0;

	new Text:td = TextDrawCreate(x, y, "LD_SPAC:white");

	TextDrawTextSize(td, w, h);
	TextDrawAlignment(td, 1);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, 4);
	TextDrawSetProportional(td, 1);
	TextDrawSetSelectable(td, action != 0);

	SlnBox[SlnBoxUsed] = td;
	SlnBoxAct[SlnBoxUsed] = action;
	SlnBoxUsed++;
	return 1;
}

Sln_AddIcon(Float:x, Float:y, const glyph[], color, Float:sx, Float:sy)
{
	if(SlnIconUsed >= SLN_ICON_MAX) return 0;

	new Text:td = TextDrawCreate(x, y, glyph);

	TextDrawColor(td, color);
	TextDrawFont(td, 2);
	TextDrawLetterSize(td, sx, sy);
	TextDrawAlignment(td, 2);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawSetProportional(td, 1);
	TextDrawSetSelectable(td, false);

	SlnIcon[SlnIconUsed] = td;
	SlnIconUsed++;
	return 1;
}

Sln_AddText(Float:x, Float:y, const str[], color, font, Float:sx, Float:sy, align)
{
	if(SlnTextUsed >= SLN_TEXT_MAX) return 0;

	new Text:td = TextDrawCreate(x, y, str);

	TextDrawLetterSize(td, sx, sy);
	TextDrawAlignment(td, align);
	TextDrawColor(td, color);
	TextDrawSetShadow(td, 0);
	TextDrawSetOutline(td, 0);
	TextDrawBackgroundColor(td, 255);
	TextDrawFont(td, font);
	TextDrawSetProportional(td, 1);
	TextDrawSetSelectable(td, false);

	SlnText[SlnTextUsed] = td;
	SlnTextUsed++;
	return 1;
}

Sln_ResetPools(playerid)
{
	#pragma unused playerid

	for(new i; i < SlnBoxUsed; i++) TextDrawDestroy(SlnBox[i]);
	for(new i; i < SlnIconUsed; i++) TextDrawDestroy(SlnIcon[i]);
	for(new i; i < SlnTextUsed; i++) TextDrawDestroy(SlnText[i]);

	SlnBoxUsed = 0;
	SlnIconUsed = 0;
	SlnTextUsed = 0;
}

Sln_ShowPools(playerid)
{
	for(new i; i < SlnBoxUsed; i++) TextDrawShowForPlayer(playerid, SlnBox[i]);
	for(new i; i < SlnIconUsed; i++) TextDrawShowForPlayer(playerid, SlnIcon[i]);
	for(new i; i < SlnTextUsed; i++) TextDrawShowForPlayer(playerid, SlnText[i]);
}

Sln_ChromeShow(playerid)
{
	for(new i; i < SLN_CHROME_COUNT; i++) TextDrawShowForPlayer(playerid, SlnChrome[i]);
}

Sln_ChromeHide(playerid)
{
	for(new i; i < SLN_CHROME_COUNT; i++) TextDrawHideForPlayer(playerid, SlnChrome[i]);
}

/* ------------------------------------------------------------------ */
/* misc helpers                                                        */
/* ------------------------------------------------------------------ */

Sln_CanUse(playerid)
{
	return (AccountData[playerid][pAdmin] > 0 || AccountData[playerid][pWitch]);
}

Sln_RankName(level)
{
	new buf[20];

	if(level < 0) level = 0;
	if(level > 8) level = 8;

	format(buf, sizeof(buf), "%s", SlnAdminRanks[level]);
	return buf;
}

Sln_FactionName(fid)
{
	new buf[24];

	if(fid < 0 || fid > 14) fid = 0;

	format(buf, sizeof(buf), "%s", SlnFactionShort[fid]);
	return buf;
}

Sln_CountPlayers()
{
	new count;

	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn]) count++;
	}
	return count;
}

Sln_CountStaff()
{
	new count;

	foreach(new i : Player)
	{
		if(AccountData[i][pAdmin] > 0 && AccountData[i][pAdminDuty]) count++;
	}
	return count;
}

Sln_CountReports()
{
	new count;

	foreach(new i : Reports)
	{
		if(ReportData[i][rID] != -1) count++;
	}
	return count;
}

Sln_ClockTime(time, dest[], size)
{
	new hh = (time / 3600) % 24;
	new mm = (time / 60) % 60;

	format(dest, size, "%02d:%02d", hh, mm);
}

Sln_Log(const title[], const detail[])
{
	new slot = SlnLogHead;

	format(SlnLogTitle[slot], sizeof(SlnLogTitle[]), "%s", title);
	format(SlnLogDetail[slot], sizeof(SlnLogDetail[]), "%s", detail);
	SlnLogTime[slot] = gettime();
	SlnLogHead = (SlnLogHead + 1) % SLN_LOG_MAX;

	if(SlnLogCount < SLN_LOG_MAX) SlnLogCount++;
}

Sln_Exec(playerid, const cmd[])
{
	Command_ReProcess(playerid, cmd, 0);
	return 1;
}

Sln_Execf(playerid, const fmt[], {Float,_}:...)
{
	new cmd[192];

	va_format(cmd, sizeof(cmd), fmt, va_start<2>);
	return Sln_Exec(playerid, cmd);
}

Sln_ShowInfo(playerid, title[], body[])
{
    Dialog_Show(playerid, "SlnInfo", DIALOG_STYLE_MSGBOX, title, body, "Tutup", "");
    return 1;
}

/* ------------------------------------------------------------------ */
/* text builders                                                       */
/* ------------------------------------------------------------------ */

Sln_StaffListText(dest[], size)
{
	new count;

	dest[0] = EOS;

	foreach(new i : Player)
	{
		if(AccountData[i][pAdmin] > 0 || AccountData[i][pWitch])
		{
			format(dest, size, "%s%s (%d) - %s%s\n", dest, AccountData[i][pName], i,
				Sln_RankName(AccountData[i][pAdmin]),
				AccountData[i][pAdminDuty] ? " [DUTY]" : "");
			if(++count >= 10) break;
		}
	}

	if(count == 0) format(dest, size, "Tidak ada staff yang terhubung.");
}

Sln_FactionListText(dest[], size)
{
	new count;

	dest[0] = EOS;

	for(new f = 1; f < 15; f++)
	{
		new online;

		foreach(new i : Player)
		{
			if(AccountData[i][IsLoggedIn] && AccountData[i][pFaction] == f) online++;
		}

		if(online > 0)
		{
			format(dest, size, "%s%s: %d online\n", dest, SlnFactionShort[f], online);
			count++;
		}
	}

	if(count == 0) format(dest, size, "Belum ada personel faction yang online.");
}

Sln_FactionMembersText(dest[], size, fid)
{
	new count;

	dest[0] = EOS;

	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn] && AccountData[i][pFaction] == fid)
		{
			format(dest, size, "%s%s (%d) - %s\n", dest, AccountData[i][pName], i, GetRankName(i));
			if(++count >= 10) break;
		}
	}

	if(count == 0) format(dest, size, "Tidak ada anggota faction yang online.");
}

Sln_FamilyListText(dest[], size, const type[])
{
	new count;

	dest[0] = EOS;

	foreach(new i : Fams)
	{
		if(isnull(type) || !strcmp(FamilyData[i][famType], type, true))
		{
			if(count >= 8) break;
			format(dest, size, "%s#%d %s (%s)\n", dest, i, FamilyData[i][famName], FamilyData[i][famType]);
			count++;
		}
	}

	if(count == 0) format(dest, size, "Tidak ada family pada kategori ini.");
}

Sln_FamilyMembersText(dest[], size, famid)
{
	new count;

	dest[0] = EOS;

	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn] && AccountData[i][pFamily] == famid)
		{
			format(dest, size, "%s%s (%d) - %s\n", dest, AccountData[i][pName], i, GetFamilyRankName(i));
			if(++count >= 10) break;
		}
	}

	if(count == 0) format(dest, size, "Tidak ada anggota family yang online.");
}

/* ------------------------------------------------------------------ */
/* static textdraw creation                                            */
/* ------------------------------------------------------------------ */

CreateStarlineTD()
{
	SlnBoot = gettime();

	SlnChrome[SLN_C_BG] = Sln_MakeBox(0.0, 0.0, 640.0, 480.0, SLN_BG);
	SlnChrome[SLN_C_SIDEBAR] = Sln_MakeBox(0.0, 0.0, 148.0, 480.0, SLN_SIDE);
	SlnChrome[SLN_C_ACTIVE] = Sln_MakeBox(7.0, 58.0, 134.0, 16.0, 0x151A2CFF);
	SlnChrome[SLN_C_VLINE] = Sln_MakeBox(148.0, 0.0, 1.0, 480.0, SLN_LINE);
	SlnChrome[SLN_C_TOPBAR] = Sln_MakeBox(149.0, 0.0, 491.0, 32.0, 0x080D15FF);
	SlnChrome[SLN_C_TOPLINE] = Sln_MakeBox(149.0, 32.0, 491.0, 1.0, SLN_LINE);
	SlnChrome[SLN_C_LOGO_BOX] = Sln_MakeBox(10.0, 10.0, 24.0, 24.0, SLN_ACCENT_DIM);
	SlnChrome[SLN_C_LOGO_TXT] = Sln_MakeText(22.0, 15.0, "S", SLN_ACCENT_SOFT, 2, 0.26, 1.00, 2);
	SlnChrome[SLN_C_BRAND] = Sln_MakeText(40.0, 8.0, "STARLINE", SLN_TEXT, 2, 0.24, 1.05, 1);
	SlnChrome[SLN_C_BRAND_SUB] = Sln_MakeText(40.0, 22.0, "ADMINISTRATION", SLN_DIM, 1, 0.085, 0.45, 1);
	SlnChrome[SLN_C_SEC1] = Sln_MakeText(12.0, 45.0, "MAIN", SLN_DIM, 1, 0.095, 0.48, 1);
	SlnChrome[SLN_C_SEC2] = Sln_MakeText(12.0, 110.0, "OPERATIONS", SLN_DIM, 1, 0.095, 0.48, 1);
	SlnChrome[SLN_C_SEC3] = Sln_MakeText(12.0, 188.0, "MANAGEMENT", SLN_DIM, 1, 0.095, 0.48, 1);

	for(new i; i < SLN_NAV_COUNT; i++)
	{
		SlnChrome[SLN_C_NAVBOX0 + i] = Sln_MakeBox(7.0, float(SLN_NAV_Y[i]), 134.0, 14.0, 0x0D141FFF);
		TextDrawSetSelectable(SlnChrome[SLN_C_NAVBOX0 + i], true);
		SlnChrome[SLN_C_NAVICON0 + i] = Sln_MakeText(20.0, float(SLN_NAV_Y[i]) + 3.5, SlnNavGlyph[i], SLN_DIM, 2, 0.17, 0.70, 2);
		SlnChrome[SLN_C_NAVLBL0 + i] = Sln_MakeText(30.0, float(SLN_NAV_Y[i]) + 3.5, SlnPageName[i], SLN_MUTED, 1, 0.125, 0.62, 1);
	}

	SlnChrome[SLN_C_CNT1BOX] = Sln_MakeBox(116.0, 79.0, 18.0, 9.0, 0x1D2A3EFF);
	SlnChrome[SLN_C_CNT1] = Sln_MakeText(125.0, 80.0, "0", SLN_ACCENT_SOFT, 1, 0.095, 0.46, 2);
	SlnChrome[SLN_C_CNT2BOX] = Sln_MakeBox(116.0, 95.0, 18.0, 9.0, 0x1D2A3EFF);
	SlnChrome[SLN_C_CNT2] = Sln_MakeText(125.0, 96.0, "0", SLN_ACCENT_SOFT, 1, 0.095, 0.46, 2);
	SlnChrome[SLN_C_PDIV] = Sln_MakeBox(12.0, 428.0, 124.0, 1.0, SLN_LINE);
	SlnChrome[SLN_C_AVBOX] = Sln_MakeBox(12.0, 438.0, 20.0, 20.0, SLN_ACCENT_DIM);
	SlnChrome[SLN_C_AVTXT] = Sln_MakeText(22.0, 442.0, "A", SLN_ACCENT_SOFT, 2, 0.20, 0.80, 2);
	SlnChrome[SLN_C_PNAME] = Sln_MakeText(38.0, 436.0, "Player", SLN_TEXT, 1, 0.115, 0.60, 1);
	SlnChrome[SLN_C_PROLE] = Sln_MakeText(38.0, 446.0, "PLAYER", SLN_DIM, 1, 0.095, 0.48, 1);
	SlnChrome[SLN_C_CRUMB1] = Sln_MakeText(160.0, 11.0, "STARLINE /", SLN_DIM, 1, 0.105, 0.55, 1);
	SlnChrome[SLN_C_CRUMB2] = Sln_MakeText(210.0, 11.0, "Dashboard", SLN_TEXT, 1, 0.105, 0.55, 1);
	SlnChrome[SLN_C_SPILL] = Sln_MakeBox(452.0, 8.0, 84.0, 18.0, 0x0F1B2BFF);
	SlnChrome[SLN_C_SDOT] = Sln_MakeBox(458.0, 15.0, 4.0, 4.0, SLN_GREEN);
	SlnChrome[SLN_C_STXT] = Sln_MakeText(465.0, 14.0, "SERVER ONLINE", SLN_GREEN, 1, 0.09, 0.46, 1);
	SlnChrome[SLN_C_RPILL] = Sln_MakeBox(540.0, 8.0, 92.0, 18.0, 0x171327FF);
	SlnChrome[SLN_C_RTXT] = Sln_MakeText(586.0, 12.5, "ADMIN", SLN_ACCENT_SOFT, 1, 0.095, 0.48, 2);
	SlnChrome[SLN_C_VERSION] = Sln_MakeText(140.0, 464.0, "v1.0", SLN_DIM, 1, 0.085, 0.44, 3);

	SlnChrome[SLN_C_ACTIVE] = Sln_MakeBox(0.0, 0.0, 1.0, 1.0, 0x00000000);

	for(new i; i < SLN_NAV_COUNT; i++)
	{
		SlnChrome[SLN_C_ACTBAR0 + i] = Sln_MakeBox(7.0, float(SLN_NAV_Y[i]) - 2.0, 3.0, 18.0, SLN_ACCENT);
	}
}

/* ------------------------------------------------------------------ */
/* chrome update                                                       */
/* ------------------------------------------------------------------ */

Sln_ChromeUpdate(playerid)
{
	new page = pSlnPage[playerid];
	new str[64];

	TextDrawSetString(SlnChrome[SLN_C_CRUMB2], SlnPageName[page]);

	for(new i; i < SLN_NAV_COUNT; i++)
	{
		TextDrawColor(SlnChrome[SLN_C_NAVICON0 + i], (i == page) ? SLN_ACCENT : SLN_DIM);
		TextDrawColor(SlnChrome[SLN_C_NAVLBL0 + i], (i == page) ? SLN_TEXT : SLN_MUTED);

		if(i == page)
		{
			TextDrawShowForPlayer(playerid, SlnChrome[SLN_C_ACTBAR0 + i]);
		}
		else
		{
			TextDrawHideForPlayer(playerid, SlnChrome[SLN_C_ACTBAR0 + i]);
		}
	}

	format(str, sizeof(str), "%d", Sln_CountPlayers());
	TextDrawSetString(SlnChrome[SLN_C_CNT1], str);

	format(str, sizeof(str), "%d", Sln_CountReports());
	TextDrawSetString(SlnChrome[SLN_C_CNT2], str);

	format(str, sizeof(str), "%s", AccountData[playerid][pName]);
	TextDrawSetString(SlnChrome[SLN_C_PNAME], str);

	format(str, sizeof(str), "%s", Sln_RankName(AccountData[playerid][pAdmin]));
	TextDrawSetString(SlnChrome[SLN_C_PROLE], str);

	format(str, sizeof(str), "%s", Sln_RankName(AccountData[playerid][pAdmin]));
	TextDrawSetString(SlnChrome[SLN_C_RTXT], str);

	if(AccountData[playerid][pName][0] != EOS)
	{
		format(str, sizeof(str), "%c", AccountData[playerid][pName][0]);
		TextDrawSetString(SlnChrome[SLN_C_AVTXT], str);
	}
	else
	{
		TextDrawSetString(SlnChrome[SLN_C_AVTXT], "A");
	}
}

/* ------------------------------------------------------------------ */
/* page header                                                         */
/* ------------------------------------------------------------------ */

Sln_DrawHeader(playerid, page)
{
	new str[32];
	new y, m, d;

	#pragma unused playerid

	getdate(y, m, d);
	format(str, sizeof(str), "%02d/%02d/%04d", d, m, y);

	Sln_AddText(162.0, 42.0, SlnPageName[page], SLN_TEXT, 2, 0.38, 1.42, 1);
	Sln_AddText(162.0, 61.0, SlnPageSub[page], SLN_MUTED, 1, 0.115, 0.58, 1);
	Sln_AddText(628.0, 44.0, str, SLN_MUTED, 1, 0.105, 0.55, 3);
}

/* ------------------------------------------------------------------ */
/* dashboard                                                           */
/* ------------------------------------------------------------------ */

Sln_StatCard(Float:x, const label[], const value[], const sub[], color)
{
	Sln_AddBox(x, 112.0, 114.0, 40.0, SLN_CARD, 0);
	Sln_AddBox(x, 112.0, 2.0, 40.0, color, 0);
	Sln_AddText(x + 10.0, 116.0, label, SLN_MUTED, 1, 0.100, 0.54, 1);
	Sln_AddText(x + 10.0, 123.5, value, SLN_TEXT, 2, 0.38, 1.35, 1);
	Sln_AddText(x + 10.0, 141.0, sub, SLN_DIM, 1, 0.092, 0.48, 1);
}

Sln_DrawPlayerRow(Float:x, Float:w, Float:y, row, targetid)
{
	new str[96];

	Sln_AddBox(x, y, w, 16.0, (row % 2 == 0) ? SLN_CARD2 : SLN_PANEL, SLN_ACT_PLAYER + row);
	SlnRowMap[row] = targetid;

	if(targetid == INVALID_PLAYER_ID)
	{
		Sln_AddText(x + 10.0, y + 5.0, "-", SLN_DIM, 1, 0.12, 0.60, 1);
		return 1;
	}

	Sln_AddBox(x + 4.0, y + 6.0, 3.0, 3.0, SLN_GREEN, 0);
	Sln_AddText(x + 10.0, y + 5.0, AccountData[targetid][pName], SLN_TEXT, 1, 0.12, 0.60, 1);

	format(str, sizeof(str), "%d", targetid);
	Sln_AddText(x + 182.0, y + 5.0, str, SLN_MUTED, 1, 0.11, 0.55, 1);

	format(str, sizeof(str), "Lv %d", AccountData[targetid][pLevel]);
	Sln_AddText(x + 224.0, y + 5.0, str, SLN_MUTED, 1, 0.11, 0.55, 1);

	Sln_AddText(x + 260.0, y + 5.0, Sln_FactionName(AccountData[targetid][pFaction]), SLN_MUTED, 1, 0.11, 0.55, 1);

	Sln_AddText(x + 350.0, y + 5.0, "ONLINE", SLN_GREEN, 1, 0.10, 0.50, 1);
	Sln_AddText(x + w - 4.0, y + 5.0, "MANAGE >", SLN_ACCENT_SOFT, 1, 0.10, 0.50, 3);
	return 1;
}

Sln_RenderDashboard(playerid)
{
	new str[128];
	new t, up, uh, um;
	new row, activity;

	Sln_DrawHeader(playerid, SLN_PAGE_DASHBOARD);

	/* banner */
	Sln_AddBox(162.0, 74.0, 470.0, 32.0, 0x0F1A2DFF, 0);
	Sln_AddBox(162.0, 74.0, 3.0, 32.0, SLN_ACCENT, 0);
	format(str, sizeof(str), "Selamat datang, %s.", AccountData[playerid][pName]);
	Sln_AddText(174.0, 79.0, str, SLN_TEXT, 2, 0.16, 0.80, 1);
	format(str, sizeof(str), "Anda masuk sebagai %s - Starline Control Panel.", Sln_RankName(AccountData[playerid][pAdmin]));
	Sln_AddText(174.0, 92.0, str, SLN_MUTED, 1, 0.095, 0.48, 1);

	Sln_AddBox(556.0, 82.0, 68.0, 16.0, 0x12261FFF, 0);
	Sln_AddText(590.0, 85.5, AccountData[playerid][pAdminDuty] ? "ON DUTY" : "OFF DUTY",
		AccountData[playerid][pAdminDuty] ? SLN_GREEN : SLN_YELLOW, 1, 0.095, 0.46, 2);

	/* stat cards */
	t = gettime();
	up = t - SlnBoot;
	if(up < 0) up = 0;
	uh = up / 3600;
	um = (up / 60) % 60;

	format(str, sizeof(str), "%d/%d", Sln_CountPlayers(), MAX_PLAYERS);
	Sln_StatCard(162.0, "PLAYERS ONLINE", str, "warga terhubung", SLN_ACCENT);

	format(str, sizeof(str), "%d", Sln_CountReports());
	Sln_StatCard(280.0, "ACTIVE REPORTS", str, "menunggu respon", SLN_YELLOW);

	format(str, sizeof(str), "%d", Sln_CountStaff());
	Sln_StatCard(398.0, "STAFF ON DUTY", str, "admin bertugas", SLN_GREEN);

	format(str, sizeof(str), "%dh %dm", uh, um);
	Sln_StatCard(516.0, "SERVER UPTIME", str, "sejak restart", SLN_BLUE);

	/* quick actions */
	Sln_AddBox(162.0, 158.0, 282.0, 136.0, SLN_PANEL, 0);
	Sln_AddText(172.0, 163.0, "QUICK ACTIONS", SLN_ACCENT, 1, 0.105, 0.55, 1);

	for(new i; i < 6; i++)
	{
		new Float:bx = 170.0 + (i % 2) * 140.0;
		new Float:by = 178.0 + (i / 2) * 36.0;

		Sln_AddBox(bx, by, 132.0, 30.0, SLN_CARD, SLN_ACT_QUICK + i);
		Sln_AddIcon(bx + 14.0, by + 13.0, SlnQuickGlyph[i], SLN_ACCENT_SOFT, 0.20, 0.82);
		Sln_AddText(bx + 26.0, by + 6.0, SlnQuickTitle[i], SLN_TEXT, 1, 0.115, 0.58, 1);
		Sln_AddText(bx + 26.0, by + 17.0, SlnQuickSub[i], SLN_DIM, 1, 0.088, 0.46, 1);
	}

	/* activity */
	Sln_AddBox(450.0, 158.0, 182.0, 136.0, SLN_PANEL, 0);
	Sln_AddText(458.0, 163.0, "RECENT ACTIVITY", SLN_ACCENT, 1, 0.105, 0.55, 1);
	Sln_AddBox(458.0, 175.0, 166.0, 1.0, SLN_LINE, 0);

	activity = SlnLogCount < 4 ? SlnLogCount : 4;

	if(activity == 0)
	{
		Sln_AddText(458.0, 190.0, "Belum ada aktivitas.", SLN_DIM, 1, 0.10, 0.50, 1);
	}
	else
	{
		for(new i; i < activity; i++)
		{
			new idx = (SlnLogHead - 1 - i + SLN_LOG_MAX) % SLN_LOG_MAX;
			new Float:ly = 182.0 + i * 25.0;

			Sln_AddBox(458.0, ly + 4.0, 3.0, 3.0, (i % 2 == 0) ? SLN_GREEN : SLN_ACCENT, 0);
			Sln_AddText(466.0, ly, SlnLogTitle[idx], SLN_TEXT, 1, 0.098, 0.50, 1);
			Sln_AddText(466.0, ly + 9.0, SlnLogDetail[idx], SLN_DIM, 1, 0.082, 0.42, 1);

			Sln_ClockTime(SlnLogTime[idx], str, sizeof(str));
			Sln_AddText(624.0, ly, str, SLN_DIM, 1, 0.082, 0.42, 3);
		}
	}

	/* online players */
	Sln_AddBox(162.0, 300.0, 470.0, 172.0, SLN_PANEL, 0);
	Sln_AddText(172.0, 305.0, "ONLINE PLAYERS", SLN_ACCENT, 1, 0.105, 0.55, 1);
	Sln_AddBox(562.0, 303.0, 64.0, 12.0, SLN_CARD, SLN_ACT_VIEWALL);
	Sln_AddText(594.0, 305.0, "VIEW ALL", SLN_ACCENT_SOFT, 1, 0.09, 0.46, 2);
	Sln_AddBox(170.0, 316.0, 454.0, 14.0, SLN_CARD2, SLN_ACT_SEARCH);
	Sln_AddText(176.0, 319.0, "Cari nama pemain...", SLN_DIM, 1, 0.10, 0.50, 1);

	Sln_AddText(172.0, 334.0, "PLAYER", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(352.0, 334.0, "ID", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(386.0, 334.0, "LEVEL", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(422.0, 334.0, "FACTION", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(512.0, 334.0, "STATUS", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(620.0, 334.0, "ACTION", SLN_DIM, 1, 0.09, 0.46, 3);
	Sln_AddBox(170.0, 344.0, 454.0, 1.0, SLN_LINE, 0);

	for(new i; i < 5; i++) SlnRowMap[i] = INVALID_PLAYER_ID;

	row = 0;
	foreach(new i : Player)
	{
		if(!AccountData[i][IsLoggedIn]) continue;
		if(row >= 5) break;

		Sln_DrawPlayerRow(170.0, 454.0, 350.0 + row * 18.0, row, i);
		row++;
	}

	for(new i = row; i < 5; i++)
	{
		Sln_AddBox(170.0, 350.0 + i * 18.0, 454.0, 16.0, SLN_CARD2, 0);
	}

	format(str, sizeof(str), "Menampilkan %d dari %d pemain online.", row, Sln_CountPlayers());
	Sln_AddText(172.0, 452.0, str, SLN_DIM, 1, 0.09, 0.46, 1);
}

/* ------------------------------------------------------------------ */
/* players page                                                        */
/* ------------------------------------------------------------------ */

Sln_RenderPlayers(playerid)
{
	new str[96];
	new total, pages, page, skip, row;

	total = Sln_CountPlayers();
	pages = (total + 9) / 10;
	if(pages < 1) pages = 1;

	if(pSlnPlayerPage[playerid] < 0) pSlnPlayerPage[playerid] = 0;
	if(pSlnPlayerPage[playerid] > pages - 1) pSlnPlayerPage[playerid] = pages - 1;

	page = pSlnPlayerPage[playerid];
	skip = page * 10;

	Sln_DrawHeader(playerid, SLN_PAGE_PLAYERS);

	format(str, sizeof(str), "%d online", total);
	Sln_AddText(628.0, 44.0, str, SLN_GREEN, 1, 0.105, 0.55, 3);

	Sln_AddBox(162.0, 78.0, 470.0, 15.0, SLN_CARD2, SLN_ACT_SEARCH);
	Sln_AddText(168.0, 80.5, "Cari pemain berdasarkan nama...", SLN_DIM, 1, 0.10, 0.50, 1);

	Sln_AddText(172.0, 99.0, "PLAYER", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(250.0, 99.0, "ID", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(300.0, 99.0, "LEVEL", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(360.0, 99.0, "FACTION", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(470.0, 99.0, "MONEY", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(620.0, 99.0, "ACTION", SLN_DIM, 1, 0.09, 0.46, 3);
	Sln_AddBox(162.0, 109.0, 470.0, 1.0, SLN_LINE, 0);

	for(new i; i < 16; i++) SlnRowMap[i] = INVALID_PLAYER_ID;

	row = 0;
	foreach(new i : Player)
	{
		if(!AccountData[i][IsLoggedIn]) continue;
		if(skip > 0)
		{
			skip--;
			continue;
		}
		if(row >= 10) break;

		new Float:ry = 118.0 + row * 24.0;

		Sln_AddBox(162.0, ry, 470.0, 22.0, (row % 2 == 0) ? SLN_CARD2 : SLN_PANEL, SLN_ACT_PLAYER + row);
		SlnRowMap[row] = i;

		Sln_AddBox(168.0, ry + 9.0, 3.0, 3.0, SLN_GREEN, 0);
		Sln_AddText(176.0, ry + 6.0, AccountData[i][pName], SLN_TEXT, 1, 0.12, 0.60, 1);

		format(str, sizeof(str), "%d", i);
		Sln_AddText(250.0, ry + 6.0, str, SLN_MUTED, 1, 0.11, 0.55, 1);

		format(str, sizeof(str), "Lv %d", AccountData[i][pLevel]);
		Sln_AddText(300.0, ry + 6.0, str, SLN_MUTED, 1, 0.11, 0.55, 1);

		Sln_AddText(360.0, ry + 6.0, Sln_FactionName(AccountData[i][pFaction]), SLN_MUTED, 1, 0.11, 0.55, 1);

		format(str, sizeof(str), "$%s", FormatMoney(AccountData[i][pMoney]));
		Sln_AddText(470.0, ry + 6.0, str, SLN_GREEN, 1, 0.11, 0.55, 1);

		Sln_AddText(620.0, ry + 6.0, "MANAGE >", SLN_ACCENT_SOFT, 1, 0.10, 0.50, 3);

		row++;
	}

	if(row == 0)
	{
		Sln_AddText(300.0, 200.0, "Tidak ada pemain pada halaman ini.", SLN_DIM, 1, 0.11, 0.55, 2);
	}

	if(page > 0)
	{
		Sln_AddBox(162.0, 370.0, 64.0, 18.0, SLN_CARD, SLN_ACT_PREV);
		Sln_AddText(194.0, 374.0, "< PREV", SLN_TEXT, 1, 0.10, 0.50, 2);
	}

	if(page < pages - 1)
	{
		Sln_AddBox(568.0, 370.0, 64.0, 18.0, SLN_CARD, SLN_ACT_NEXT);
		Sln_AddText(600.0, 374.0, "NEXT >", SLN_TEXT, 1, 0.10, 0.50, 2);
	}

	format(str, sizeof(str), "Halaman %d dari %d", page + 1, pages);
	Sln_AddText(397.0, 374.0, str, SLN_MUTED, 1, 0.105, 0.55, 2);

	Sln_AddText(162.0, 400.0, "Klik baris pemain untuk membuka menu aksi.", SLN_DIM, 1, 0.095, 0.48, 1);
}

/* ------------------------------------------------------------------ */
/* reports page                                                        */
/* ------------------------------------------------------------------ */

Sln_RenderReports(playerid)
{
	new str[160];
	new count, row;

	count = Sln_CountReports();

	Sln_DrawHeader(playerid, SLN_PAGE_REPORTS);

	Sln_AddBox(162.0, 78.0, 470.0, 26.0, 0x1A1620FF, 0);
	Sln_AddBox(162.0, 78.0, 3.0, 26.0, SLN_YELLOW, 0);
	format(str, sizeof(str), "%d laporan aktif menunggu respon staff.", count);
	Sln_AddText(174.0, 85.0, str, SLN_TEXT, 1, 0.115, 0.58, 1);

	Sln_AddText(172.0, 112.0, "ID", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(220.0, 112.0, "REPORTER", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(330.0, 112.0, "REASON", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(520.0, 112.0, "STATUS", SLN_DIM, 1, 0.09, 0.46, 1);
	Sln_AddText(620.0, 112.0, "ACTION", SLN_DIM, 1, 0.09, 0.46, 3);
	Sln_AddBox(162.0, 122.0, 470.0, 1.0, SLN_LINE, 0);

	for(new i; i < 8; i++) SlnRepMap[i] = -1;

	row = 0;
	foreach(new i : Reports)
	{
		if(row >= 6) break;

		new Float:ry = 128.0 + row * 30.0;
		new reporter = ReportData[i][rPlayer];

		Sln_AddBox(162.0, ry, 470.0, 28.0, (row % 2 == 0) ? SLN_CARD2 : SLN_PANEL, 0);
		SlnRepMap[row] = i;

		format(str, sizeof(str), "#%d", i);
		Sln_AddText(172.0, ry + 9.0, str, SLN_ACCENT_SOFT, 1, 0.115, 0.58, 1);

		format(str, sizeof(str), "%s (%d)", AccountData[reporter][pName], reporter);
		Sln_AddText(220.0, ry + 9.0, str, SLN_TEXT, 1, 0.11, 0.55, 1);

		format(str, sizeof(str), "%.48s", ReportData[i][rText]);
		Sln_AddText(330.0, ry + 9.0, str, SLN_MUTED, 1, 0.10, 0.50, 1);

		Sln_AddText(520.0, ry + 9.0, "WAITING", SLN_YELLOW, 1, 0.095, 0.46, 1);

		Sln_AddBox(560.0, ry + 6.0, 62.0, 16.0, SLN_ACCENT_DIM, SLN_ACT_REPORT + row);
		Sln_AddText(591.0, ry + 9.5, "RESPON", SLN_ACCENT_SOFT, 1, 0.095, 0.46, 2);

		row++;
	}

	if(row == 0)
	{
		Sln_AddText(300.0, 180.0, "Tidak ada laporan aktif saat ini.", SLN_DIM, 1, 0.11, 0.55, 2);
	}

	Sln_AddText(162.0, 320.0, "Klik RESPON untuk menanggapi, teleport ke pelapor, atau menutup report.", SLN_DIM, 1, 0.095, 0.48, 1);
}

/* ------------------------------------------------------------------ */
/* feature pages                                                       */
/* ------------------------------------------------------------------ */

Sln_FeatureStart(page)
{
	switch(page)
	{
		case SLN_PAGE_ADMIN: return 9;
		case SLN_PAGE_GOODSIDE: return 18;
		case SLN_PAGE_BADSIDE: return 27;
		case SLN_PAGE_WORLD: return 36;
		case SLN_PAGE_FACTION: return 42;
		case SLN_PAGE_VEHICLE: return 48;
	}
	return 0;
}

Sln_FeatureCount(page)
{
	if(page == SLN_PAGE_WORLD || page == SLN_PAGE_FACTION || page == SLN_PAGE_VEHICLE) return 6;
	return 9;
}

Sln_RenderFeatures(playerid, page)
{
	new start = Sln_FeatureStart(page);
	new count = Sln_FeatureCount(page);
	new str[48];

	Sln_DrawHeader(playerid, page);

	Sln_AddBox(162.0, 76.0, 470.0, 376.0, SLN_PANEL, 0);
	Sln_AddIcon(176.0, 88.0, SlnNavGlyph[page], SLN_ACCENT_SOFT, 0.20, 0.82);
	Sln_AddText(190.0, 82.0, SlnPageName[page], SLN_TEXT, 2, 0.17, 0.85, 1);

	format(str, sizeof(str), "%d MODULES", count);
	Sln_AddText(620.0, 84.0, str, SLN_DIM, 1, 0.095, 0.46, 3);
	Sln_AddBox(172.0, 100.0, 450.0, 1.0, SLN_LINE, 0);

	for(new i; i < count; i++)
	{
		new idx = start + i;
		new col = i % 3;
		new line = i / 3;
		new Float:cx = 168.0 + col * 154.0;
		new Float:cy = 108.0 + line * 86.0;

		Sln_AddBox(cx, cy, 148.0, 78.0, SLN_CARD, SLN_ACT_FEATURE + idx);
		Sln_AddIcon(cx + 14.0, cy + 16.0, SlnFeatIcon[idx], SLN_ACCENT, 0.20, 0.82);
		Sln_AddText(cx + 8.0, cy + 33.0, SlnFeatTitle[idx], SLN_TEXT, 1, 0.115, 0.58, 1);
		Sln_AddText(cx + 8.0, cy + 47.0, SlnFeatDesc[idx], SLN_MUTED, 1, 0.088, 0.44, 1);
		Sln_AddText(cx + 8.0, cy + 63.0, "BUKA >", SLN_ACCENT_DIM, 1, 0.09, 0.46, 1);
	}

	Sln_AddText(172.0, 434.0, "Klik modul untuk menjalankan aksinya. Beberapa aksi membutuhkan izin admin.", SLN_DIM, 1, 0.092, 0.46, 1);
}

/* ------------------------------------------------------------------ */
/* logs page                                                           */
/* ------------------------------------------------------------------ */

Sln_RenderLogs(playerid)
{
	new str[96];
	new count = SlnLogCount < 10 ? SlnLogCount : 10;

	Sln_DrawHeader(playerid, SLN_PAGE_LOGS);

	Sln_AddBox(162.0, 76.0, 470.0, 376.0, SLN_PANEL, 0);
	Sln_AddText(172.0, 83.0, "ACTIVITY STREAM", SLN_TEXT, 2, 0.17, 0.85, 1);

	format(str, sizeof(str), "%d ENTRIES", SlnLogCount);
	Sln_AddText(620.0, 86.0, str, SLN_DIM, 1, 0.095, 0.46, 3);
	Sln_AddBox(172.0, 100.0, 450.0, 1.0, SLN_LINE, 0);

	if(count == 0)
	{
		Sln_AddText(172.0, 130.0, "Belum ada log. Jalankan aksi dari panel untuk mengisi log ini.", SLN_DIM, 1, 0.10, 0.50, 1);
		return 1;
	}

	for(new i; i < count; i++)
	{
		new idx = (SlnLogHead - 1 - i + SLN_LOG_MAX) % SLN_LOG_MAX;
		new Float:ly = 106.0 + i * 28.0;

		Sln_AddBox(170.0, ly, 454.0, 24.0, (i % 2 == 0) ? SLN_CARD2 : SLN_PANEL, 0);
		Sln_AddBox(174.0, ly + 9.0, 3.0, 3.0, (i % 2 == 0) ? SLN_GREEN : SLN_ACCENT, 0);

		Sln_ClockTime(SlnLogTime[idx], str, sizeof(str));
		Sln_AddText(184.0, ly + 4.0, str, SLN_DIM, 1, 0.095, 0.46, 1);
		Sln_AddText(224.0, ly + 4.0, SlnLogTitle[idx], SLN_TEXT, 1, 0.105, 0.52, 1);
		Sln_AddText(224.0, ly + 14.0, SlnLogDetail[idx], SLN_MUTED, 1, 0.09, 0.44, 1);
	}

	return 1;
}

/* ------------------------------------------------------------------ */
/* render dispatch & panel state                                       */
/* ------------------------------------------------------------------ */

Sln_Render(playerid)
{
	Sln_ResetPools(playerid);
	Sln_ChromeUpdate(playerid);

	switch(pSlnPage[playerid])
	{
		case SLN_PAGE_DASHBOARD: Sln_RenderDashboard(playerid);
		case SLN_PAGE_PLAYERS: Sln_RenderPlayers(playerid);
		case SLN_PAGE_REPORTS: Sln_RenderReports(playerid);
		case SLN_PAGE_LOGS: Sln_RenderLogs(playerid);
		default: Sln_RenderFeatures(playerid, pSlnPage[playerid]);
	}

	Sln_ShowPools(playerid);
	return 1;
}

Sln_GotoPage(playerid, page)
{
	if(!pSlnOpen[playerid]) return 0;

	if(page < 0) page = 0;
	if(page >= SLN_PAGE_COUNT) page = SLN_PAGE_COUNT - 1;

	pSlnPage[playerid] = page;

	if(page == SLN_PAGE_PLAYERS) pSlnPlayerPage[playerid] = 0;

	Sln_Render(playerid);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	return 1;
}

Sln_Return(playerid)
{
	if(pSlnOpen[playerid])
	{
		Sln_Render(playerid);
		SelectTextDraw(playerid, 0x7C6CFFAA);
	}
	return 1;
}

Starline_Show(playerid, page)
{
	if(!Sln_CanUse(playerid)) return PermissionError(playerid);

	if(SlnUser != INVALID_PLAYER_ID && SlnUser != playerid && pSlnOpen[SlnUser])
	{
		ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Panel sedang digunakan oleh %s (%d).", AccountData[SlnUser][pName], SlnUser));
		return 0;
	}

	SlnUser = playerid;
	pSlnOpen[playerid] = true;

	if(page < 0 || page >= SLN_PAGE_COUNT) page = SLN_PAGE_DASHBOARD;
	pSlnPage[playerid] = page;
	pSlnPlayerPage[playerid] = 0;

	HideHBETD(playerid);
	HideRadioVoiceInfoTD(playerid);
	HideServerNameTD(playerid);
	HideSpeedoTD(playerid);

	Sln_ChromeShow(playerid);
	Sln_Render(playerid);
	SelectTextDraw(playerid, 0x7C6CFFAA);
	return 1;
}

Sln_Close(playerid)
{
	Sln_ResetPools(playerid);
	Sln_ChromeHide(playerid);

	pSlnOpen[playerid] = false;
	if(SlnUser == playerid) SlnUser = INVALID_PLAYER_ID;

	ShowHBETD(playerid);
	ShowRadioVoiceInfoTD(playerid);
	ShowServerNameTD(playerid);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) ShowSpeedoTD(playerid);

	CancelSelectTextDraw(playerid);
	return 1;
}

/* ------------------------------------------------------------------ */
/* dialogs: target / action pickers                                    */
/* ------------------------------------------------------------------ */

Sln_OpenTargets(playerid, mode)
{
	new list[2048];
	new cap[64];

	SlnTargetCount = 0;

	format(list, sizeof(list), "#\tPemain\tLevel\tFaction\n");

	foreach(new i : Player)
	{
		if(!AccountData[i][IsLoggedIn]) continue;
		if(SlnTargetCount >= 30) break;

		format(list, sizeof(list), "%s%d\t%s\t%d\t%s\n", list, i, AccountData[i][pName],
			AccountData[i][pLevel], Sln_FactionName(AccountData[i][pFaction]));
		SlnTargetMap[SlnTargetCount++] = i;
	}

	if(SlnTargetCount == 0)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain yang bisa dipilih.");
		return 0;
	}

	pSlnTargetMode[playerid] = mode;

	switch(mode)
	{
		case SLN_TM_GOTO:
		{
			format(cap, sizeof(cap), "Teleport ke Pemain");
		}
		case SLN_TM_BRING:
		{
			format(cap, sizeof(cap), "Tarik Pemain ke Sini");
		}
		case SLN_TM_SPEC:
		{
			format(cap, sizeof(cap), "Spectate Pemain");
		}
		case SLN_TM_FREEZE:
		{
			format(cap, sizeof(cap), "Freeze Pemain");
		}
		case SLN_TM_WARN:
		{
			format(cap, sizeof(cap), "Warn Pemain");
		}
		case SLN_TM_KICK:
		{
			format(cap, sizeof(cap), "Kick Pemain");
		}
		case SLN_TM_BAN:
		{
			format(cap, sizeof(cap), "Ban Pemain");
		}
		case SLN_TM_JAIL:
		{
			format(cap, sizeof(cap), "Jail Pemain");
		}
		default:
		{
			format(cap, sizeof(cap), "Pilih Pemain");
		}
	}

	Dialog_Show(playerid, "SlnTargets", DIALOG_STYLE_TABLIST_HEADERS, cap, list, "Pilih", "Batal");
	return 1;
}

Sln_OpenPlayerActions(playerid, targetid)
{
	new cap[80];

	if(!IsPlayerConnected(targetid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sudah tidak terkoneksi.");
		return 0;
	}

	pSlnTargetID[playerid] = targetid;

	format(cap, sizeof(cap), "Aksi: %s (%d)", AccountData[targetid][pName], targetid);

	Dialog_Show(playerid, "SlnPlayerActions", DIALOG_STYLE_LIST, cap,
		"Teleport ke pemain\nTarik pemain ke sini\nSpectate pemain\nFreeze pemain\nUnfreeze pemain\nSet health\nSet armor\nSet skin\nSet money\nWarn pemain\nJail pemain\nKick pemain\nBan pemain\nLihat lokasi",
		"Jalankan", "Batal");
	return 1;
}

Sln_OpenReportActions(playerid, reportid)
{
	new cap[64];

	if(!Iter_Contains(Reports, reportid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Report tersebut sudah tidak aktif.");
		return 0;
	}

	pSlnReportID[playerid] = reportid;

	format(cap, sizeof(cap), "Report #%d", reportid);

	Dialog_Show(playerid, "SlnReportActions", DIALOG_STYLE_LIST, cap,
		"Tanggapi laporan\nTeleport ke pelapor\nTutup laporan", "Pilih", "Batal");
	return 1;
}

Sln_ShowInputDialog(playerid, mode)
{
	new cap[80];
	new body[256];
	new target = pSlnTargetID[playerid];
	new str[64];

	switch(mode)
	{
		case SLN_IN_HP:
		{
			format(cap, sizeof(cap), "Set Health");
			format(body, sizeof(body), "Target: %s (%d)\n\nMasukkan jumlah health (1 - 100):", AccountData[target][pName], target);
		}
		case SLN_IN_ARMOR:
		{
			format(cap, sizeof(cap), "Set Armor");
			format(body, sizeof(body), "Target: %s (%d)\n\nMasukkan jumlah armor (0 - 100):", AccountData[target][pName], target);
		}
		case SLN_IN_SKIN:
		{
			format(cap, sizeof(cap), "Set Skin");
			format(body, sizeof(body), "Target: %s (%d)\n\nMasukkan Skin ID (0 - 311):", AccountData[target][pName], target);
		}
		case SLN_IN_MONEY:
		{
			format(cap, sizeof(cap), "Set Money");
			format(body, sizeof(body), "Target: %s (%d)\n\nMasukkan jumlah uang (0 - 100000000):", AccountData[target][pName], target);
		}
		case SLN_IN_WARN:
		{
			format(cap, sizeof(cap), "Warn Pemain");
			format(body, sizeof(body), "Target: %s (%d)\n\nMasukkan alasan warn (maks 64 karakter):", AccountData[target][pName], target);
		}
		case SLN_IN_KICK:
		{
			format(cap, sizeof(cap), "Kick Pemain");
			format(body, sizeof(body), "Target: %s (%d)\n\nMasukkan alasan kick (maks 64 karakter):", AccountData[target][pName], target);
		}
		case SLN_IN_JAIL:
		{
			format(cap, sizeof(cap), "Jail Pemain");
			format(body, sizeof(body), "Target: %s (%d)\nDurasi: %d menit\n\nMasukkan alasan jail:", AccountData[target][pName], target, pSlnJailMinutes[playerid]);
		}
		case SLN_IN_BAN:
		{
			if(pSlnBanDays[playerid] == 0) format(str, sizeof(str), "Permanent");
			else format(str, sizeof(str), "%d hari", pSlnBanDays[playerid]);

			format(cap, sizeof(cap), "Ban Pemain");
			format(body, sizeof(body), "Target: %s (%d)\nDurasi: %s\n\nMasukkan alasan ban:", AccountData[target][pName], target, str);
		}
		case SLN_IN_ANNOUNCE:
		{
			format(cap, sizeof(cap), "Announcement");
			format(body, sizeof(body), "Masukkan teks pengumuman (minimal 10 karakter):");
		}
		case SLN_IN_STAFF:
		{
			format(cap, sizeof(cap), "Staff Chat");
			format(body, sizeof(body), "Masukkan pesan untuk seluruh staff:");
		}
		case SLN_IN_REPORT:
		{
			format(cap, sizeof(cap), "Respon Report");
			format(body, sizeof(body), "Report #%d\n\nMasukkan pesan untuk pelapor (opsional):", pSlnReportID[playerid]);
		}
		case SLN_IN_HOUR:
		{
			format(cap, sizeof(cap), "World Time");
			format(body, sizeof(body), "Masukkan jam server (0 - 23):");
		}
		case SLN_IN_VEH:
		{
			format(cap, sizeof(cap), "Spawn Vehicle");
			format(body, sizeof(body), "Masukkan model kendaraan (400 - 611):");
		}
		case SLN_IN_SEARCH:
		{
			format(cap, sizeof(cap), "Cari Pemain");
			format(body, sizeof(body), "Masukkan sebagian nama pemain:");
		}
		default:
		{
			format(cap, sizeof(cap), "Starline");
			format(body, sizeof(body), "Masukkan nilai:");
		}
	}

	pSlnInputMode[playerid] = mode;

	Dialog_Show(playerid, "SlnInput", DIALOG_STYLE_INPUT, cap, body, "Kirim", "Batal");
	return 1;
}

/* ------------------------------------------------------------------ */
/* feature runner                                                      */
/* ------------------------------------------------------------------ */

Sln_RunFeature(playerid, idx)
{
	new body[900];
	new y, m, d, hh, mm;

	switch(idx)
	{
		case 0:
		{
			getdate(y, m, d);
			hh = (gettime() / 3600) % 24;
			mm = (gettime() / 60) % 60;

			format(body, sizeof(body), "Mode: HopePride Roleplay\nPlayers online: %d/%d\nStaff on duty: %d\nWaktu server: %02d:%02d\nUptime: %d menit",
				Sln_CountPlayers(), MAX_PLAYERS, Sln_CountStaff(), hh, mm, (gettime() - SlnBoot) / 60);
			Sln_ShowInfo(playerid, "Server Info", body);
		}
		case 1:
		{
			format(body, sizeof(body), "Host: internal\nStatus: %s\nError code: %d\n\nGunakan modul lain untuk melihat data pemain.",
				mysql_errno(g_SQL) == 0 ? "TERHUBUNG" : "TERPUTUS", mysql_errno(g_SQL));
			Sln_ShowInfo(playerid, "Database", body);
		}
		case 2:
		{
			format(body, sizeof(body), "Player pool: %d\nVehicle pool: %d\nPlayers online: %d\n\nPool menampilkan entitas server yang sedang aktif.",
				GetPlayerPoolSize(), GetVehiclePoolSize(), Sln_CountPlayers());
			Sln_ShowInfo(playerid, "Resources", body);
		}
		case 3:
		{
			Sln_ShowInfo(playerid, "Debug Console", "Console debug dapat diakses lewat server log.\n\nGunakan panel ini untuk memantau aksi staff yang tercatat pada modul System Logs.");
		}
		case 4:
		{
			format(body, sizeof(body), "Uptime: %d menit\nPlayers: %d\nVehicles: %d\nAdmin on duty: %d",
				(gettime() - SlnBoot) / 60, Sln_CountPlayers(), GetVehiclePoolSize(), Sln_CountStaff());
			Sln_ShowInfo(playerid, "Performance", body);
		}
		case 5:
		{
			Sln_ShowInfo(playerid, "Script Management", "Mode: HopePride Roleplay\nBahasa: Pawn (SA-MP)\nPanel: Starline Administration v1.0\n\nSemua modul panel berjalan di dalam script utama.");
		}
		case 6:
		{
			Sln_StaffListText(body, sizeof(body));
			Sln_ShowInfo(playerid, "Permissions", body);
		}
		case 7:
		{
			Sln_Exec(playerid, "/backup");
			Sln_Log("BACKUP", "Backup data server dijalankan.");
			Sln_ShowInfo(playerid, "Backup Data", "Perintah backup telah dikirim.\nButuh akses Management (level 5) dan status on duty.");
		}
		case 8: Sln_GotoPage(playerid, SLN_PAGE_LOGS);
		case 9: Sln_GotoPage(playerid, SLN_PAGE_PLAYERS);
		case 10: Sln_OpenTargets(playerid, SLN_TM_GOTO);
		case 11: Sln_OpenTargets(playerid, SLN_TM_SPEC);
		case 12: Sln_OpenTargets(playerid, SLN_TM_FREEZE);
		case 13: Sln_OpenTargets(playerid, SLN_TM_JAIL);
		case 14: Sln_ShowInputDialog(playerid, SLN_IN_ANNOUNCE);
		case 15: Sln_ShowInputDialog(playerid, SLN_IN_STAFF);
		case 16: Sln_GotoPage(playerid, SLN_PAGE_REPORTS);
		case 17:
		{
			Sln_StaffListText(body, sizeof(body));
			Sln_ShowInfo(playerid, "Admin List", body);
		}
		case 18:
		{
			Sln_FactionMembersText(body, sizeof(body), FACTION_LSPD);
			Sln_ShowInfo(playerid, "LSPD Online", body);
		}
		case 19:
		{
			Sln_FactionMembersText(body, sizeof(body), FACTION_LSFD);
			Sln_ShowInfo(playerid, "LSFD Online", body);
		}
		case 20:
		{
			Sln_FactionMembersText(body, sizeof(body), FACTION_SAGOV);
			Sln_ShowInfo(playerid, "Government", body);
		}
		case 21:
		{
			Sln_StaffListText(body, sizeof(body));
			Sln_ShowInfo(playerid, "Staff Duty", body);
		}
		case 22:
		{
			new head[160];
			new list[800];

			format(head, sizeof(head), "Basis data kepolisian dapat diakses lewat command MDC (/mdc).\nAnggota LSPD online: %d\n\n", Sln_CountFactionEx(FACTION_LSPD));
			Sln_FactionMembersText(list, sizeof(list), FACTION_LSPD);
			format(body, sizeof(body), "%s%s", head, list);
			Sln_ShowInfo(playerid, "Police Database", body);
		}
		case 23: Sln_GotoPage(playerid, SLN_PAGE_REPORTS);
		case 24:
		{
			Sln_ShowInfo(playerid, "LSPD Ranks", "Struktur pangkat mengikuti data faction LSPD yang tersimpan di database.\n\nGunakan menu Faction Management untuk melihat anggota dan pangkatnya.");
		}
		case 25:
		{
			format(body, sizeof(body), "Kepolisian (LSPD): %d online\nParamedis (LSFD): %d online\nPerhubungan (JPJ): %d online\n\nGunakan modul Goodside lain untuk detail personel.",
				Sln_CountFactionEx(FACTION_LSPD), Sln_CountFactionEx(FACTION_LSFD), Sln_CountFactionEx(FACTION_JPJ));
			Sln_ShowInfo(playerid, "Emergency Summary", body);
		}
		case 26:
		{
			Sln_ShowInfo(playerid, "Evidence Locker", "Barang bukti dikelola oleh kepolisian melalui sistem inventory faction.\n\nGunakan /mdc untuk membuka catatan kepolisian.");
		}
		case 27:
		{
			Sln_FamilyListText(body, sizeof(body), "");
			Sln_ShowInfo(playerid, "Family List", body);
		}
		case 28:
		{
			Sln_FamilyListText(body, sizeof(body), "Street Gang");
			Sln_ShowInfo(playerid, "Street Gangs", body);
		}
		case 29:
		{
			Sln_FamilyListText(body, sizeof(body), "Mafia");
			Sln_ShowInfo(playerid, "Mafia Families", body);
		}
		case 30:
		{
			Sln_FamilyListText(body, sizeof(body), "Cartel");
			Sln_ShowInfo(playerid, "Cartel", body);
		}
		case 31:
		{
			Sln_ShowInfo(playerid, "Territory", "Sistem territory belum diaktifkan pada server ini.\n\nWilayah family dapat dipantau lewat modul Family Members dan System Logs.");
		}
		case 32:
		{
			new famid = AccountData[playerid][pFamily];

			if(famid == 0) Sln_ShowInfo(playerid, "Family Members", "Anda belum bergabung dengan family.");
			else
			{
				Sln_FamilyMembersText(body, sizeof(body), famid);
				Sln_ShowInfo(playerid, "Family Members", body);
			}
		}
		case 33: Sln_GotoPage(playerid, SLN_PAGE_LOGS);
		case 34:
		{
			Sln_ShowInfo(playerid, "Family Ranks", "Pangkat family: Prospek, Junior, Senior, Penasihat, Wakil, Ketua.\n\nPangkat diatur oleh ketua family melalui /editfamily.");
		}
		case 35:
		{
			Sln_ShowInfo(playerid, "Alliances", "Aliansi antar family dikelola secara roleplay oleh ketua masing-masing family.\n\nGunakan modul Family List untuk melihat daftar family aktif.");
		}
		case 36:
		{
			Dialog_Show(playerid, "SlnWeather", DIALOG_STYLE_LIST, "World Weather",
				"Cerah\nSangat Cerah\nBerawan\nHujan\nHujan Deras\nBadai Pasir\nBawah Laut", "Terapkan", "Batal");
		}
		case 37:
		{
			Dialog_Show(playerid, "SlnTime", DIALOG_STYLE_LIST, "World Time",
				"Pagi (06:00)\nSiang (12:00)\nSore (17:00)\nMalam (20:00)\nTengah Malam (00:00)\nInput manual", "Terapkan", "Batal");
		}
		case 38:
		{
			format(body, sizeof(body), "Interior aktif mengikuti posisi pemain.\n\nInterior anda: %d\nVirtual world: %d", GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
			Sln_ShowInfo(playerid, "Interiors", body);
		}
		case 39:
		{
			Sln_ShowInfo(playerid, "Mapping", "Mapping server dimuat melalui streamer.\n\nGunakan modul Vehicle dan World untuk mengelola objek serta cuaca.");
		}
		case 40:
		{
			Sln_ShowInfo(playerid, "Checkpoints", "Checkpoint aktif dikelola oleh masing-masing modul job dan event.\n\nGunakan System Logs untuk memantau aktivitas terbaru.");
		}
		case 41:
		{
			format(body, sizeof(body), "Virtual world anda: %d\nInterior anda: %d\nPlayers online: %d\n\nZona dan wilayah ditentukan oleh mapping server.", GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), Sln_CountPlayers());
			Sln_ShowInfo(playerid, "Areas", body);
		}
		case 42:
		{
			Sln_FactionListText(body, sizeof(body));
			Sln_ShowInfo(playerid, "Faction List", body);
		}
		case 43:
		{
			Sln_ShowInfo(playerid, "Rank Editor", "Pangkat faction diatur melalui command /editfaction oleh pemimpin faction.\n\nGunakan modul Member Records untuk melihat anggota online.");
		}
		case 44:
		{
			Sln_FactionMembersText(body, sizeof(body), AccountData[playerid][pFaction]);
			Sln_ShowInfo(playerid, "Member Records", body);
		}
		case 45:
		{
			Sln_ShowInfo(playerid, "Faction Settings", "Pengaturan faction (nama, tipe, gaji, dan lain-lain) diatur oleh pemimpin faction melalui command faction.");
		}
		case 46:
		{
			format(body, sizeof(body), "Faction terdaftar: 14\nPersonel online: %d\n\nGunakan Faction List untuk rincian per faction.", Sln_CountFactionPersonnel());
			Sln_ShowInfo(playerid, "Statistics", body);
		}
		case 47:
		{
			Sln_ShowInfo(playerid, "Applications", "Lamaran anggota faction diproses oleh pemimpin faction melalui forum atau command faction.\n\nTidak ada lamaran yang menunggu di panel ini.");
		}
		case 48:
		{
			new count;

			foreach(new v : PvtVehicles)
			{
				if(v != INVALID_ITERATOR_SLOT) count++;
			}

			format(body, sizeof(body), "Kendaraan pribadi terdaftar: %d\nKendaraan di pool server: %d\n\nGunakan Vehicle Editor untuk detail kendaraan yang sedang anda naiki.", count, GetVehiclePoolSize());
			Sln_ShowInfo(playerid, "Vehicle Database", body);
		}
		case 49:
		{
			new vid = GetPlayerVehicleID(playerid);

			if(vid == INVALID_VEHICLE_ID)
			{
				Sln_ShowInfo(playerid, "Vehicle Editor", "Naiki kendaraan terlebih dahulu untuk membuka editor.");
			}
			else
			{
				new found = -1;

				foreach(new v : PvtVehicles)
				{
					if(PlayerVehicle[v][pVehPhysic] == vid)
					{
						found = v;
						break;
					}
				}

				if(found == -1)
				{
					format(body, sizeof(body), "Kendaraan ini bukan kendaraan pribadi.\n\nModel: %d\nVehicle ID: %d", GetVehicleModel(vid), vid);
					Sln_ShowInfo(playerid, "Vehicle Editor", body);
				}
				else
				{
					format(body, sizeof(body), "Model: %s\nPlate: %s\nOwner ID (DB): %d\nDatabase ID: %d\n\nGunakan /editveh untuk mengubah data kendaraan.",
						GetVehicleModelName(PlayerVehicle[found][pVehModelID]), PlayerVehicle[found][pVehPlate], PlayerVehicle[found][pVehOwnerID], PlayerVehicle[found][pVehID]);
					Sln_ShowInfo(playerid, "Vehicle Editor", body);
				}
			}
		}
		case 50:
		{
			Sln_ShowInfo(playerid, "Tracker", "Pelacakan kendaraan menggunakan catatan plate dan kepemilikan.\n\nMasuk ke kendaraan lalu buka Vehicle Editor untuk melihat data pemilik.");
		}
		case 51:
		{
			new vid = GetPlayerVehicleID(playerid);

			if(vid == INVALID_VEHICLE_ID)
			{
				Sln_ShowInfo(playerid, "Ownership", "Naiki kendaraan untuk melihat data kepemilikan.");
			}
			else
			{
				new found = -1;

				foreach(new v : PvtVehicles)
				{
					if(PlayerVehicle[v][pVehPhysic] == vid)
					{
						found = v;
						break;
					}
				}

				if(found == -1)
				{
					Sln_ShowInfo(playerid, "Ownership", "Kendaraan ini tidak terdaftar sebagai kendaraan pribadi.");
				}
				else
				{
					format(body, sizeof(body), "Plate: %s\nOwner ID (DB): %d\nModel: %s\n\nData kepemilikan tersimpan di database kendaraan.",
						PlayerVehicle[found][pVehPlate], PlayerVehicle[found][pVehOwnerID], GetVehicleModelName(PlayerVehicle[found][pVehModelID]));
					Sln_ShowInfo(playerid, "Ownership", body);
				}
			}
		}
		case 52: Sln_GotoPage(playerid, SLN_PAGE_LOGS);
		case 53: Sln_ShowInputDialog(playerid, SLN_IN_VEH);
	}

	return 1;
}

Sln_RunQuick(playerid, idx)
{
	switch(idx)
	{
		case 0: Sln_ShowInputDialog(playerid, SLN_IN_ANNOUNCE);
		case 1: Sln_ShowInputDialog(playerid, SLN_IN_STAFF);
		case 2: Sln_OpenTargets(playerid, SLN_TM_GOTO);
		case 3: Sln_GotoPage(playerid, SLN_PAGE_REPORTS);
		case 4:
		{
			Dialog_Show(playerid, "SlnWeather", DIALOG_STYLE_LIST, "World Weather",
				"Cerah\nSangat Cerah\nBerawan\nHujan\nHujan Deras\nBadai Pasir\nBawah Laut", "Terapkan", "Batal");
		}
		case 5:
		{
			Dialog_Show(playerid, "SlnTime", DIALOG_STYLE_LIST, "World Time",
				"Pagi (06:00)\nSiang (12:00)\nSore (17:00)\nMalam (20:00)\nTengah Malam (00:00)\nInput manual", "Terapkan", "Batal");
		}
	}
	return 1;
}

/* ------------------------------------------------------------------ */
/* action dispatcher                                                   */
/* ------------------------------------------------------------------ */

Sln_OnAction(playerid, action)
{
	if(action == SLN_ACT_CLOSE)
	{
		Sln_Close(playerid);
		return 1;
	}

	if(action == SLN_ACT_PREV)
	{
		if(pSlnPlayerPage[playerid] > 0)
		{
			pSlnPlayerPage[playerid]--;
			Sln_Render(playerid);
		}
		return 1;
	}

	if(action == SLN_ACT_NEXT)
	{
		pSlnPlayerPage[playerid]++;
		Sln_Render(playerid);
		return 1;
	}

	if(action == SLN_ACT_VIEWALL)
	{
		Sln_GotoPage(playerid, SLN_PAGE_PLAYERS);
		return 1;
	}

	if(action == SLN_ACT_SEARCH)
	{
		Sln_ShowInputDialog(playerid, SLN_IN_SEARCH);
		return 1;
	}

	if(action >= SLN_ACT_FEATURE)
	{
		Sln_RunFeature(playerid, action - SLN_ACT_FEATURE);
		return 1;
	}

	if(action >= SLN_ACT_REPORT && action < SLN_ACT_REPORT + 8)
	{
		new row = action - SLN_ACT_REPORT;

		if(SlnRepMap[row] != -1) Sln_OpenReportActions(playerid, SlnRepMap[row]);
		return 1;
	}

	if(action >= SLN_ACT_PLAYER && action < SLN_ACT_PLAYER + 16)
	{
		new row = action - SLN_ACT_PLAYER;

		if(SlnRowMap[row] != INVALID_PLAYER_ID) Sln_OpenPlayerActions(playerid, SlnRowMap[row]);
		return 1;
	}

	if(action >= SLN_ACT_QUICK && action < SLN_ACT_QUICK + 8)
	{
		Sln_RunQuick(playerid, action - SLN_ACT_QUICK);
		return 1;
	}

	return 0;
}

/* ------------------------------------------------------------------ */
/* dialog handlers                                                     */
/* ------------------------------------------------------------------ */

Dialog:SlnInfo(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        Sln_Return(playerid);
    }
    return 1;
}

Dialog:SlnTargets(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	if(listitem < 0 || listitem >= SlnTargetCount) return Sln_Return(playerid);

	new target = SlnTargetMap[listitem];

	if(!IsPlayerConnected(target))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sudah tidak terkoneksi.");
		return Sln_Return(playerid);
	}

	pSlnTargetID[playerid] = target;

	switch(pSlnTargetMode[playerid])
	{
		case SLN_TM_ACTIONS: return Sln_OpenPlayerActions(playerid, target);
		case SLN_TM_GOTO:
		{
			Sln_Execf(playerid, "/goto %d", target);
			Sln_Log("TELEPORT", AccountData[target][pName]);
		}
		case SLN_TM_BRING:
		{
			Sln_Execf(playerid, "/gethere %d", target);
			Sln_Log("BRING", AccountData[target][pName]);
		}
		case SLN_TM_SPEC:
		{
			Sln_Close(playerid);
			Sln_Execf(playerid, "/spec %d", target);
			Sln_Log("SPECTATE", AccountData[target][pName]);
			return 1;
		}
		case SLN_TM_FREEZE:
		{
			Sln_Execf(playerid, "/freeze %d", target);
			Sln_Log("FREEZE", AccountData[target][pName]);
		}
		case SLN_TM_WARN: return Sln_ShowInputDialog(playerid, SLN_IN_WARN);
		case SLN_TM_KICK: return Sln_ShowInputDialog(playerid, SLN_IN_KICK);
		case SLN_TM_BAN:
		{
			Dialog_Show(playerid, "SlnBanDur", DIALOG_STYLE_LIST, "Durasi Ban",
				"Permanent\n1 hari\n7 hari\n30 hari", "Pilih", "Batal");
			return 1;
		}
		case SLN_TM_JAIL:
		{
			Dialog_Show(playerid, "SlnJailDur", DIALOG_STYLE_LIST, "Durasi Jail",
				"5 menit\n15 menit\n30 menit\n1 jam\n2 jam", "Pilih", "Batal");
			return 1;
		}
	}

	return Sln_Return(playerid);
}

Dialog:SlnPlayerActions(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	new target = pSlnTargetID[playerid];

	if(!IsPlayerConnected(target))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sudah tidak terkoneksi.");
		return Sln_Return(playerid);
	}

	switch(listitem)
	{
		case 0:
		{
			Sln_Execf(playerid, "/goto %d", target);
			Sln_Log("TELEPORT", AccountData[target][pName]);
		}
		case 1:
		{
			Sln_Execf(playerid, "/gethere %d", target);
			Sln_Log("BRING", AccountData[target][pName]);
		}
		case 2:
		{
			Sln_Close(playerid);
			Sln_Execf(playerid, "/spec %d", target);
			Sln_Log("SPECTATE", AccountData[target][pName]);
			return 1;
		}
		case 3:
		{
			Sln_Execf(playerid, "/freeze %d", target);
			Sln_Log("FREEZE", AccountData[target][pName]);
		}
		case 4:
		{
			Sln_Execf(playerid, "/unfreeze %d", target);
			Sln_Log("UNFREEZE", AccountData[target][pName]);
		}
		case 5: return Sln_ShowInputDialog(playerid, SLN_IN_HP);
		case 6: return Sln_ShowInputDialog(playerid, SLN_IN_ARMOR);
		case 7: return Sln_ShowInputDialog(playerid, SLN_IN_SKIN);
		case 8: return Sln_ShowInputDialog(playerid, SLN_IN_MONEY);
		case 9: return Sln_ShowInputDialog(playerid, SLN_IN_WARN);
		case 10:
		{
			Dialog_Show(playerid, "SlnJailDur", DIALOG_STYLE_LIST, "Durasi Jail",
				"5 menit\n15 menit\n30 menit\n1 jam\n2 jam", "Pilih", "Batal");
			return 1;
		}
		case 11: return Sln_ShowInputDialog(playerid, SLN_IN_KICK);
		case 12:
		{
			Dialog_Show(playerid, "SlnBanDur", DIALOG_STYLE_LIST, "Durasi Ban",
				"Permanent\n1 hari\n7 hari\n30 hari", "Pilih", "Batal");
			return 1;
		}
		case 13:
		{
			new Float:x, Float:y, Float:z;
			new loc[48];
			new body[160];

			GetPlayerPos(target, x, y, z);
			format(loc, sizeof(loc), "%s", GetLocation(x, y, z));

			format(body, sizeof(body), "Pemain: %s (%d)\nLokasi: %s\nKoordinat: %.1f, %.1f, %.1f\nVirtual world: %d\nInterior: %d",
				AccountData[target][pName], target, loc, x, y, z, GetPlayerVirtualWorld(target), GetPlayerInterior(target));

			Sln_ShowInfo(playerid, "Lokasi Pemain", body);
			return 1;
		}
	}

	return Sln_Return(playerid);
}

Dialog:SlnReportActions(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	new rid = pSlnReportID[playerid];

	if(!Iter_Contains(Reports, rid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Report tersebut sudah tidak aktif.");
		return Sln_Return(playerid);
	}

	if(listitem == 0) return Sln_ShowInputDialog(playerid, SLN_IN_REPORT);

	if(listitem == 1)
	{
		pSlnTargetID[playerid] = ReportData[rid][rPlayer];
		Sln_Execf(playerid, "/goto %d", ReportData[rid][rPlayer]);
		Sln_Log("REPORT", "Teleport ke pelapor.");
		return Sln_Return(playerid);
	}

	if(listitem == 2)
	{
		Sln_Execf(playerid, "/ra %d", rid);
		Sln_Log("REPORT", "Report ditutup.");
		return Sln_Return(playerid);
	}

	return Sln_Return(playerid);
}

Dialog:SlnWeather(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	if(listitem < 0 || listitem >= 7) return Sln_Return(playerid);

	Sln_Execf(playerid, "/setweather %d", SlnWeatherIds[listitem]);
	Sln_Log("WEATHER", "Cuaca server diubah.");
	return Sln_Return(playerid);
}

Dialog:SlnTime(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	if(listitem < 0 || listitem > 5) return Sln_Return(playerid);

	if(listitem == 5) return Sln_ShowInputDialog(playerid, SLN_IN_HOUR);

	Sln_Execf(playerid, "/settime %d", SlnTimeIds[listitem]);
	Sln_Log("WORLD TIME", "Waktu server diubah.");
	return Sln_Return(playerid);
}

Dialog:SlnJailDur(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	if(listitem < 0 || listitem >= 5) return Sln_Return(playerid);

	pSlnJailMinutes[playerid] = SlnJailDurs[listitem];

	return Sln_ShowInputDialog(playerid, SLN_IN_JAIL);
}

Dialog:SlnBanDur(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	if(listitem < 0 || listitem >= 4) return Sln_Return(playerid);

	pSlnBanDays[playerid] = SlnBanDurs[listitem];

	return Sln_ShowInputDialog(playerid, SLN_IN_BAN);
}

Dialog:SlnInput(playerid, response, listitem, inputtext[])
{
	if(!response) return Sln_Return(playerid);

	if(isnull(inputtext))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Input tidak boleh kosong.");
		return Sln_Return(playerid);
	}

	new mode = pSlnInputMode[playerid];
	new target = pSlnTargetID[playerid];
	new value;

	if(mode == SLN_IN_HP)
	{
		new Float:amount;

		if(sscanf(inputtext, "f", amount) || amount < 1.0 || amount > 100.0)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Health harus di antara 1 sampai 100.");
			return Sln_Return(playerid);
		}

		Sln_Execf(playerid, "/sethp %d %.1f", target, amount);
		Sln_Log("SET HEALTH", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_ARMOR)
	{
		new Float:amount;

		if(sscanf(inputtext, "f", amount) || amount < 0.0 || amount > 100.0)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Armor harus di antara 0 sampai 100.");
			return Sln_Return(playerid);
		}

		Sln_Execf(playerid, "/setarmor %d %.1f", target, amount);
		Sln_Log("SET ARMOR", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_SKIN)
	{
		if(sscanf(inputtext, "d", value) || value < 0 || value > 311)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Skin ID tidak valid (0 - 311).");
			return Sln_Return(playerid);
		}

		Sln_Execf(playerid, "/setskin %d %d", target, value);
		Sln_Log("SET SKIN", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_MONEY)
	{
		if(sscanf(inputtext, "d", value) || value < 0 || value > 100000000)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah uang tidak valid.");
			return Sln_Return(playerid);
		}

		Sln_Execf(playerid, "/setmoney %d %d", target, value);
		Sln_Log("SET MONEY", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_WARN)
	{
		Sln_Execf(playerid, "/warn %d %s", target, inputtext);
		Sln_Log("WARN", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_KICK)
	{
		Sln_Execf(playerid, "/kick %d %s", target, inputtext);
		Sln_Log("KICK", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_JAIL)
	{
		Sln_Execf(playerid, "/jail %d %d 0 %s", target, pSlnJailMinutes[playerid], inputtext);
		Sln_Log("JAIL", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_BAN)
	{
		Sln_Execf(playerid, "/ban %d %d %s", target, pSlnBanDays[playerid], inputtext);
		Sln_Log("BAN", AccountData[target][pName]);
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_ANNOUNCE)
	{
		if(strlen(inputtext) < 10)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Pengumuman minimal 10 karakter.");
			return Sln_Return(playerid);
		}

		Sln_Execf(playerid, "/ann %s", inputtext);
		Sln_Log("ANNOUNCE", "Pengumuman dikirim.");
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_STAFF)
	{
		Sln_Execf(playerid, "/a %s", inputtext);
		Sln_Log("STAFF CHAT", "Pesan staff dikirim.");
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_REPORT)
	{
		Sln_Execf(playerid, "/ra %d %s", pSlnReportID[playerid], inputtext);
		Sln_Log("REPORT", "Laporan ditanggapi.");
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_HOUR)
	{
		if(sscanf(inputtext, "d", value) || value < 0 || value > 23)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Jam harus di antara 0 sampai 23.");
			return Sln_Return(playerid);
		}

		Sln_Execf(playerid, "/settime %d", value);
		Sln_Log("WORLD TIME", "Waktu server diubah.");
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_VEH)
	{
		if(sscanf(inputtext, "d", value) || value < 400 || value > 611)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Model kendaraan tidak valid (400 - 611).");
			return Sln_Return(playerid);
		}

		Sln_Execf(playerid, "/veh %d 0 0", value);
		Sln_Log("SPAWN VEHICLE", "Kendaraan admin dibuat.");
		return Sln_Return(playerid);
	}

	if(mode == SLN_IN_SEARCH)
	{
		new found = INVALID_PLAYER_ID;

		foreach(new i : Player)
		{
			if(!AccountData[i][IsLoggedIn]) continue;
			if(strfind(AccountData[i][pName], inputtext, true) != -1)
			{
				found = i;
				break;
			}
		}

		if(found == INVALID_PLAYER_ID)
		{
			ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tidak ditemukan.");
			return Sln_Return(playerid);
		}

		return Sln_OpenPlayerActions(playerid, found);
	}

	return Sln_Return(playerid);
}

/* ------------------------------------------------------------------ */
/* helpers used by feature runner                                      */
/* ------------------------------------------------------------------ */

Sln_CountFactionEx(fid)
{
	new count;

	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn] && AccountData[i][pFaction] == fid) count++;
	}
	return count;
}

Sln_CountFactionPersonnel()
{
	new count;

	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn] && AccountData[i][pFaction] > 0) count++;
	}
	return count;
}

/* ------------------------------------------------------------------ */
/* hooks & commands                                                    */
/* ------------------------------------------------------------------ */

hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	if(!pSlnOpen[playerid] || SlnUser != playerid) return 0;

	if(clickedid == Text:INVALID_TEXT_DRAW)
	{
		Sln_Close(playerid);
		return 1;
	}

	for(new i; i < SLN_NAV_COUNT; i++)
	{
		if(clickedid == SlnChrome[SLN_C_NAVBOX0 + i])
		{
			Sln_GotoPage(playerid, i);
			return 1;
		}
	}

	for(new i; i < SlnBoxUsed; i++)
	{
		if(clickedid == SlnBox[i] && SlnBoxAct[i] != 0)
		{
			Sln_OnAction(playerid, SlnBoxAct[i]);
			return 1;
		}
	}

	return 0;
}

hook OnPlayerDeath(playerid, killerid, reason)
{
	if(pSlnOpen[playerid]) Sln_Close(playerid);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(SlnUser == playerid)
	{
		Sln_ResetPools(playerid);
		SlnUser = INVALID_PLAYER_ID;
	}

	pSlnOpen[playerid] = false;
	return 1;
}

YCMD:starline(playerid, params[], help)
{
	if(!Sln_CanUse(playerid)) return PermissionError(playerid);

	if(pSlnOpen[playerid])
	{
		Sln_Close(playerid);
		ShowTDN(playerid, NOTIFICATION_INFO, "Starline Administration ditutup.");
		return 1;
	}

	Starline_Show(playerid, SLN_PAGE_DASHBOARD);
	return 1;
}

YCMD:slpanel(playerid, params[], help) = starline;
