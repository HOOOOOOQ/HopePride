#include <YSI_Coding\y_hooks>

#define MAX_KANABIS (50)

enum e_kanabisdetail {
 	kanabisModel,
	Float:kanabisPos[6], 
	kanabisInterior,
	kanabisWorld,

    //not save
	STREAMER_TAG_OBJECT:kanabisObject,
	STREAMER_TAG_AREA:kanabisArea,
	kanabisGrow,
	bool:kanabisTaken
};
new KanabisData[MAX_KANABIS][e_kanabisdetail],
	STREAMER_TAG_AREA:ProcessMarijuanaArea,
	STREAMER_TAG_AREA:SellingMarijuanaArea,
    Iterator:Kanabises<MAX_KANABIS>;

task RespawnKanabis[10000]()
{
	foreach(new i : Kanabises)
	{
		if(KanabisData[i][kanabisGrow] != 0 && gettime() > KanabisData[i][kanabisGrow])
		{
			KanabisData[i][kanabisGrow] = 0;

			KanabisData[i][kanabisTaken] = false;

			KanabisData[i][kanabisObject] = CreateDynamicObject(KanabisData[i][kanabisModel], KanabisData[i][kanabisPos][0], KanabisData[i][kanabisPos][1], KanabisData[i][kanabisPos][2], KanabisData[i][kanabisPos][3], KanabisData[i][kanabisPos][4], KanabisData[i][kanabisPos][5], KanabisData[i][kanabisWorld], KanabisData[i][kanabisInterior], -1, 50.0, 50.0);
			KanabisData[i][kanabisArea] = CreateDynamicSphere(KanabisData[i][kanabisPos][0], KanabisData[i][kanabisPos][1], KanabisData[i][kanabisPos][2] + 1.7, 3.5, KanabisData[i][kanabisWorld], KanabisData[i][kanabisInterior], -1);
		}
	}
	return 1;
}


Kanabis_Nearest(playerid)
{
    foreach(new i : Kanabises) if (IsPlayerInRangeOfPoint(playerid, 3.0, KanabisData[i][kanabisPos][0], KanabisData[i][kanabisPos][1], KanabisData[i][kanabisPos][2]) && IsValidDynamicArea(KanabisData[i][kanabisArea]))
	{
		if (GetPlayerInterior(playerid) == KanabisData[i][kanabisInterior] && GetPlayerVirtualWorld(playerid) == KanabisData[i][kanabisWorld])
			return i;
	}
	return -1;
}

Kanabis_Save(kanabisid)
{
	new
	    query[512];
        
	format(query, sizeof(query), "UPDATE kanabis SET kanabisModel = '%d', kanabisX = '%f', kanabisY = '%f', kanabisZ = '%f', kanabisRx = '%f', kanabisRy = '%f', kanabisRz = '%f', kanabisInterior = '%d', kanabisWorld = '%d' WHERE id = '%d'",
        KanabisData[kanabisid][kanabisModel],
        KanabisData[kanabisid][kanabisPos][0],
        KanabisData[kanabisid][kanabisPos][1],
        KanabisData[kanabisid][kanabisPos][2],
        KanabisData[kanabisid][kanabisPos][3],
        KanabisData[kanabisid][kanabisPos][4],
        KanabisData[kanabisid][kanabisPos][5],
        KanabisData[kanabisid][kanabisInterior],
        KanabisData[kanabisid][kanabisWorld],
        kanabisid
	);
	return mysql_pquery(g_SQL, query);
}

hook OnGameModeInit()
{
	ProcessMarijuanaArea = CreateDynamicSphere(874.7801,-16.1301,63.1953, 3.5, 0, 0, -1);
	SellingMarijuanaArea = CreateDynamicSphere(-2429.8196,-2784.2107,3.0137, 3.5, 0, 0, -1);
	return 1;
}

