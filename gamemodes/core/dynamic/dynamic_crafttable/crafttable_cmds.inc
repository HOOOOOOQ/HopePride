YCMD:addcrafttable(playerid, params[], help)
{
    new ctid = Iter_Free(CraftTables), hjha[258], type, fmid;
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    if(sscanf(params, "dd", fmid, type)) return SUM(playerid, "/addcrafttable [family] [type] (1. Regular | 2. Admin | 3. Drugs | 4. Beers)");
    
    if(!Iter_Contains(Fams, fmid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Family ID tidak valid!");

    if(type < 0 || type > 4)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid type ID (1 - 4)");

    if(ctid <= -1)
	    return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah dynamic Craft Table telah mencapai batas maksimum!");

    GetPlayerPos(playerid, CrafttableData[ctid][Pos][0], CrafttableData[ctid][Pos][1], CrafttableData[ctid][Pos][2]);
    CrafttableData[ctid][Pos][3] = 0.0;
    CrafttableData[ctid][Pos][4] = 0.0;
    GetPlayerFacingAngle(playerid, CrafttableData[ctid][Pos][5]);

    CrafttableData[ctid][World] = GetPlayerVirtualWorld(playerid);
    CrafttableData[ctid][Interior] = GetPlayerInterior(playerid);

    CrafttableData[ctid][Label] = CreateDynamic3DTextLabel("Gunakan "YELLOW"'/usetable' "WHITE"untuk akses table ini", 0xffffffff, CrafttableData[ctid][Pos][0], CrafttableData[ctid][Pos][1], CrafttableData[ctid][Pos][2]+1.5, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, CrafttableData[ctid][World], CrafttableData[ctid][Interior], -1, 10.0, -1, 0);
    CrafttableData[ctid][Object] = CreateDynamicObject(937, CrafttableData[ctid][Pos][0], CrafttableData[ctid][Pos][1], CrafttableData[ctid][Pos][2], CrafttableData[ctid][Pos][3], CrafttableData[ctid][Pos][4], CrafttableData[ctid][Pos][5], CrafttableData[ctid][World], CrafttableData[ctid][Interior], -1, 100.00, 100.00);
    
    CrafttableData[ctid][Family] = fmid;
    CrafttableData[ctid][Type] = type;

    Iter_Add(CraftTables, ctid);

    mysql_format(g_SQL, hjha, sizeof(hjha), "INSERT INTO `crafttables` SET `ID`=%d, `X`='%f', `Y`='%f', `Z`='%f', `Rx`='%f', `Ry`='%f', `Rz`='%f', `World`=%d, `Interior`=%d, `Family` = %d, `Type` = %d",
        ctid, CrafttableData[ctid][Pos][0], CrafttableData[ctid][Pos][1], CrafttableData[ctid][Pos][2], CrafttableData[ctid][Pos][3], CrafttableData[ctid][Pos][4], CrafttableData[ctid][Pos][5], CrafttableData[ctid][World], CrafttableData[ctid][Interior], CrafttableData[ctid][Family], CrafttableData[ctid][Type]);
    mysql_pquery(g_SQL, hjha, "OnCraftTableAdded", "ii", playerid, ctid);
    return 1;
}

YCMD:removecrafttable(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

	new id, strgbg[128];
	if(sscanf(params, "i", id)) return SUM(playerid, "/removecrafttable [id]");
	if(!Iter_Contains(CraftTables, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Craft Table ID!");

    if(CraftTable_BeingEdited(id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "That Craft Table ID sedang diedit oleh admin lain!");

    if(DestroyDynamic3DTextLabel(CrafttableData[id][Label]))
        CrafttableData[id][Label] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

    if(DestroyDynamicObject(CrafttableData[id][Object]))
        CrafttableData[id][Object] = STREAMER_TAG_OBJECT:INVALID_STREAMER_ID;

    CrafttableData[id][Pos][0] = CrafttableData[id][Pos][1] = CrafttableData[id][Pos][2] = CrafttableData[id][Pos][3] = CrafttableData[id][Pos][4] = CrafttableData[id][Pos][5] = 0.0;
    CrafttableData[id][Interior] = CrafttableData[id][World] = 0;
    CrafttableData[id][Family] = -1;
    CrafttableData[id][Type] = 0;

    Iter_Remove(CraftTables, id);

    // resep & bahan milik table ini ikut dihapus
    for(new i; i < MAX_CRAFT_RECIPES; i++)
    {
        if(!Iter_Contains(CraftRecipes, i) || CraftRecipeData[i][rTable] != id) continue;

        Iter_Remove(CraftRecipes, i);
        CraftRecipeData[i][rID] = 0;
        CraftRecipeData[i][rTable] = -1;
        CraftRecipeData[i][rMaterialCount] = 0;
    }

    mysql_format(g_SQL, strgbg, sizeof(strgbg), "DELETE m FROM `crafttable_materials` m INNER JOIN `crafttable_recipes` r ON r.`ID` = m.`Recipe_ID` WHERE r.`Table_ID` = %d", id);
    mysql_pquery(g_SQL, strgbg);

    mysql_format(g_SQL, strgbg, sizeof(strgbg), "DELETE FROM `crafttable_recipes` WHERE `Table_ID` = %d", id);
    mysql_pquery(g_SQL, strgbg);

    mysql_format(g_SQL, strgbg, sizeof(strgbg), "DELETE FROM `crafttables` WHERE `id` = %d", id);
    mysql_pquery(g_SQL, strgbg);
    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s removed Craft Table with ID: %d.", AccountData[playerid][pAdminname], id);
	return 1;
}

YCMD:editcrafttable(playerid, params[], help)
{
	new id, type[24], stredit[128]; 

    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

	if(sscanf(params, "ds[24]S()[128]", id, type, stredit))
    {
        SUM(playerid, "/editcrafttable [id] [name] (pos, interior, virtual, type)");
        return 1;
    }

	if(!Iter_Contains(CraftTables, id)) 
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid Craft Table ID!");

	if(!IsPlayerInRangeOfPoint(playerid, 30.0, CrafttableData[id][Pos][0], CrafttableData[id][Pos][1], CrafttableData[id][Pos][2])) 
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan Craft Table ID tersebut!");

	if(!strcmp(type, "pos", true))
    {
		if(AccountData[playerid][EditingCraftTableID] != -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang berada di dalam mode editing!");

        if(!IsPlayerInRangeOfPoint(playerid, 30.0, CrafttableData[id][Pos][0], CrafttableData[id][Pos][1], CrafttableData[id][Pos][2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan crafting table tersebut!");
        if(CraftTable_BeingEdited(id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Craft Table ID tersebut sedang diedit oleh admin lain!");

		AccountData[playerid][EditingCraftTableID] = id;
		EditDynamicObject(playerid, CrafttableData[id][Object]);

		SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s edited the position of Craft Table ID: %d.", AccountData[playerid][pAdminname], id);
	}
	else if(!strcmp(type, "interior", true))
    {
        GetPlayerPos(playerid, CrafttableData[id][Pos][0], CrafttableData[id][Pos][1], CrafttableData[id][Pos][2]);
		GetPlayerFacingAngle(playerid, CrafttableData[id][Pos][5]);

        CrafttableData[id][World] = GetPlayerVirtualWorld(playerid);
		CrafttableData[id][Interior] = GetPlayerInterior(playerid);
        Crafttable_Save(id);
		Crafttable_Refresh(id);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s set the interior status of Craft Table ID: %d.", AccountData[playerid][pAdminname], id);
    }
	else if(!strcmp(type, "virtual", true))
    {
        new worldid;

        if(sscanf(stredit, "d", worldid))
            return SUM(playerid, "/editcrafttable [id] [virtual] [interior world]");

        CrafttableData[id][World] = worldid;

        Crafttable_Save(id);
		Crafttable_Refresh(id);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s set the virtual world for Craft Table ID: %d to %d.", AccountData[playerid][pAdminname], id, worldid);
    }
	else if(!strcmp(type, "family", true))
    {
        new fams;

        if(sscanf(stredit, "d", fams))
            return SUM(playerid, "/editcrafttable [id] [family] [FID]");

        if(!Iter_Contains(Fams, fams))
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Family ID tidak valid!");

        CrafttableData[id][Family] = fams;

        Crafttable_Save(id);
		Crafttable_Refresh(id);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s set the family access for Craft Table ID: %d to FID %d.", AccountData[playerid][pAdminname], id, fams);
    }
	else if(!strcmp(type, "type", true))
    {
        new typse;

        if(sscanf(stredit, "d", typse))
            return SUM(playerid, "/editcrafttable [id] [type] (1. Regular | 2. Admin | 3. Drugs | 4. Beers)");

        CrafttableData[id][Type] = typse;

        Crafttable_Save(id);
		Crafttable_Refresh(id);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s set the virtual world for Craft Table ID: %d to %d.", AccountData[playerid][pAdminname], id, typse);
    }
	return 1;
}

YCMD:usetable(playerid, params[], help)
{
    if(AccountData[playerid][pFamily] == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan anggota badside/family manapun!");
    if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mencapai setidaknya level 5 karakter!");

    new id = Crafttable_Nearest(playerid);
    if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan craft table manapun!");

    if(AccountData[playerid][pFamily] != CrafttableData[id][Family]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Table ini bukan milik family anda!");
    if(AccountData[playerid][pFamilyRank] < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Aksis ditolak, minimal rank Wakil!");

    new count = Crafttable_GetRecipeCount(id);
    if(!count) return ShowTDN(playerid, NOTIFICATION_ERROR, "Belum ada resep pada craft table ini! Admin dapat menambahkannya dengan /addcraftweapon atau /addcraftitem.");

    static string[8192], req1[512], req2[512], cell[128], row[704];
    strcopy(string, "Name\tRequirements #1\tRequirements #2\n");

    for(new s; s < count && s < MAX_CRAFT_DIALOG; s++)
    {
        new index = Crafttable_GetRecipeSlot(id, s);
        if(index == -1) continue;

        req1[0] = EOS;
        req2[0] = EOS;

        for(new m; m < CraftRecipeData[index][rMaterialCount]; m++)
        {
            format(cell, sizeof(cell), "%s%s: %d/%d", (m == 0 || m == 4) ? "" : " | ", CraftMatItem[index][m], Inventory_Count(playerid, CraftMatItem[index][m]), CraftMatAmount[index][m]);
            if(m < 4) strcat(req1, cell);
            else strcat(req2, cell);
        }

        format(row, sizeof(row), "%s\t%s\t%s\n", CraftRecipeData[index][rName], req1, req2);
        strcat(string, row);
    }

    pCraftTableID[playerid] = id;
    Dialog_Show(playerid, "CraftingTable", DIALOG_STYLE_TABLIST_HEADERS, ""HopePride"HopePride Roleplay "WHITE"- Craft Table", string, "Craft", "Batal");
    return 1;
}

Dialog:CraftingTable(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
    if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda belum memilih pilihan!");

    new tableid = pCraftTableID[playerid];
    if(tableid == -1 || !Iter_Contains(CraftTables, tableid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Craft table tidak ditemukan!");
    if(Crafttable_Nearest(playerid) != tableid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan craft table tersebut!");
    if(AccountData[playerid][pFamily] != CrafttableData[tableid][Family]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Table ini bukan milik family anda!");
    if(AccountData[playerid][pFamilyRank] < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Aksis ditolak, minimal rank Wakil!");
    if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

    new index = Crafttable_GetRecipeSlot(tableid, listitem);
    if(index == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Resep tidak ditemukan!");
    if(!Crafttable_CanCraft(playerid, index)) return 1;

    Crafttable_TakeMaterials(playerid, index);

    pCraftTableRecipe[playerid] = index;
    AccountData[playerid][pActivityTime] = 1;
    pCraftingTableTimer[playerid] = true;
    PlayerTextDrawSetString(playerid, ProgressBar[playerid][1], "MERAKIT");
    ShowProgressBar(playerid);

    ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, true);
    return 1;
}

YCMD:addcraftweapon(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    new tableid, weaponid, ammo, money, ammotype[16], name[32];
    if(sscanf(params, "dddds[16]S()[32]", tableid, weaponid, ammo, money, ammotype, name))
        return SUM(playerid, "/addcraftweapon [tableid] [weaponid] [ammo] [dirty money] [standar/surplus] [nama resep]");

    if(!Iter_Contains(CraftTables, tableid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Craft Table ID tidak valid!");
    if(weaponid < 1 || weaponid > 46) return ShowTDN(playerid, NOTIFICATION_ERROR, "Weapon ID harus 1 - 46!");
    if(ammo < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah ammo minimal 1!");
    if(money < 0) money = 0;
    if(isnull(name)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Nama resep tidak boleh kosong!");

    new atype;
    if(!strcmp(ammotype, "standar", true)) atype = AMMO_TYPE_STANDARD;
    else if(!strcmp(ammotype, "surplus", true)) atype = AMMO_TYPE_SURPLUS;
    else return ShowTDN(playerid, NOTIFICATION_ERROR, "Tipe ammo hanya boleh 'standar' atau 'surplus'!");

    new query[512];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `crafttable_recipes` (`Table_ID`, `Name`, `Result_Type`, `Weapon_ID`, `Ammo_Type`, `Ammo`, `Dirty_Money`) VALUES (%d, '%e', 0, %d, %d, %d, %d)", tableid, name, weaponid, atype, ammo, money);
    mysql_pquery(g_SQL, query, "OnCraftRecipeCreated", "i", playerid);
    return 1;
}

#define CRAFTITEM_PER_PAGE 25

new CraftItemTableID[MAX_PLAYERS];
new CraftItemSelected[MAX_PLAYERS];
new CraftItemPage[MAX_PLAYERS];
new CraftItemAmount[MAX_PLAYERS];
new CraftItemMoney[MAX_PLAYERS];
new CraftItemName[MAX_PLAYERS][32];
new CraftItemTableCount[MAX_PLAYERS];
new CraftItemTableList[MAX_PLAYERS][MAX_CRAFTTABLES];

static CraftItem_GetTypeName(type, dest[], size)
{
	static const names[5][] = {"None", "Regular", "Admin", "Drugs", "Beers"};
	if(type < 0 || type > 4) format(dest, size, "None");
	else format(dest, size, "%s", names[type]);
	return 1;
}

static CraftItem_ShowTables(playerid)
{
	static string[8192], line[160], typename[16];
	string[0] = EOS;
	strcat(string, "ID\tFamily\tTipe\n", sizeof(string));
	CraftItemTableCount[playerid] = 0;

	foreach(new i : CraftTables)
	{
		CraftItem_GetTypeName(CrafttableData[i][Type], typename, sizeof(typename));
		format(line, sizeof(line), "%d\t%s\t%s\n", i, GetFamilyName(CrafttableData[i][Family]), typename);
		strcat(string, line, sizeof(string));

		CraftItemTableList[playerid][CraftItemTableCount[playerid]] = i;
		CraftItemTableCount[playerid]++;
	}

	if(!CraftItemTableCount[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Belum ada craft table! Buat terlebih dahulu dengan /addcrafttable.");

	Dialog_Show(playerid, "CraftItemPickTable", DIALOG_STYLE_TABLIST_HEADERS, ""HopePride"HopePride Roleplay "WHITE"- Add Craft Item", string, "Pilih", "Batal");
	return 1;
}

static CraftItem_ShowItems(playerid, page)
{
	new total = sizeof(g_aInventoryItems), start;
	static string[4096], line[112];

	if(page < 1) page = 1;
	start = (page - 1) * CRAFTITEM_PER_PAGE;
	if(start >= total) page = 1, start = 0;

	new end = start + CRAFTITEM_PER_PAGE;
	if(end > total) end = total;

	string[0] = EOS;
	for(new i = start; i < end; i++)
	{
		format(line, sizeof(line), "ID %d: %s (model %d)\n", i, g_aInventoryItems[i][e_InventoryItem], g_aInventoryItems[i][e_InventoryModel]);
		strcat(string, line, sizeof(string));
	}

	if(page > 1) strcat(string, "<< Halaman Sebelumnya\n", sizeof(string));
	if(end < total) strcat(string, ">> Halaman Berikutnya\n", sizeof(string));

	CraftItemPage[playerid] = page;
	CraftItemSelected[playerid] = -1;

	Dialog_Show(playerid, "CraftItemPickItem", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Pilih Item Craft", string, "Pilih", "Kembali");
	return 1;
}

static CraftItem_ShowAmount(playerid)
{
	new itemid = CraftItemSelected[playerid], body[192];
	if(itemid < 0 || itemid >= sizeof(g_aInventoryItems))
		return CraftItem_ShowItems(playerid, CraftItemPage[playerid]);

	format(body, sizeof(body), "Item: %s (ID %d)\n\nMasukkan jumlah item yang dihasilkan:", g_aInventoryItems[itemid][e_InventoryItem], itemid);
	Dialog_Show(playerid, "CraftItemInputAmount", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Jumlah Item", body, "Lanjut", "Kembali");
	return 1;
}

static CraftItem_ShowMoney(playerid)
{
	new body[192];
	format(body, sizeof(body), "Jumlah item: %d\n\nMasukkan dirty money yang dibutuhkan (0 jika gratis):", CraftItemAmount[playerid]);
	Dialog_Show(playerid, "CraftItemInputMoney", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Dirty Money", body, "Lanjut", "Kembali");
	return 1;
}

static CraftItem_ShowName(playerid)
{
	new body[224];
	format(body, sizeof(body), "Item: %s x%d\nDirty money: $%d\n\nMasukkan nama resep (maks. 31 karakter):", g_aInventoryItems[CraftItemSelected[playerid]][e_InventoryItem], CraftItemAmount[playerid], CraftItemMoney[playerid]);
	Dialog_Show(playerid, "CraftItemInputName", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Nama Resep", body, "Buat", "Kembali");
	return 1;
}

static CraftItem_Save(playerid)
{
	new tableid = CraftItemTableID[playerid];
	new itemid = CraftItemSelected[playerid];
	new amount = CraftItemAmount[playerid];
	new money = CraftItemMoney[playerid];

	if(!Iter_Contains(CraftTables, tableid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Craft Table ID tidak valid!");
	if(itemid < 0 || itemid >= sizeof(g_aInventoryItems))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Item ID tidak valid!");
	if(amount < 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah item minimal 1!");

	new query[512];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `crafttable_recipes` (`Table_ID`, `Name`, `Result_Type`, `Item_Name`, `Item_Model`, `Item_Amount`, `Dirty_Money`) VALUES (%d, '%e', 1, '%e', %d, %d, %d)", tableid, CraftItemName[playerid], g_aInventoryItems[itemid][e_InventoryItem], g_aInventoryItems[itemid][e_InventoryModel], amount, money);
	mysql_pquery(g_SQL, query, "OnCraftRecipeCreated", "i", playerid);
	return 1;
}

YCMD:addcraftitem(playerid, params[], help)
{
	if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
	if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

	CraftItem_ShowTables(playerid);
	return 1;
}

Dialog:CraftItemPickTable(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	if(listitem < 0 || listitem >= CraftItemTableCount[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pilihan tidak valid!");

	CraftItemTableID[playerid] = CraftItemTableList[playerid][listitem];
	CraftItem_ShowItems(playerid, 1);
	return 1;
}

Dialog:CraftItemPickItem(playerid, response, listitem, inputtext[])
{
	if(!response) return CraftItem_ShowTables(playerid);

	new total = sizeof(g_aInventoryItems);
	new page = CraftItemPage[playerid];
	new start = (page - 1) * CRAFTITEM_PER_PAGE;
	new end = start + CRAFTITEM_PER_PAGE;
	if(end > total) end = total;

	new visible = end - start;
	if(listitem >= 0 && listitem < visible)
	{
		CraftItemSelected[playerid] = start + listitem;
		CraftItem_ShowAmount(playerid);
		return 1;
	}

	new nav = listitem - visible;
	new hasPrev = (page > 1);
	new hasNext = (end < total);

	if(hasPrev && nav == 0) return CraftItem_ShowItems(playerid, page - 1);
	if(hasNext && nav == ((hasPrev) ? 1 : 0)) return CraftItem_ShowItems(playerid, page + 1);
	return 1;
}

Dialog:CraftItemInputAmount(playerid, response, listitem, inputtext[])
{
	if(!response) return CraftItem_ShowItems(playerid, CraftItemPage[playerid]);

	if(!IsNumericEx(inputtext))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah harus berupa angka!");
		return CraftItem_ShowAmount(playerid);
	}

	new amount = strval(inputtext);
	if(amount < 1)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah item minimal 1!");
		return CraftItem_ShowAmount(playerid);
	}

	CraftItemAmount[playerid] = amount;
	CraftItem_ShowMoney(playerid);
	return 1;
}

Dialog:CraftItemInputMoney(playerid, response, listitem, inputtext[])
{
	if(!response) return CraftItem_ShowAmount(playerid);

	if(!IsNumericEx(inputtext))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Dirty money harus berupa angka!");
		return CraftItem_ShowMoney(playerid);
	}

	new money = strval(inputtext);
	if(money < 0)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Dirty money tidak boleh negatif!");
		return CraftItem_ShowMoney(playerid);
	}

	CraftItemMoney[playerid] = money;
	CraftItem_ShowName(playerid);
	return 1;
}

Dialog:CraftItemInputName(playerid, response, listitem, inputtext[])
{
	if(!response) return CraftItem_ShowMoney(playerid);

	if(isnull(inputtext))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Nama resep tidak boleh kosong!");
		return CraftItem_ShowName(playerid);
	}
	if(strlen(inputtext) > 31)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Nama resep maksimal 31 karakter!");
		return CraftItem_ShowName(playerid);
	}

	format(CraftItemName[playerid], sizeof(CraftItemName[]), "%s", inputtext);
	CraftItem_Save(playerid);
	return 1;
}

YCMD:craftitemlist(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

    new page = 1;
    sscanf(params, "d", page);
    if(page < 1) page = 1;

    new perpage = 15, start = (page - 1) * perpage, end = start + perpage, total = sizeof(g_aInventoryItems), str[144];
    if(start >= total) return ShowTDN(playerid, NOTIFICATION_ERROR, "Halaman tidak ada!");

    if(end > total) end = total;

    SendClientMessage(playerid, Y_LIGHTRED, sprintf("Daftar item crafting (halaman %d):", page));
    for(new i = start; i < end; i++)
    {
        format(str, sizeof(str), "ID %d: %s (model %d)", i, g_aInventoryItems[i][e_InventoryItem], g_aInventoryItems[i][e_InventoryModel]);
        SendClientMessage(playerid, X11_WHITE, str);
    }
    return 1;
}

YCMD:addcraftmaterial(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    new recipeid, itemid, amount;
    if(sscanf(params, "ddd", recipeid, itemid, amount))
        return SUM(playerid, "/addcraftmaterial [recipeid] [itemid] [jumlah]");

    new index = Crafttable_GetRecipeIndex(recipeid);
    if(index == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Recipe ID tidak valid! Cek /listcraftrecipe [tableid].");
    if(itemid < 0 || itemid >= sizeof(g_aInventoryItems)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Item ID tidak valid! Gunakan /craftitemlist.");
    if(amount < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah bahan minimal 1!");
    if(CraftRecipeData[index][rMaterialCount] >= MAX_CRAFT_MATERIALS) return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Maksimal %d bahan per resep!", MAX_CRAFT_MATERIALS));

    for(new m; m < CraftRecipeData[index][rMaterialCount]; m++)
        if(!strcmp(CraftMatItem[index][m], g_aInventoryItems[itemid][e_InventoryItem], true))
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Bahan tersebut sudah ada di resep ini! Hapus dulu dengan /delcraftmaterial.");

    new query[256];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `crafttable_materials` (`Recipe_ID`, `Item`, `Amount`) VALUES (%d, '%e', %d)", recipeid, g_aInventoryItems[itemid][e_InventoryItem], amount);
    mysql_pquery(g_SQL, query, "OnCraftRecipesChanged", "i", playerid);
    return 1;
}

YCMD:delcraftmaterial(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    new recipeid, itemid;
    if(sscanf(params, "dd", recipeid, itemid))
        return SUM(playerid, "/delcraftmaterial [recipeid] [itemid]");

    if(Crafttable_GetRecipeIndex(recipeid) == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Recipe ID tidak valid!");
    if(itemid < 0 || itemid >= sizeof(g_aInventoryItems)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Item ID tidak valid! Gunakan /craftitemlist.");

    new query[256];
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `crafttable_materials` WHERE `Recipe_ID` = %d AND `Item` = '%e'", recipeid, g_aInventoryItems[itemid][e_InventoryItem]);
    mysql_pquery(g_SQL, query, "OnCraftRecipesChanged", "i", playerid);
    return 1;
}

YCMD:delcraftrecipe(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    new recipeid, query[256];
    if(sscanf(params, "d", recipeid)) return SUM(playerid, "/delcraftrecipe [recipeid]");

    if(Crafttable_GetRecipeIndex(recipeid) == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Recipe ID tidak valid!");

    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `crafttable_recipes` WHERE `ID` = %d", recipeid);
    mysql_tquery(g_SQL, query, "OnCraftRecipeDeleteMaterials", "ii", playerid, recipeid);
    return 1;
}

YCMD:editcraftrecipe(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    new recipeid, field[16], value[64];
    if(sscanf(params, "ds[16]S()[64]", recipeid, field, value))
        return SUM(playerid, "/editcraftrecipe [recipeid] [name/money/ammo/ammotype/amount] [value]");

    if(Crafttable_GetRecipeIndex(recipeid) == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Recipe ID tidak valid!");

    new query[256];
    if(!strcmp(field, "name", true))
    {
        if(isnull(value)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Nama tidak boleh kosong!");
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `crafttable_recipes` SET `Name` = '%e' WHERE `ID` = %d", value, recipeid);
    }
    else if(!strcmp(field, "money", true) || !strcmp(field, "ammo", true) || !strcmp(field, "amount", true))
    {
        if(!IsNumericEx(value)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Nilai harus berupa angka!");
        new num = strval(value);
        if(num < 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Nilai tidak boleh negatif!");

        if(!strcmp(field, "money", true))
            mysql_format(g_SQL, query, sizeof(query), "UPDATE `crafttable_recipes` SET `Dirty_Money` = %d WHERE `ID` = %d", num, recipeid);
        else if(!strcmp(field, "ammo", true))
            mysql_format(g_SQL, query, sizeof(query), "UPDATE `crafttable_recipes` SET `Ammo` = %d WHERE `ID` = %d", num, recipeid);
        else
            mysql_format(g_SQL, query, sizeof(query), "UPDATE `crafttable_recipes` SET `Item_Amount` = %d WHERE `ID` = %d", num, recipeid);
    }
    else if(!strcmp(field, "ammotype", true))
    {
        new atype;
        if(!strcmp(value, "standar", true)) atype = AMMO_TYPE_STANDARD;
        else if(!strcmp(value, "surplus", true)) atype = AMMO_TYPE_SURPLUS;
        else return ShowTDN(playerid, NOTIFICATION_ERROR, "Tipe ammo hanya boleh 'standar' atau 'surplus'!");

        mysql_format(g_SQL, query, sizeof(query), "UPDATE `crafttable_recipes` SET `Ammo_Type` = %d WHERE `ID` = %d", atype, recipeid);
    }
    else return ShowTDN(playerid, NOTIFICATION_ERROR, "Field hanya: name, money, ammo, ammotype, amount");

    mysql_pquery(g_SQL, query, "OnCraftRecipesChanged", "i", playerid);
    return 1;
}

YCMD:listcraftrecipe(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

    new tableid;
    if(sscanf(params, "d", tableid)) return SUM(playerid, "/listcraftrecipe [tableid]");
    if(!Iter_Contains(CraftTables, tableid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Craft Table ID tidak valid!");

    new count = Crafttable_GetRecipeCount(tableid);
    if(!count) return ShowTDN(playerid, NOTIFICATION_ERROR, "Belum ada resep pada craft table ini!");

    new str[144];
    SendClientMessage(playerid, Y_LIGHTRED, sprintf("Resep craft table ID %d (%d resep):", tableid, count));

    for(new s; s < count; s++)
    {
        new index = Crafttable_GetRecipeSlot(tableid, s);
        if(index == -1) continue;

        if(CraftRecipeData[index][rResultType] == 0)
            format(str, sizeof(str), "ID %d: %s | weapon %d | ammo %d %s | $%d", CraftRecipeData[index][rID], CraftRecipeData[index][rName], CraftRecipeData[index][rWeaponID], CraftRecipeData[index][rAmmo], (CraftRecipeData[index][rAmmoType] == AMMO_TYPE_SURPLUS) ? "surplus" : "standar", CraftRecipeData[index][rDirtyMoney]);
        else
            format(str, sizeof(str), "ID %d: %s | item %s x%d | $%d", CraftRecipeData[index][rID], CraftRecipeData[index][rName], CraftRecipeData[index][rItemName], CraftRecipeData[index][rItemAmount], CraftRecipeData[index][rDirtyMoney]);

        SendClientMessage(playerid, X11_WHITE, str);
    }
    return 1;
}

YCMD:craftrecipehelp(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 7) return PermissionError(playerid);

    SendClientMessage(playerid, Y_LIGHTRED, "=== Command Dynamic Craft Recipe ===");
    SendClientMessage(playerid, X11_WHITE, "/addcraftweapon [tableid] [weaponid] [ammo] [dirty money] [standar/surplus] [nama]");
    SendClientMessage(playerid, X11_WHITE, "/addcraftitem - dialog pilih table, item, jumlah, dirty money, nama resep");
    SendClientMessage(playerid, X11_WHITE, "/addcraftmaterial [recipeid] [itemid] [jumlah]");
    SendClientMessage(playerid, X11_WHITE, "/delcraftmaterial [recipeid] [itemid]");
    SendClientMessage(playerid, X11_WHITE, "/editcraftrecipe [recipeid] [name/money/ammo/ammotype/amount] [value]");
    SendClientMessage(playerid, X11_WHITE, "/delcraftrecipe [recipeid]");
    SendClientMessage(playerid, X11_WHITE, "/listcraftrecipe [tableid] | /craftitemlist [halaman]");
    return 1;
}

forward OnCraftRecipeCreated(playerid);
public OnCraftRecipeCreated(playerid)
{
    new id = cache_insert_id();
    Crafttable_ReloadRecipes();

    if(IsPlayerConnected(playerid))
        ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Resep berhasil dibuat (ID: %d). Tambahkan bahan dengan /addcraftmaterial %d [itemid] [jumlah]", id, id));
    return 1;
}

forward OnCraftRecipesChanged(playerid);
public OnCraftRecipesChanged(playerid)
{
    Crafttable_ReloadRecipes();

    if(IsPlayerConnected(playerid))
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Data resep berhasil diperbarui.");
    return 1;
}

forward OnCraftRecipeDeleteMaterials(playerid, recipeid);
public OnCraftRecipeDeleteMaterials(playerid, recipeid)
{
    new query[256];
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `crafttable_materials` WHERE `Recipe_ID` = %d", recipeid);
    mysql_tquery(g_SQL, query, "OnCraftRecipesChanged", "i", playerid);
    return 1;
}

