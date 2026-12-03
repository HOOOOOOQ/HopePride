new AddFamilyLeaderID[MAX_PLAYERS];
new AddFamilyTempName[MAX_PLAYERS][32];
new AddFamilyPlayerCount[MAX_PLAYERS];
new AddFamilyPlayerList[MAX_PLAYERS][MAX_PLAYERS];

static const AddFamilyTypes[5][] =
{
	"Mafia",
	"Street Gang",
	"JDM",
	"Cartel",
	"MC"
};

static AddFamily_ShowLeaders(playerid)
{
	static string[8192], line[112];
	string[0] = EOS;
	AddFamilyPlayerCount[playerid] = 0;

	foreach(new i : Player)
	{
		if(!AccountData[i][IsLoggedIn]) continue;
		if(AccountData[i][pFamily] != -1) continue;
		if(AccountData[i][pFaction] != 0) continue;

		format(line, sizeof(line), "%s (ID %d) - Level %d\n", AccountData[i][pName], i, AccountData[i][pLevel]);
		strcat(string, line, sizeof(string));

		AddFamilyPlayerList[playerid][AddFamilyPlayerCount[playerid]] = i;
		AddFamilyPlayerCount[playerid]++;
	}

	if(!AddFamilyPlayerCount[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain yang eligible (belum punya family/faction).");

	Dialog_Show(playerid, "AddFamilyLeader", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Add Family", string, "Pilih", "Batal");
	return 1;
}

static AddFamily_ShowName(playerid)
{
	Dialog_Show(playerid, "AddFamilyName", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Nama Family",
		"Masukkan nama family/badside (maksimal 31 karakter):", "Lanjut", "Kembali");
	return 1;
}

static AddFamily_ShowType(playerid)
{
	static string[256], line[48];
	string[0] = EOS;

	for(new x; x < sizeof(AddFamilyTypes); x++)
	{
		format(line, sizeof(line), "%s\n", AddFamilyTypes[x]);
		strcat(string, line, sizeof(string));
	}

	Dialog_Show(playerid, "AddFamilyType", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Tipe Family", string, "Buat", "Kembali");
	return 1;
}

static AddFamily_Create(playerid, const type[])
{
	new leadid = AddFamilyLeaderID[playerid];
	new fmid = Iter_Free(Fams);
	static bname[32], gjhs[158];

	if(fmid == -1) return SEM(playerid, "Jumlah badside sudah mencapai maksimum!");

	if(!IsPlayerConnected(leadid) || !AccountData[leadid][IsLoggedIn])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");

	if(AccountData[leadid][pFamily] != -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut telah tergabung dengan keluarga!");

	if(AccountData[leadid][pFaction] != 0)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut telah tergabung Factions!");

	strcopy(bname, AddFamilyTempName[playerid], sizeof(bname));
	if(isnull(bname)) return SEM(playerid, "Nama badside tidak boleh kosong!");

	if(!(
		strcmp(type, "Mafia", true) == 0 ||
		strcmp(type, "Street Gang", true) == 0 ||
		strcmp(type, "JDM", true) == 0 ||
		strcmp(type, "Cartel", true) == 0 ||
		strcmp(type, "MC", true) == 0
	)) {
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tipe keluarga tidak valid! Gunakan: Mafia, Street Gang, JDM, Cartel, atau MC.");
	}

	FamilyData[fmid][famLeaderID] = AccountData[leadid][pID];
	strcopy(FamilyData[fmid][famLeaderName], AccountData[leadid][pName]);
	strcopy(FamilyData[fmid][famName], bname);
	format(FamilyData[fmid][famType], 24, type);
	FamilyData[fmid][famMoney] = 0;
	FamilyData[fmid][famDirtyMoney] = 0;
	AccountData[leadid][pFamily] = fmid;
	AccountData[leadid][pFamilyRank] = 3;

	Iter_Add(Fams, fmid);

	mysql_format(g_SQL, gjhs, sizeof(gjhs), "INSERT INTO `families` SET `ID`=%d, `LeaderID`=%d, `LeaderName`='%e', `Name`='%e', `Money`=%d, `F_Type`='%e'", fmid, FamilyData[fmid][famLeaderID], FamilyData[fmid][famLeaderName], FamilyData[fmid][famName], FamilyData[fmid][famMoney], type);
	mysql_pquery(g_SQL, gjhs, "OnBadsideAdded", "iis", playerid, fmid, type);
	return 1;
}

YCMD:addfamily(playerid, params[], help)
{
	#pragma unused params, help

	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);
	if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);
	if(Iter_Free(Fams) == -1) return SEM(playerid, "Jumlah badside sudah mencapai maksimum!");

	AddFamily_ShowLeaders(playerid);
	return 1;
}

Dialog:AddFamilyLeader(playerid, response, listitem, inputtext[])
{
	#pragma unused inputtext

	if(!response) return 1;

	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	if(listitem < 0 || listitem >= AddFamilyPlayerCount[playerid])
		return 1;

	AddFamilyLeaderID[playerid] = AddFamilyPlayerList[playerid][listitem];
	AddFamily_ShowName(playerid);
	return 1;
}

Dialog:AddFamilyName(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem

	if(!response) return AddFamily_ShowLeaders(playerid);

	if(isnull(inputtext))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Nama family tidak boleh kosong.");
		AddFamily_ShowName(playerid);
		return 1;
	}

	if(strlen(inputtext) > 31)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Panjang nama badside maksimal 31 karakter!");
		AddFamily_ShowName(playerid);
		return 1;
	}

	strcopy(AddFamilyTempName[playerid], inputtext, sizeof(AddFamilyTempName[]));
	AddFamily_ShowType(playerid);
	return 1;
}

Dialog:AddFamilyType(playerid, response, listitem, inputtext[])
{
	#pragma unused inputtext

	if(!response) return AddFamily_ShowName(playerid);

	if(listitem < 0 || listitem >= sizeof(AddFamilyTypes))
		return 1;

	if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

	AddFamily_Create(playerid, AddFamilyTypes[listitem]);
	return 1;
}

YCMD:editfamily(playerid, params[], help)
{
    new fmid, type[24], string[128];
    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    if(sscanf(params, "ds[24]S()[128]", fmid, type, string)) return SUM(playerid, "/editfamily [id] [name]~n~name, leader, money, dirtymoney, type, vault, desk, remove");
    if(!Iter_Contains(Fams, fmid)) return SEM(playerid, "ID Family tersebut tidak valid!");

    if(!strcmp(type, "name", true))
    {
        new newname[32];

        if(sscanf(string, "s[32]", newname)) return SUM(playerid, "/editfamily [id] [name] [nama baru]");
        strcopy(FamilyData[fmid][famName], newname);

        static strrs[144];
        format(strrs, sizeof(strrs), "[ "WHITE"(Garasi Badside): "YELLOW"%s "GREEN"]", FamilyData[fmid][famName]);
        UpdateDynamic3DTextLabelText(FamilyData[fmid][famGarageLabel], Y_GREEN, strrs);

        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah nama Family ID: %d menjadi %s.", AccountData[playerid][pAdminname], fmid, newname);
    }
    else if(!strcmp(type, "leader", true))
    {
        new newid, jeje[158];

        if(sscanf(string, "d", newid)) return SUM(playerid, "/editfamily [id] [leader] [playerid]");
        if(!IsPlayerConnected(newid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
        
        foreach(new i : Player)
        {
            if(FamilyData[fmid][famLeaderID] == AccountData[i][pID])
            {
                AccountData[i][pFamily] = -1;
                AccountData[i][pFamilyRank] = 0;
            }
        }
        mysql_format(g_SQL, jeje, sizeof(jeje), "UPDATE `player_characters` SET `Char_Family` = -1, `Char_FamilyRank` = 0 WHERE `Char_Family` = %d AND `Char_FamilyRank` = 6", FamilyData[fmid][famLeaderID], fmid);
        mysql_pquery(g_SQL, jeje);
        
        FamilyData[fmid][famLeaderID] = AccountData[newid][pID];
        strcopy(FamilyData[fmid][famLeaderName], AccountData[newid][pName]);

        AccountData[newid][pFamily] = fmid;
        AccountData[newid][pFamilyRank] = 6;

        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah ketua Family ID: %d menjadi %s(%d).", AccountData[playerid][pAdminname], fmid, AccountData[newid][pName], newid);
    }
    else if(!strcmp(type, "money", true))
    {
        new ammount;
        if(sscanf(string, "d", ammount)) return SUM(playerid, "/editfamily [id] [money] [jumlah]");
        if(ammount < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah tidak valid!");

        FamilyData[fmid][famMoney] = ammount;
        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah uang Family ID: %d menjadi $%s.", AccountData[playerid][pAdminname], fmid, FormatMoney(FamilyData[fmid][famMoney]));
    }
    else if(!strcmp(type, "dirtymoney", true))
    {
        new ammount;
        if(sscanf(string, "d", ammount)) return SUM(playerid, "/editfamily [id] [dirtymoney] [jumlah]");
        if(ammount < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah tidak valid!");

        FamilyData[fmid][famDirtyMoney] = ammount;
        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah dirty money Family ID: %d menjadi $%s.", AccountData[playerid][pAdminname], fmid, FormatMoney(FamilyData[fmid][famDirtyMoney]));
    }
    else if(!strcmp(type, "vault", true))
    {
        if(DestroyDynamic3DTextLabel(FamilyData[fmid][famVaultLabel]))
            FamilyData[fmid][famVaultLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

        FamilyData[fmid][famVaultWorld] = GetPlayerVirtualWorld(playerid);
        FamilyData[fmid][famVaultInt] = GetPlayerInterior(playerid);

        GetPlayerPos(playerid, FamilyData[fmid][famVaultPos][0], FamilyData[fmid][famVaultPos][1], FamilyData[fmid][famVaultPos][2]);
        FamilyData[fmid][famVaultLabel] = CreateDynamic3DTextLabel("[Y] "WHITE"untuk akses penyimpanan", Y_YELLOW, FamilyData[fmid][famVaultPos][0], FamilyData[fmid][famVaultPos][1], FamilyData[fmid][famVaultPos][2] + 0.35, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, FamilyData[fmid][famVaultWorld], FamilyData[fmid][famVaultInt], -1, 10.00, -1, 0);

        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah posisi brankas Family ID: %d.", AccountData[playerid][pAdminname], fmid);
    }
    else if(!strcmp(type, "type", true))
    {
        new famtype[32];
        if(sscanf(string, "s[32]", famtype))
            return SUM(playerid, "/editfamily [id] [type] [JDM/Mafia/Cartel/MC/Street Gang]");

        if(!(strcmp(famtype, "JDM", true) == 0 || strcmp(famtype, "Mafia", true) == 0 || strcmp(famtype, "Cartel", true) == 0 ||
            strcmp(famtype, "MC", true) == 0 || strcmp(famtype, "Street Gang", true) == 0))
        {
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Tipe families tidak valid! Gunakan: JDM, Mafia, Cartel, MC, Street Gang");
        }

        format(FamilyData[fmid][famType], 32, famtype);
        Badside_Save(fmid);
        SendStaffMessage(Y_LIGHTRED, "%s telah mengubah Type Families ID: %d menjadi %s", AccountData[playerid][pAdminname], fmid, famtype);
    }
    else if(!strcmp(type, "desk", true))
    {
        if(DestroyDynamic3DTextLabel(FamilyData[fmid][famDeskLabel]))
            FamilyData[fmid][famDeskLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

        FamilyData[fmid][famDeskWorld] = GetPlayerVirtualWorld(playerid);
        FamilyData[fmid][famDeskInt] = GetPlayerInterior(playerid);

        GetPlayerPos(playerid, FamilyData[fmid][famDeskPos][0], FamilyData[fmid][famDeskPos][1], FamilyData[fmid][famDeskPos][2]);
        FamilyData[fmid][famDeskLabel] = CreateDynamic3DTextLabel("[Y] "WHITE"untuk akses bos desk", Y_YELLOW, FamilyData[fmid][famDeskPos][0], FamilyData[fmid][famDeskPos][1], FamilyData[fmid][famDeskPos][2] + 0.35, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, FamilyData[fmid][famDeskWorld], FamilyData[fmid][famDeskInt], -1, 10.00, -1, 0);

        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah posisi bos desk Family ID: %d.", AccountData[playerid][pAdminname], fmid);
    }
    else if(!strcmp(type, "garage", true))
    {
        if(DestroyDynamicObject(FamilyData[fmid][famGarageObjid]))
            FamilyData[fmid][famGarageObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
        
        if(DestroyDynamicPickup(FamilyData[fmid][famGaragePickup]))
            FamilyData[fmid][famGaragePickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;
        
        if(DestroyDynamic3DTextLabel(FamilyData[fmid][famGarageLabel]))
            FamilyData[fmid][famGarageLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

        FamilyData[fmid][famGarageWorld] = GetPlayerVirtualWorld(playerid);
        FamilyData[fmid][famGarageInt] = GetPlayerInterior(playerid);

        GetPlayerPos(playerid, FamilyData[fmid][famGaragePos][0], FamilyData[fmid][famGaragePos][1], FamilyData[fmid][famGaragePos][2]);
        FamilyData[fmid][famGarageObjid] = CreateDynamicObject(1316, FamilyData[fmid][famGaragePos][0], FamilyData[fmid][famGaragePos][1], FamilyData[fmid][famGaragePos][2] - 0.9, 0.0, 0.0, 0.0, FamilyData[fmid][famGarageWorld], FamilyData[fmid][famGarageInt], -1, 100.00, 100.00, -1);
        SetDynamicObjectMaterial(FamilyData[fmid][famGarageObjid], 0, 18646, "matcolours", "white", 0x99ff0091);

        FamilyData[fmid][famGaragePickup] = CreateDynamicPickup(1313, 23, FamilyData[fmid][famGaragePos][0], FamilyData[fmid][famGaragePos][1], FamilyData[fmid][famGaragePos][2]-0.05, FamilyData[fmid][famGarageWorld], FamilyData[fmid][famGarageInt], -1, 30.00, -1, 0);
        
        static strrs[144];
        format(strrs, sizeof(strrs), "[ "WHITE"(Garasi Badside): "YELLOW"%s "GREEN"]", FamilyData[fmid][famName]);
        FamilyData[fmid][famGarageLabel] = CreateDynamic3DTextLabel(strrs, Y_GREEN, FamilyData[fmid][famGaragePos][0], FamilyData[fmid][famGaragePos][1], FamilyData[fmid][famGaragePos][2]+0.45, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, FamilyData[fmid][famGarageWorld], FamilyData[fmid][famGarageInt], -1, 10.00, -1, 0);

        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah posisi garage Family ID: %d.", AccountData[playerid][pAdminname], fmid);
    }
    else if(!strcmp(type, "garagespawn", true))
    {
        FamilyData[fmid][famGarageSpWorld] = GetPlayerVirtualWorld(playerid);
        FamilyData[fmid][famGarageSpInt] = GetPlayerInterior(playerid);

        GetPlayerPos(playerid, FamilyData[fmid][famGarageSpPos][0], FamilyData[fmid][famGarageSpPos][1], FamilyData[fmid][famGarageSpPos][2]);
        GetPlayerFacingAngle(playerid, FamilyData[fmid][famGarageSpPos][3]);

        Badside_Save(fmid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengubah posisi garage spawn Family ID: %d.", AccountData[playerid][pAdminname], fmid);
    }
    else if(!strcmp(type, "remove", true))
    {
        if(DestroyDynamic3DTextLabel(FamilyData[fmid][famVaultLabel]))
            FamilyData[fmid][famVaultLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

        if(DestroyDynamic3DTextLabel(FamilyData[fmid][famDeskLabel]))
            FamilyData[fmid][famDeskLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

        if(DestroyDynamicObject(FamilyData[fmid][famGarageObjid]))
            FamilyData[fmid][famGarageObjid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;

        if(DestroyDynamicPickup(FamilyData[fmid][famGaragePickup]))
            FamilyData[fmid][famGaragePickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;
        
        if(DestroyDynamic3DTextLabel(FamilyData[fmid][famGarageLabel]))
            FamilyData[fmid][famGarageLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

        FamilyData[fmid][famLeaderID] = 0;
        FamilyData[fmid][famLeaderName][0] = EOS;
        FamilyData[fmid][famName][0] = EOS;
        FamilyData[fmid][famMoney] = 0;
        FamilyData[fmid][famDirtyMoney] = 0;
        FamilyData[fmid][famVaultWorld] = 0;
        FamilyData[fmid][famVaultInt] = 0;
        FamilyData[fmid][famVaultPos][0] = 0;
        FamilyData[fmid][famVaultPos][1] = 0;
        FamilyData[fmid][famVaultPos][2] = 0;
        FamilyData[fmid][famDeskWorld] = 0;
        FamilyData[fmid][famDeskInt] = 0;
        FamilyData[fmid][famDeskPos][0] = 0;
        FamilyData[fmid][famDeskPos][1] = 0;
        FamilyData[fmid][famDeskPos][2] = 0;

        foreach(new i : Player)
        {
            if(AccountData[i][pFamily] == fmid)
            {
                AccountData[i][pFamily] = -1;
                AccountData[i][pFamilyRank] = 0;
            }
        }

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menghapus Family ID: %d.", AccountData[playerid][pAdminname], fmid);

        new jeje[187];
        mysql_format(g_SQL, jeje, sizeof(jeje), "UPDATE `player_characters` SET `Char_Family` = -1, `Char_FamilyRank` = 0 WHERE `Char_Family` = %d", fmid);
        mysql_pquery(g_SQL, jeje);

        mysql_format(g_SQL, jeje, sizeof(jeje), "DELETE FROM `families` WHERE `ID` = %d", fmid);
        mysql_pquery(g_SQL, jeje);

        mysql_format(g_SQL, jeje, sizeof(jeje), "DELETE FROM `badside_brankas` WHERE `FMID` = %d", fmid);
        mysql_pquery(g_SQL, jeje);

        Iter_Remove(Fams, fmid);
    }
    return 1;
}