forward LoadKanabis();
public LoadKanabis()
{
    new rows = cache_num_rows();
 	if(rows)
  	{
 		new kanabisid;
		for(new i; i < rows; i++)
		{
            cache_get_value_name_int(i, "id", kanabisid);
            cache_get_value_name_int(i, "kanabisModel", KanabisData[kanabisid][kanabisModel]);
            cache_get_value_name_float(i, "kanabisX", KanabisData[kanabisid][kanabisPos][0]);
            cache_get_value_name_float(i, "kanabisY", KanabisData[kanabisid][kanabisPos][1]);
            cache_get_value_name_float(i, "kanabisZ", KanabisData[kanabisid][kanabisPos][2]);
            cache_get_value_name_float(i, "kanabisRx", KanabisData[kanabisid][kanabisPos][3]);
            cache_get_value_name_float(i, "kanabisRy", KanabisData[kanabisid][kanabisPos][4]);
            cache_get_value_name_float(i, "kanabisRz", KanabisData[kanabisid][kanabisPos][5]);
            cache_get_value_name_int(i, "kanabisInterior", KanabisData[kanabisid][kanabisInterior]);
            cache_get_value_name_int(i, "kanabisWorld", KanabisData[kanabisid][kanabisWorld]);
            
		    KanabisData[kanabisid][kanabisObject] = CreateDynamicObject(KanabisData[kanabisid][kanabisModel], KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[kanabisid][kanabisPos][2], KanabisData[kanabisid][kanabisPos][3], KanabisData[kanabisid][kanabisPos][4], KanabisData[kanabisid][kanabisPos][5], KanabisData[kanabisid][kanabisWorld], KanabisData[kanabisid][kanabisInterior], -1, 50.0, 50.0);
            KanabisData[kanabisid][kanabisArea] = CreateDynamicSphere(KanabisData[kanabisid][kanabisPos][0], KanabisData[kanabisid][kanabisPos][1], KanabisData[i][kanabisPos][2] + 1.7, 3.5, KanabisData[kanabisid][kanabisWorld], KanabisData[kanabisid][kanabisInterior], -1);

			Iter_Add(Kanabises, kanabisid);
        }
        printf("[Dynamic Kanabis] Jumlah total Kanabis yang dimuat: %d.", rows);
	}
}

forward OnKanabisCreated(playerid, kanabisid);
public OnKanabisCreated(playerid, kanabisid)
{
	Kanabis_Save(kanabisid);
    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s membuat Kanabis dengan ID: %d.", AccountData[playerid][pAdminname], kanabisid);
	return 1;
}

hook OnPlayerEnterDynArea(playerid, areaid)
{
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(areaid == ProcessMarijuanaArea)
		{
			ShowNotifBox(playerid, "Tekan ~y~'Y' ~w~proses Ganja");
		}

		if(areaid == SellingMarijuanaArea)
		{
			ShowNotifBox(playerid, "Tekan ~y~'Y' ~w~jual Marijuana");
		}
	}
	return 1;
}

hook OnPlayerLeaveDynArea(playerid, areaid)
{
	if(areaid == SellingMarijuanaArea)
	{
		HideNotifBox(playerid);
		PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
	}
	return 1;
}

