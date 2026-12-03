YCMD:addkanabis(playerid, params[], help)
{
    new Float:wpx, Float:wpy, Float:wpz, query[512], kanabisid = Iter_Free(Kanabises);
    if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    if(kanabisid == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah dynamic Kanabis sudah maksimal!");

    GetPlayerPos(playerid, wpx, wpy, wpz);

    KanabisData[kanabisid][kanabisModel] = 19473;
    KanabisData[kanabisid][kanabisPos][0] = wpx;
    KanabisData[kanabisid][kanabisPos][1] = wpy;
    KanabisData[kanabisid][kanabisPos][2] = wpz;
    KanabisData[kanabisid][kanabisPos][3] = KanabisData[kanabisid][kanabisPos][4] = KanabisData[kanabisid][kanabisPos][5] = 0.0;
    KanabisData[kanabisid][kanabisInterior] = GetPlayerInterior(playerid);
    KanabisData[kanabisid][kanabisWorld] = GetPlayerVirtualWorld(playerid);

    KanabisData[kanabisid][kanabisObject] = CreateDynamicObject(KanabisData[kanabisid][kanabisModel], KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[kanabisid][kanabisPos][2], KanabisData[kanabisid][kanabisPos][3], KanabisData[kanabisid][kanabisPos][4], KanabisData[kanabisid][kanabisPos][5], KanabisData[kanabisid][kanabisWorld], KanabisData[kanabisid][kanabisInterior], -1, 50.0, 50.0);
    KanabisData[kanabisid][kanabisArea] = CreateDynamicSphere(KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[kanabisid][kanabisPos][2] + 1.7, 3.5, KanabisData[kanabisid][kanabisWorld], KanabisData[kanabisid][kanabisInterior], -1);
	
	Iter_Add(Kanabises, kanabisid);

    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `kanabis` SET `id`='%d', `kanabisModel`='%d', `kanabisX`='%f', `kanabisY`='%f', `kanabisZ`='%f', `kanabisRx`='%f', `kanabisRy`='%f', `kanabisRz`='%f', `kanabisInterior`='%d', `kanabisWorld`='%d'", kanabisid, KanabisData[kanabisid][kanabisModel], KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[kanabisid][kanabisPos][2], KanabisData[kanabisid][kanabisPos][3], KanabisData[kanabisid][kanabisPos][4], KanabisData[kanabisid][kanabisPos][5], GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
	mysql_pquery(g_SQL, query, "OnKanabisCreated", "ii", playerid, kanabisid);
    return 1;
}

YCMD:removekanabis(playerid, params[], help)
{
    if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

	new kanabisid, dwdstr[128];
	if(sscanf(params, "i", kanabisid)) return SUM(playerid, "/removekanabis [id]");
	if(!Iter_Contains(Kanabises, kanabisid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID Kanabis tidak valid!");

    if(DestroyDynamicObject(KanabisData[kanabisid][kanabisObject]))
        KanabisData[kanabisid][kanabisObject] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;

    if(DestroyDynamicArea(KanabisData[kanabisid][kanabisArea]))
        KanabisData[kanabisid][kanabisArea] = STREAMER_TAG_AREA: INVALID_STREAMER_ID;

    KanabisData[kanabisid][kanabisPos][0] = KanabisData[kanabisid][kanabisPos][1] = KanabisData[kanabisid][kanabisPos][2] = KanabisData[kanabisid][kanabisPos][3] = KanabisData[kanabisid][kanabisPos][4] = KanabisData[kanabisid][kanabisPos][5] = 0.0;
    KanabisData[kanabisid][kanabisInterior] = KanabisData[kanabisid][kanabisWorld] = 0;

    mysql_format(g_SQL, dwdstr, sizeof(dwdstr), "DELETE FROM `kanabis` WHERE `id` = '%d'", kanabisid);
    mysql_pquery(g_SQL, dwdstr);

    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menghapus Kanabis dengan ID: %d.", AccountData[playerid][pAdminname], kanabisid);
	
	Iter_Remove(Kanabises, kanabisid);
	return 1;
}

YCMD:gotokanabis(playerid, params[], help)
{
	new kanabisid;
	if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);
		
	if(sscanf(params, "d", kanabisid))
		return SUM(playerid, "/gotokanabis [id]");

	if(!Iter_Contains(Kanabises, kanabisid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID Kanabis tersebut tidak valid!");

	SetPlayerPositionEx(playerid, KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[kanabisid][kanabisPos][2], KanabisData[kanabisid][kanabisPos][5]);
    SetPlayerInteriorEx(playerid, KanabisData[kanabisid][kanabisInterior]);
    SetPlayerVirtualWorldEx(playerid, KanabisData[kanabisid][kanabisWorld]);

	AccountData[playerid][pInDoor] = -1;
	AccountData[playerid][pInHouse] = -1;
    AccountData[playerid][pInBiz] = -1;
	AccountData[playerid][pInRusun] = -1;
    AccountData[playerid][pInGudang] = -1;
	return 1;
}

YCMD:editkanabis(playerid, params[], help)
{
	new kanabisid, type[24], wsredit[128]; 

    if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

	if(sscanf(params, "ds[24]S()[128]", kanabisid, type, wsredit))
        return SUM(playerid, "/editkanabis [id] [name]~n~pos, interior, virtual");

	if(!Iter_Contains(Kanabises, kanabisid)) 
		return ShowTDN(playerid, NOTIFICATION_ERROR, "ID Kanabis tidak valid!");

	if(!IsPlayerInRangeOfPoint(playerid, 30.0, KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[kanabisid][kanabisPos][2])) 
	    return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan ID Kanabis tersebut!");

	if(!strcmp(type, "pos", true))
    {
		if(AccountData[playerid][EditingKanabisID] != -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang berada dalam mode editing!");

		AccountData[playerid][EditingKanabisID] = kanabisid;
		EditDynamicObject(playerid, KanabisData[kanabisid][kanabisObject]);

		SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengedit posisi Kanabis ID: %d.", AccountData[playerid][pAdminname], kanabisid);
	}

	else if(!strcmp(type, "interior", true))
    {
        GetPlayerPos(playerid, KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[kanabisid][kanabisPos][2]);
		GetPlayerFacingAngle(playerid, KanabisData[kanabisid][kanabisPos][5]);

        KanabisData[kanabisid][kanabisWorld] = GetPlayerVirtualWorld(playerid);
		KanabisData[kanabisid][kanabisInterior] = GetPlayerInterior(playerid);
        Kanabis_Save(kanabisid);

        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menetapkan status interior untuk Kanabis ID: %d menjadi %d.", AccountData[playerid][pAdminname], kanabisid, GetPlayerVirtualWorld(playerid));
    }

	else if(!strcmp(type, "virtual", true))
    {
        new worldid;

        if(sscanf(wsredit, "d", worldid))
            return SUM(playerid, "/editkanabis [id] [virtual] [virtual world]");

        KanabisData[kanabisid][kanabisWorld] = worldid;

        Kanabis_Save(kanabisid);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menetapkan virtual world untuk Kanabis ID: %d menjadi %d.", AccountData[playerid][pAdminname], kanabisid, worldid);
    }
	return 1;
}

/**
 * Tanam kanabis sendiri di rumah / gudang.
 * Butuh: Pot Kanabis, Lampu UV, Lampu Grow, Bibit Kanabis.
 */
YCMD:tanamkanabis(playerid, params[], help)
{
	#pragma unused params, help

	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum login/spawn!");
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki untuk menanam!");
	if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

	new placeType, placeID;
	if(!KanabisPlant_GetPlace(playerid, placeType, placeID))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dalam rumah milik sendiri atau gudang sewaan!");

	if(KanabisPlant_CountAt(playerid, placeType, placeID) >= CANNABIS_MAX_PER_PLACE)
		return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Maksimal %d pot kanabis per properti!", CANNABIS_MAX_PER_PLACE));

	if(!PlayerHasItem(playerid, "Pot Kanabis")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Pot Kanabis!");
	if(!PlayerHasItem(playerid, "Lampu UV")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Lampu UV!");
	if(!PlayerHasItem(playerid, "Lampu Grow")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Lampu Grow!");
	if(!PlayerHasItem(playerid, "Bibit Kanabis")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Bibit Kanabis!");

	new slot = Iter_Free(KanabisPlants);
	if(slot == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Slot tanaman kanabis di server sudah penuh!");

	Inventory_Remove(playerid, "Pot Kanabis", 1);
	Inventory_Remove(playerid, "Lampu UV", 1);
	Inventory_Remove(playerid, "Lampu Grow", 1);
	Inventory_Remove(playerid, "Bibit Kanabis", 1);

	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);

	KanabisPlantData[slot][plantDBID] = 0;
	KanabisPlantData[slot][plantOwnerID] = AccountData[playerid][pID];
	strcopy(KanabisPlantData[slot][plantOwnerName], GetPlayerRoleplayName(playerid), 24);
	KanabisPlantData[slot][plantPlaceType] = placeType;
	KanabisPlantData[slot][plantPlaceID] = placeID;
	KanabisPlantData[slot][plantPos][0] = x;
	KanabisPlantData[slot][plantPos][1] = y;
	KanabisPlantData[slot][plantPos][2] = z;
	KanabisPlantData[slot][plantInterior] = GetPlayerInterior(playerid);
	KanabisPlantData[slot][plantWorld] = GetPlayerVirtualWorld(playerid);
	KanabisPlantData[slot][plantStage] = 0;
	KanabisPlantData[slot][plantWateredAt] = gettime();
	KanabisPlantData[slot][plantPlantedAt] = gettime();
	KanabisPlantData[slot][plantDead] = false;
	KanabisPlantData[slot][plantNotify] = false;

	Iter_Add(KanabisPlants, slot);
	KanabisPlant_Rebuild(slot);

	static query[512];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `kanabis_plants` (`OwnerID`, `OwnerName`, `PlaceType`, `PlaceID`, `PosX`, `PosY`, `PosZ`, `Interior`, `World`, `Stage`, `WateredAt`, `PlantedAt`, `Dead`) VALUES (%d, '%e', %d, %d, %f, %f, %f, %d, %d, 0, %d, %d, 0)",
		AccountData[playerid][pID], GetPlayerRoleplayName(playerid), placeType, placeID, x, y, z, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid), gettime(), gettime());
	mysql_pquery(g_SQL, query, "KanabisPlant_OnCreated", "ii", playerid, slot);

	PlayerPlaySound(playerid, 5201, 0.0, 0.0, 0.0);
	return 1;
}

/**
 * Siram tanaman terdekat menggunakan 1 Air.
 */
YCMD:siramkanabis(playerid, params[], help)
{
	#pragma unused params, help

	new slot = KanabisPlant_Nearest(playerid, 3.0);
	if(slot == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada tanaman kanabis di dekat anda!");
	if(KanabisPlantData[slot][plantOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tanaman ini bukan milik anda!");

	if(KanabisPlantData[slot][plantDead]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tanaman ini sudah mati. Gunakan /cabutkanabis.");
	if(KanabisPlantData[slot][plantStage] >= CANNABIS_STAGE_MAX) return ShowTDN(playerid, NOTIFICATION_INFO, "Tanaman sudah siap panen. Gunakan /panenkanabis.");

	new now = gettime(), sisa = (KanabisPlantData[slot][plantWateredAt] + CANNABIS_WATER_INTERVAL) - now;
	if(sisa > 0) return ShowTDN(playerid, NOTIFICATION_WARNING, sprintf("Tanaman belum perlu disiram, coba lagi dalam %d detik.", sisa));

	if(!PlayerHasItem(playerid, "Air")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda membutuhkan Air untuk menyiram tanaman!");

	Inventory_Remove(playerid, "Air", 1);
	ShowItemBox(playerid, "Air", "Removed 1x", 19570, 5);

	KanabisPlantData[slot][plantStage]++;
	KanabisPlantData[slot][plantWateredAt] = now;
	KanabisPlantData[slot][plantNotify] = false;

	KanabisPlant_Save(slot);
	KanabisPlant_UpdateLabel(slot);

	ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, false, false, false, false, 0, true);

	if(KanabisPlantData[slot][plantStage] >= CANNABIS_STAGE_MAX)
		ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tanaman kanabis siap panen! Gunakan /panenkanabis.");
	else
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Tanaman disiram (tahap %d/%d).", KanabisPlantData[slot][plantStage], CANNABIS_STAGE_MAX));

	return 1;
}

/**
 * Panen tanaman matang -> Daun Ganja + peralatan tanam dikembalikan.
 */
YCMD:panenkanabis(playerid, params[], help)
{
	#pragma unused params, help

	new slot = KanabisPlant_Nearest(playerid, 3.0);
	if(slot == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada tanaman kanabis di dekat anda!");
	if(KanabisPlantData[slot][plantOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tanaman ini bukan milik anda!");

	if(KanabisPlantData[slot][plantDead]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tanaman ini mati dan tidak bisa dipanen!");
	if(KanabisPlantData[slot][plantStage] < CANNABIS_STAGE_MAX) return ShowTDN(playerid, NOTIFICATION_WARNING, "Tanaman belum siap panen, rajin disiram dulu!");

	new amount = RandomEx(CANNABIS_HARVEST_MIN, CANNABIS_HARVEST_MAX);
	new Float:addWeight = float((amount * GetItemWeight("Daun Ganja")) + GetItemWeight("Pot Kanabis") + GetItemWeight("Lampu UV") + GetItemWeight("Lampu Grow")) / 1000;
	if(GetTotalWeightFloat(playerid) + addWeight > GetPlayerInventoryWeight(playerid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda tidak cukup untuk menampung hasil panen & peralatan!");

	KanabisPlant_Destroy(slot, true);

	Inventory_Add(playerid, "Daun Ganja", 19473, amount);
	ShowItemBox(playerid, "Daun Ganja", sprintf("Received %dx", amount), 19473, 5);

	Inventory_Add(playerid, "Pot Kanabis", CANNABIS_POT_MODEL, 1);
	Inventory_Add(playerid, "Lampu UV", 19620, 1);
	Inventory_Add(playerid, "Lampu Grow", 19621, 1);

	ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.0, false, false, false, false, 0, true);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Panen berhasil! Anda mendapat %d Daun Ganja. Peralatan tanam dikembalikan.", amount));
	return 1;
}

/**
 * Cabut tanaman yang sudah mati.
 */
YCMD:cabutkanabis(playerid, params[], help)
{
	#pragma unused params, help

	new slot = KanabisPlant_Nearest(playerid, 3.0);
	if(slot == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada tanaman kanabis di dekat anda!");
	if(KanabisPlantData[slot][plantOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tanaman ini bukan milik anda!");

	if(!KanabisPlantData[slot][plantDead])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya tanaman mati yang dapat dicabut. Gunakan /panenkanabis jika sudah siap panen.");

	KanabisPlant_Destroy(slot, true);

	Inventory_Add(playerid, "Pot Kanabis", CANNABIS_POT_MODEL, 1);
	Inventory_Add(playerid, "Lampu UV", 19620, 1);
	Inventory_Add(playerid, "Lampu Grow", 19621, 1);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tanaman mati dicabut. Peralatan tanam dikembalikan ke inventory.");
	return 1;
}

/**
 * Daftar tanaman milik pemain beserta statusnya.
 */
YCMD:cekanabis(playerid, params[], help)
{
	#pragma unused params, help

	static string[2048], line[160];
	new count, now = gettime();

	format(string, sizeof(string), "ID\tStatus\tLokasi\tAksi\n");

	foreach(new i : KanabisPlants)
	{
		if(KanabisPlantData[i][plantOwnerID] != AccountData[playerid][pID]) continue;
		if(count >= 30) break;

		new status[48], lokasi[48];
		if(KanabisPlantData[i][plantDead])
			format(status, sizeof(status), "MATI");
		else if(KanabisPlantData[i][plantStage] >= CANNABIS_STAGE_MAX)
			format(status, sizeof(status), "SIAP PANEN");
		else
		{
			if((KanabisPlantData[i][plantWateredAt] + CANNABIS_WATER_INTERVAL) - now > 0)
				format(status, sizeof(status), "Tumbuh %d/%d", KanabisPlantData[i][plantStage], CANNABIS_STAGE_MAX);
			else
				format(status, sizeof(status), "Butuh air");
		}

		format(lokasi, sizeof(lokasi), "%s #%d", (KanabisPlantData[i][plantPlaceType] == 1) ? ("Rumah") : ("Gudang"), KanabisPlantData[i][plantPlaceID]);
		format(line, sizeof(line), "%d\t%s\t%s\t%s\n", i, status, lokasi,
			KanabisPlantData[i][plantDead] ? ("/cabutkanabis") : ((KanabisPlantData[i][plantStage] >= CANNABIS_STAGE_MAX) ? ("/panenkanabis") : ("/siramkanabis")));
		strcat(string, line);
		count++;
	}

	if(count == 0) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda belum menanam kanabis satupun.");

	Dialog_Show(playerid, "KanabisPlantList", DIALOG_STYLE_TABLIST_HEADERS, ""HopePride"Kanabis "WHITE"- Tanaman Anda", string, "Tutup", "");
	return 1;
}

Dialog:KanabisPlantList(playerid, response, listitem, inputtext[])
{
	#pragma unused playerid, response, listitem, inputtext
	return 1;
}

/**
 * Admin: hapus tanaman kanabis berdasarkan slot.
 */
YCMD:removeplantkanabis(playerid, params[], help)
{
	#pragma unused help

	if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
	if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

	new slot;
	if(sscanf(params, "d", slot)) return SUM(playerid, "/removeplantkanabis [id tanaman]");

	if(!Iter_Contains(KanabisPlants, slot)) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID tanaman kanabis tidak valid!");

	KanabisPlant_Destroy(slot, true);
	SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menghapus tanaman kanabis ID: %d.", AccountData[playerid][pAdminname], slot);
	return 1;
}