hook OnPlayerEditDynObject(playerid, STREAMER_TAG_OBJECT: objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
	if(AccountData[playerid][EditingKanabisID] != -1 && Iter_Contains(Kanabises, AccountData[playerid][EditingKanabisID]))
	{
		if(response == EDIT_RESPONSE_FINAL)
	    {
	        new edwid = AccountData[playerid][EditingKanabisID];
	        KanabisData[edwid][kanabisPos][0] = x;
	        KanabisData[edwid][kanabisPos][1] = y;
	        KanabisData[edwid][kanabisPos][2] = z;
	        KanabisData[edwid][kanabisPos][3] = rx;
	        KanabisData[edwid][kanabisPos][4] = ry;
	        KanabisData[edwid][kanabisPos][5] = rz;

	        SetDynamicObjectPos(objectid, KanabisData[edwid][kanabisPos][0], KanabisData[edwid][kanabisPos][1], KanabisData[edwid][kanabisPos][2]);
	        SetDynamicObjectRot(objectid, KanabisData[edwid][kanabisPos][3], KanabisData[edwid][kanabisPos][4], KanabisData[edwid][kanabisPos][5]);

			Streamer_SetItemPos(STREAMER_TYPE_AREA, KanabisData[edwid][kanabisArea], KanabisData[edwid][kanabisPos][0], KanabisData[edwid][kanabisPos][1], KanabisData[edwid][kanabisPos][2]);
		    
			Kanabis_Save(edwid);
	        AccountData[playerid][EditingKanabisID] = -1;
	    }

	    else if(response == EDIT_RESPONSE_CANCEL)
	    {
	        new edwid = AccountData[playerid][EditingKanabisID];
	        SetDynamicObjectPos(objectid, KanabisData[edwid][kanabisPos][0], KanabisData[edwid][kanabisPos][1], KanabisData[edwid][kanabisPos][2]);
	        SetDynamicObjectRot(objectid, KanabisData[edwid][kanabisPos][3], KanabisData[edwid][kanabisPos][4], KanabisData[edwid][kanabisPos][5]);

			Streamer_SetItemPos(STREAMER_TYPE_AREA, KanabisData[edwid][kanabisArea], KanabisData[edwid][kanabisPos][0], KanabisData[edwid][kanabisPos][1], KanabisData[edwid][kanabisPos][2]);
	        
			AccountData[playerid][EditingKanabisID] = -1;
	    }
	}
	return 0;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
	if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(IsPlayerInDynamicArea(playerid, ProcessMarijuanaArea))
		{
			if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

			if(Iter_Count(LSPDDuty) < 4 || Iter_Count(LSFDDuty) < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimal 4 polisi dan 2 Paramedis on duty!");
			if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mencapai setidaknya level 5 karakter!");

			if(Inventory_Count(playerid, "Daun Ganja") < 3) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki cukup Daun Ganja! (Min: 3)");
			if(Inventory_Count(playerid, "Plastik") < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki cukup Plastik! (Min: 2)");

			AccountData[playerid][pActivityTime] = 1;
			pProcessKanabisTimer[playerid] = true;
			PlayerTextDrawSetString(playerid, ProgressBar[playerid][1], "MENGOLAH");
			ShowProgressBar(playerid);

			ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, true);

			HideNotifBox(playerid);
		}
		
		if(IsPlayerInDynamicArea(playerid, SellingMarijuanaArea))
		{
			//if(AccountData[playerid][pFamily] < 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari any family!");
			if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
			if(Iter_Count(LSPDDuty) < 4 || Iter_Count(LSFDDuty) < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimal 4 polisi dan 2 Paramedis on duty!");
			if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mencapai setidaknya level 5 karakter!");
			if(!PlayerHasItem(playerid, "Marijuana")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Marijuana untuk dijual!");

			if(DestroyDynamicActor(pDrugSellActor[playerid]))
				pDrugSellActor[playerid] = STREAMER_TAG_ACTOR: INVALID_STREAMER_ID;

			if(DestroyDynamicMapIcon(pDrugSellIcon[playerid]))
				pDrugSellIcon[playerid] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;

			if(DestroyDynamic3DTextLabel(pDrugSellLabel[playerid]))
				pDrugSellLabel[playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

			pDrugSellStep[playerid] = 1;

			new randskin = RandomEx(1, 311);
			pDrugSellChosen[playerid] = random(sizeof(g_DrugsSellActorPos));
			pDrugSellActor[playerid] = CreateDynamicActor(randskin, g_DrugsSellActorPos[pDrugSellChosen[playerid]][0], g_DrugsSellActorPos[pDrugSellChosen[playerid]][1], g_DrugsSellActorPos[pDrugSellChosen[playerid]][2], g_DrugsSellActorPos[pDrugSellChosen[playerid]][3], 1, 100.0, 0, 0, -1, 300.00, -1, 0);
			pDrugSellIcon[playerid] = CreateDynamicMapIcon(g_DrugsSellActorPos[pDrugSellChosen[playerid]][0], g_DrugsSellActorPos[pDrugSellChosen[playerid]][1], g_DrugsSellActorPos[pDrugSellChosen[playerid]][2], 23, -1, 0, 0, playerid, 155.55, MAPICON_LOCAL, -1, 0);
			pDrugSellLabel[playerid] = CreateDynamic3DTextLabel("[Y] "WHITE"Jual", Y_HopePride, g_DrugsSellActorPos[pDrugSellChosen[playerid]][0], g_DrugsSellActorPos[pDrugSellChosen[playerid]][1], g_DrugsSellActorPos[pDrugSellChosen[playerid]][2]+0.85, 30.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, playerid, 30.00, -1, 0);

			ShowTDN(playerid, NOTIFICATION_WARNING, "Mohon tanda checkpoint di map!");

			SendTeamMessage(FACTION_LSPD, 0xff4b4bff, "> Penjualan narkoba sedang berlangsung <");

			HideNotifBox(playerid);
		}
		if(pDrugSellStep[playerid] > 0 && IsPlayerInRangeOfPoint(playerid, 3.0, g_DrugsSellActorPos[pDrugSellChosen[playerid]][0], g_DrugsSellActorPos[pDrugSellChosen[playerid]][1], g_DrugsSellActorPos[pDrugSellChosen[playerid]][2]))
		{
			if(!PlayerHasItem(playerid, "Marijuana"))
			{
				pSellingMarijuanaTimer[playerid] = false;
				HideProgressBar(playerid);

				ClearAnimations(playerid, true);
				StopLoopingAnim(playerid);
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
				TogglePlayerControllable(playerid, true);

				AccountData[playerid][pActivityTime] = 0;

				if(DestroyDynamicActor(pDrugSellActor[playerid]))
					pDrugSellActor[playerid] = STREAMER_TAG_ACTOR: INVALID_STREAMER_ID;

				if(DestroyDynamicMapIcon(pDrugSellIcon[playerid]))
					pDrugSellIcon[playerid] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;

				if(DestroyDynamic3DTextLabel(pDrugSellLabel[playerid]))
					pDrugSellLabel[playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

				pDrugSellChosen[playerid] = -1;
				pDrugSellStep[playerid] = 0;   
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Marijuana untuk dijual!");
			}
			
			AccountData[playerid][pActivityTime] = 1;
            pSellingMarijuanaTimer[playerid] = true;
			PlayerTextDrawSetString(playerid, ProgressBar[playerid][1], "MENJUAL");
			ShowProgressBar(playerid);

			ApplyAnimation(playerid, "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0, true);
			ApplyDynamicActorAnimation(pDrugSellActor[playerid], "DEALER", "shop_pay", 4.0, 0, 0, 0, 0, 0);

			HideNotifBox(playerid);
		}
	}
	return 1;
}

/* =========================================================
 *  Kanabis Planter - tanam sendiri di rumah / gudang
 *  Beli Pot + Lampu UV + Lampu Grow + Bibit, tanam indoor,
 *  lalu siram pakai Air setiap beberapa menit.
 * ========================================================= */

#define MAX_CANNABIS_PLANTS      (200)
#define CANNABIS_STAGE_MAX       (3)
#define CANNABIS_WATER_INTERVAL  (180) // detik minimal antar penyiraman
#define CANNABIS_WATER_DEADLINE  (600) // tidak disiram selama ini = mati
#define CANNABIS_MAX_PER_PLACE   (5)
#define CANNABIS_POT_MODEL       (2253)
#define CANNABIS_CROP_MODEL      (19473)
#define CANNABIS_HARVEST_MIN     (3)
#define CANNABIS_HARVEST_MAX     (6)   // RandomEx(3, 6) = 3..5 daun

enum e_kanabisplant
{
	plantDBID,
	plantOwnerID,
	plantOwnerName[24],
	plantPlaceType, // 1 = rumah, 2 = gudang
	plantPlaceID,
	Float:plantPos[3],
	plantInterior,
	plantWorld,
	plantStage,
	plantWateredAt,
	plantPlantedAt,
	bool:plantDead,
	bool:plantNotify,

	STREAMER_TAG_OBJECT:plantPotObject,
	STREAMER_TAG_OBJECT:plantCropObject,
	STREAMER_TAG_3D_TEXT_LABEL:plantLabel
};
new KanabisPlantData[MAX_CANNABIS_PLANTS][e_kanabisplant],
	Iterator:KanabisPlants<MAX_CANNABIS_PLANTS>;

new const KanabisPlantsTableQuery[] = "CREATE TABLE IF NOT EXISTS `kanabis_plants` (`ID` int(11) NOT NULL AUTO_INCREMENT, `OwnerID` int(11) NOT NULL DEFAULT 0, `OwnerName` varchar(24) NOT NULL DEFAULT '', `PlaceType` tinyint(4) NOT NULL DEFAULT 0, `PlaceID` int(11) NOT NULL DEFAULT -1, `PosX` float NOT NULL DEFAULT 0, `PosY` float NOT NULL DEFAULT 0, `PosZ` float NOT NULL DEFAULT 0, `Interior` int(11) NOT NULL DEFAULT 0, `World` int(11) NOT NULL DEFAULT 0, `Stage` int(11) NOT NULL DEFAULT 0, `WateredAt` int(11) NOT NULL DEFAULT 0, `PlantedAt` int(11) NOT NULL DEFAULT 0, `Dead` tinyint(1) NOT NULL DEFAULT 0, PRIMARY KEY (`ID`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4";

forward KanabisPlants_OnTableReady();
forward LoadKanabisPlants();
forward KanabisPlant_OnCreated(playerid, slot);

KanabisPlant_StatusText(slot, dest[], size)
{
	if(KanabisPlantData[slot][plantDead])
	{
		format(dest, size, "Tanaman Kanabis\n"RED"MATI\n"WHITE"/cabutkanabis");
		return 1;
	}

	if(KanabisPlantData[slot][plantStage] >= CANNABIS_STAGE_MAX)
	{
		format(dest, size, "Tanaman Kanabis\n"GREEN"SIAP PANEN\n"WHITE"/panenkanabis");
		return 1;
	}

	new sisa = (KanabisPlantData[slot][plantWateredAt] + CANNABIS_WATER_INTERVAL) - gettime();
	if(sisa > 0)
		format(dest, size, "Tanaman Kanabis\n"WHITE"Tahap %d/%d\nButuh air dalam %d detik", KanabisPlantData[slot][plantStage], CANNABIS_STAGE_MAX, sisa);
	else
		format(dest, size, "Tanaman Kanabis\n"WHITE"Tahap %d/%d\n"RED"Butuh air sekarang!", KanabisPlantData[slot][plantStage], CANNABIS_STAGE_MAX);

	return 1;
}

KanabisPlant_UpdateLabel(slot)
{
	new label[128];
	KanabisPlant_StatusText(slot, label, sizeof(label));

	if(IsValidDynamic3DTextLabel(KanabisPlantData[slot][plantLabel]))
		UpdateDynamic3DTextLabelText(KanabisPlantData[slot][plantLabel], KanabisPlantData[slot][plantDead] ? Y_RED : Y_GREEN, label);

	return 1;
}

KanabisPlant_Rebuild(slot)
{
	new label[128];

	if(IsValidDynamicObject(KanabisPlantData[slot][plantPotObject]))
		DestroyDynamicObject(KanabisPlantData[slot][plantPotObject]);

	if(IsValidDynamicObject(KanabisPlantData[slot][plantCropObject]))
		DestroyDynamicObject(KanabisPlantData[slot][plantCropObject]);

	if(IsValidDynamic3DTextLabel(KanabisPlantData[slot][plantLabel]))
		DestroyDynamic3DTextLabel(KanabisPlantData[slot][plantLabel]);

	KanabisPlantData[slot][plantPotObject] = CreateDynamicObject(CANNABIS_POT_MODEL, KanabisPlantData[slot][plantPos][0], KanabisPlantData[slot][plantPos][1], KanabisPlantData[slot][plantPos][2], 0.0, 0.0, 0.0, KanabisPlantData[slot][plantWorld], KanabisPlantData[slot][plantInterior], -1, 50.0, 50.0);
	KanabisPlantData[slot][plantCropObject] = CreateDynamicObject(CANNABIS_CROP_MODEL, KanabisPlantData[slot][plantPos][0], KanabisPlantData[slot][plantPos][1], KanabisPlantData[slot][plantPos][2] + 0.02, 0.0, 0.0, 0.0, KanabisPlantData[slot][plantWorld], KanabisPlantData[slot][plantInterior], -1, 50.0, 50.0);

	KanabisPlant_StatusText(slot, label, sizeof(label));
	KanabisPlantData[slot][plantLabel] = CreateDynamic3DTextLabel(label, KanabisPlantData[slot][plantDead] ? Y_RED : Y_GREEN, KanabisPlantData[slot][plantPos][0], KanabisPlantData[slot][plantPos][1], KanabisPlantData[slot][plantPos][2] + 1.15, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, KanabisPlantData[slot][plantWorld], KanabisPlantData[slot][plantInterior], -1, 8.0, -1, 0);
	return 1;
}

KanabisPlant_Save(slot)
{
	static query[512];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `kanabis_plants` SET `OwnerID`=%d, `OwnerName`='%e', `PlaceType`=%d, `PlaceID`=%d, `PosX`=%f, `PosY`=%f, `PosZ`=%f, `Interior`=%d, `World`=%d, `Stage`=%d, `WateredAt`=%d, `PlantedAt`=%d, `Dead`=%d WHERE `ID`=%d",
		KanabisPlantData[slot][plantOwnerID], KanabisPlantData[slot][plantOwnerName], KanabisPlantData[slot][plantPlaceType], KanabisPlantData[slot][plantPlaceID],
		KanabisPlantData[slot][plantPos][0], KanabisPlantData[slot][plantPos][1], KanabisPlantData[slot][plantPos][2],
		KanabisPlantData[slot][plantInterior], KanabisPlantData[slot][plantWorld], KanabisPlantData[slot][plantStage],
		KanabisPlantData[slot][plantWateredAt], KanabisPlantData[slot][plantPlantedAt], KanabisPlantData[slot][plantDead], KanabisPlantData[slot][plantDBID]);
	return mysql_pquery(g_SQL, query);
}

KanabisPlant_Destroy(slot, bool:deleteRow)
{
	if(IsValidDynamicObject(KanabisPlantData[slot][plantPotObject]))
		DestroyDynamicObject(KanabisPlantData[slot][plantPotObject]);

	if(IsValidDynamicObject(KanabisPlantData[slot][plantCropObject]))
		DestroyDynamicObject(KanabisPlantData[slot][plantCropObject]);

	if(IsValidDynamic3DTextLabel(KanabisPlantData[slot][plantLabel]))
		DestroyDynamic3DTextLabel(KanabisPlantData[slot][plantLabel]);

	KanabisPlantData[slot][plantPotObject] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
	KanabisPlantData[slot][plantCropObject] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
	KanabisPlantData[slot][plantLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

	if(deleteRow && KanabisPlantData[slot][plantDBID] > 0)
	{
		static query[128];
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `kanabis_plants` WHERE `ID`=%d", KanabisPlantData[slot][plantDBID]);
		mysql_pquery(g_SQL, query);
	}

	if(Iter_Contains(KanabisPlants, slot))
		Iter_Remove(KanabisPlants, slot);

	KanabisPlantData[slot][plantDBID] = 0;
	KanabisPlantData[slot][plantOwnerID] = 0;
	KanabisPlantData[slot][plantOwnerName][0] = EOS;
	KanabisPlantData[slot][plantPlaceType] = 0;
	KanabisPlantData[slot][plantPlaceID] = -1;
	KanabisPlantData[slot][plantPos][0] = KanabisPlantData[slot][plantPos][1] = KanabisPlantData[slot][plantPos][2] = 0.0;
	KanabisPlantData[slot][plantInterior] = 0;
	KanabisPlantData[slot][plantWorld] = 0;
	KanabisPlantData[slot][plantStage] = 0;
	KanabisPlantData[slot][plantWateredAt] = 0;
	KanabisPlantData[slot][plantPlantedAt] = 0;
	KanabisPlantData[slot][plantDead] = false;
	KanabisPlantData[slot][plantNotify] = false;
	return 1;
}

KanabisPlant_Nearest(playerid, Float:range)
{
	new best = -1;
	new Float:bestdist = range + 0.01, Float:dist;

	foreach(new i : KanabisPlants)
	{
		if(KanabisPlantData[i][plantWorld] != GetPlayerVirtualWorld(playerid)) continue;
		if(KanabisPlantData[i][plantInterior] != GetPlayerInterior(playerid)) continue;

		dist = GetPlayerDistanceFromPoint(playerid, KanabisPlantData[i][plantPos][0], KanabisPlantData[i][plantPos][1], KanabisPlantData[i][plantPos][2]);
		if(dist <= bestdist)
		{
			bestdist = dist;
			best = i;
		}
	}
	return best;
}

KanabisPlant_OwnerOnline(slot)
{
	foreach(new i : Player)
	{
		if(AccountData[i][IsLoggedIn] && AccountData[i][pID] == KanabisPlantData[slot][plantOwnerID])
			return i;
	}
	return INVALID_PLAYER_ID;
}

KanabisPlant_CountAt(playerid, placeType, placeID)
{
	new count;
	foreach(new i : KanabisPlants)
	{
		if(KanabisPlantData[i][plantOwnerID] == AccountData[playerid][pID] && KanabisPlantData[i][plantPlaceType] == placeType && KanabisPlantData[i][plantPlaceID] == placeID)
			count++;
	}
	return count;
}

KanabisPlant_GetPlace(playerid, &placeType, &placeID)
{
	new hid = AccountData[playerid][pInHouse];
	if(hid != -1 && Iter_Contains(Houses, hid)
		&& GetPlayerInterior(playerid) == HouseData[hid][hIntInterior]
		&& GetPlayerVirtualWorld(playerid) == HouseData[hid][hIntWorld])
	{
		if(HouseData[hid][hOwnerID] != AccountData[playerid][pID] && AccountData[playerid][pHouseSharedID] != hid)
			return 0;

		placeType = 1;
		placeID = hid;
		return 1;
	}

	new gdgid = AccountData[playerid][pInGudang];
	if(gdgid != -1 && Iter_Contains(Gudangs, gdgid)
		&& GetPlayerInterior(playerid) == GudangData[gdgid][gudangInterior]
		&& GetPlayerVirtualWorld(playerid) == GudangData[gdgid][gudangWorld]
		&& IsPlayerInRangeOfPoint(playerid, 20.0, GudangData[gdgid][gudangPos][0], GudangData[gdgid][gudangPos][1], GudangData[gdgid][gudangPos][2]))
	{
		if(AccountData[playerid][pHasGudangID] == -1) return 0;
		if(AccountData[playerid][pGudangRentTime] != 0 && gettime() > AccountData[playerid][pGudangRentTime]) return 0;

		placeType = 2;
		placeID = gdgid;
		return 1;
	}
	return 0;
}

KanabisPlants_Init()
{
	for(new i; i < MAX_CANNABIS_PLANTS; i++)
	{
		KanabisPlantData[i][plantPotObject] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
		KanabisPlantData[i][plantCropObject] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
		KanabisPlantData[i][plantLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
		KanabisPlantData[i][plantDead] = false;
		KanabisPlantData[i][plantNotify] = false;
	}

	mysql_tquery(g_SQL, KanabisPlantsTableQuery, "KanabisPlants_OnTableReady", "");
	return 1;
}

public KanabisPlants_OnTableReady()
{
	mysql_tquery(g_SQL, "SELECT * FROM `kanabis_plants`", "LoadKanabisPlants", "");
	return 1;
}

public LoadKanabisPlants()
{
	new rows = cache_num_rows(), slot, loaded;
	if(rows > 0)
	{
		for(new i; i < rows; i++)
		{
			if(loaded >= MAX_CANNABIS_PLANTS) break;

			slot = Iter_Free(KanabisPlants);
			if(slot == -1) break;

			cache_get_value_name_int(i, "ID", KanabisPlantData[slot][plantDBID]);
			cache_get_value_name_int(i, "OwnerID", KanabisPlantData[slot][plantOwnerID]);
			cache_get_value_name(i, "OwnerName", KanabisPlantData[slot][plantOwnerName]);
			cache_get_value_name_int(i, "PlaceType", KanabisPlantData[slot][plantPlaceType]);
			cache_get_value_name_int(i, "PlaceID", KanabisPlantData[slot][plantPlaceID]);
			cache_get_value_name_float(i, "PosX", KanabisPlantData[slot][plantPos][0]);
			cache_get_value_name_float(i, "PosY", KanabisPlantData[slot][plantPos][1]);
			cache_get_value_name_float(i, "PosZ", KanabisPlantData[slot][plantPos][2]);
			cache_get_value_name_int(i, "Interior", KanabisPlantData[slot][plantInterior]);
			cache_get_value_name_int(i, "World", KanabisPlantData[slot][plantWorld]);
			cache_get_value_name_int(i, "Stage", KanabisPlantData[slot][plantStage]);
			cache_get_value_name_int(i, "WateredAt", KanabisPlantData[slot][plantWateredAt]);
			cache_get_value_name_int(i, "PlantedAt", KanabisPlantData[slot][plantPlantedAt]);

			new deadValue;
			cache_get_value_name_int(i, "Dead", deadValue);
			if(deadValue != 0)
				KanabisPlantData[slot][plantDead] = true;
			else
				KanabisPlantData[slot][plantDead] = false;

			Iter_Add(KanabisPlants, slot);
			KanabisPlant_Rebuild(slot);
			loaded++;
		}
		printf("[Kanabis Planter] %d tanaman kanabis dimuat.", loaded);
	}
	return 1;
}

public KanabisPlant_OnCreated(playerid, slot)
{
	if(!Iter_Contains(KanabisPlants, slot)) return 1;

	KanabisPlantData[slot][plantDBID] = cache_insert_id();

	if(KanabisPlantData[slot][plantDBID] <= 0)
	{
		KanabisPlant_Destroy(slot, false);

		if(IsPlayerConnected(playerid))
		{
			Inventory_Add(playerid, "Pot Kanabis", CANNABIS_POT_MODEL, 1);
			Inventory_Add(playerid, "Lampu UV", 19620, 1);
			Inventory_Add(playerid, "Lampu Grow", 19621, 1);
			Inventory_Add(playerid, "Bibit Kanabis", CANNABIS_CROP_MODEL, 1);
			ShowTDN(playerid, NOTIFICATION_ERROR, "Gagal menyimpan tanaman kanabis ke database. Item anda dikembalikan.");
		}
		return 1;
	}

	if(IsPlayerConnected(playerid))
		ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tanaman kanabis berhasil ditanam. Rawat dengan /siramkanabis setiap beberapa menit.");
	return 1;
}

task KanabisPlantTask[1000]()
{
	new now = gettime(), ownerid;

	foreach(new i : KanabisPlants)
	{
		if(KanabisPlantData[i][plantDead]) continue;
		if(KanabisPlantData[i][plantStage] >= CANNABIS_STAGE_MAX) continue;

		if((now - KanabisPlantData[i][plantWateredAt]) > CANNABIS_WATER_DEADLINE)
		{
			KanabisPlantData[i][plantDead] = true;
			KanabisPlant_Save(i);
			KanabisPlant_UpdateLabel(i);

			ownerid = KanabisPlant_OwnerOnline(i);
			if(ownerid != INVALID_PLAYER_ID)
				ShowTDN(ownerid, NOTIFICATION_ERROR, "Salah satu tanaman kanabis anda mati karena tidak disiram!");
			continue;
		}

		KanabisPlant_UpdateLabel(i);

		if(!KanabisPlantData[i][plantNotify]
			&& now >= (KanabisPlantData[i][plantWateredAt] + CANNABIS_WATER_INTERVAL))
		{
			KanabisPlantData[i][plantNotify] = true;

			ownerid = KanabisPlant_OwnerOnline(i);
			if(ownerid != INVALID_PLAYER_ID)
				ShowTDN(ownerid, NOTIFICATION_WARNING, "Tanaman kanabis anda butuh disiram! Gunakan /siramkanabis.");
		}
	}
	return 1;
}