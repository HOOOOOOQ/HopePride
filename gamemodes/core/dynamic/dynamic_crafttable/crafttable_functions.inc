#include <YSI_Coding\y_hooks>

#define MAX_CRAFTTABLES 100

enum craftTable {
	Float:Pos[6],
	Interior,
	World,
	Type,
	Family,

    //not save
	STREAMER_TAG_3D_TEXT_LABEL:Label,
	STREAMER_TAG_OBJECT:Object
};
new CrafttableData[MAX_CRAFTTABLES][craftTable],
    Iterator:CraftTables<MAX_CRAFTTABLES>;

#define MAX_CRAFT_RECIPES   200
#define MAX_CRAFT_MATERIALS 8
#define MAX_CRAFT_DIALOG    50

enum craftRecipe {
	rID,
	rTable,
	rName[32],
	rResultType, // 0 = weapon, 1 = item
	rWeaponID,
	rAmmoType, // 0 = standar, 1 = surplus
	rAmmo,
	rItemName[32],
	rItemModel,
	rItemAmount,
	rDirtyMoney,
	rMaterialCount
};
new CraftRecipeData[MAX_CRAFT_RECIPES][craftRecipe],
    Iterator:CraftRecipes<MAX_CRAFT_RECIPES>;

// enum Pawn tidak mendukung array 2 dimensi, simpan bahan di array terpisah
new CraftMatItem[MAX_CRAFT_RECIPES][MAX_CRAFT_MATERIALS][32];
new CraftMatAmount[MAX_CRAFT_RECIPES][MAX_CRAFT_MATERIALS];

CraftTable_BeingEdited(id)
{
	if(!Iter_Contains(CraftTables, id)) return 0;
	foreach(new i : Player) if(AccountData[i][EditingCraftTableID] == id) return 1;
	return 0;
}

Crafttable_Nearest(playerid)
{
    foreach(new i : CraftTables) if (IsPlayerInRangeOfPoint(playerid, 3.0, CrafttableData[i][Pos][0], CrafttableData[i][Pos][1], CrafttableData[i][Pos][2]))
	{
		if (GetPlayerInterior(playerid) == CrafttableData[i][Interior] && GetPlayerVirtualWorld(playerid) == CrafttableData[i][World])
			return i;
	}
	return -1;
}

Crafttable_ReloadRecipes()
{
	mysql_tquery(g_SQL, "SELECT r.ID AS Recipe_ID, r.Table_ID, r.Name, r.Result_Type, r.Weapon_ID, r.Ammo_Type, r.Ammo, r.Item_Name, r.Item_Model, r.Item_Amount, r.Dirty_Money, m.Item AS Mat_Item, m.Amount AS Mat_Amount FROM `crafttable_recipes` r LEFT JOIN `crafttable_materials` m ON m.Recipe_ID = r.ID ORDER BY r.ID ASC, m.ID ASC", "LoadCraftTableRecipes");
	return 1;
}

forward LoadCraftTableRecipes();
public LoadCraftTableRecipes()
{
	for(new i; i < MAX_CRAFT_RECIPES; i++) if(Iter_Contains(CraftRecipes, i)) Iter_Remove(CraftRecipes, i);

	new rows = cache_num_rows(), slot = -1, lastid = -1, recid, mat[32], matamt;
	for(new i; i < rows; i++)
	{
		cache_get_value_name_int(i, "Recipe_ID", recid);
		if(recid != lastid)
		{
			slot = Iter_Free(CraftRecipes);
			if(slot == -1) break;

			CraftRecipeData[slot][rID] = recid;
			cache_get_value_name_int(i, "Table_ID", CraftRecipeData[slot][rTable]);
			cache_get_value_name(i, "Name", CraftRecipeData[slot][rName], 32);
			cache_get_value_name_int(i, "Result_Type", CraftRecipeData[slot][rResultType]);
			cache_get_value_name_int(i, "Weapon_ID", CraftRecipeData[slot][rWeaponID]);
			cache_get_value_name_int(i, "Ammo_Type", CraftRecipeData[slot][rAmmoType]);
			cache_get_value_name_int(i, "Ammo", CraftRecipeData[slot][rAmmo]);
			cache_get_value_name(i, "Item_Name", CraftRecipeData[slot][rItemName], 32);
			cache_get_value_name_int(i, "Item_Model", CraftRecipeData[slot][rItemModel]);
			cache_get_value_name_int(i, "Item_Amount", CraftRecipeData[slot][rItemAmount]);
			cache_get_value_name_int(i, "Dirty_Money", CraftRecipeData[slot][rDirtyMoney]);
			CraftRecipeData[slot][rMaterialCount] = 0;

			Iter_Add(CraftRecipes, slot);
			lastid = recid;
		}

		if(slot != -1)
		{
			cache_get_value_name(i, "Mat_Item", mat, 32);
			if(!isnull(mat) && CraftRecipeData[slot][rMaterialCount] < MAX_CRAFT_MATERIALS)
			{
				new m = CraftRecipeData[slot][rMaterialCount];
				cache_get_value_name_int(i, "Mat_Amount", matamt);
				strcopy(CraftMatItem[slot][m], mat);
				CraftMatAmount[slot][m] = matamt;
				CraftRecipeData[slot][rMaterialCount]++;
			}
		}
	}
	return 1;
}

Crafttable_GetRecipeCount(tableid)
{
	new count;
	for(new i; i < MAX_CRAFT_RECIPES; i++)
		if(Iter_Contains(CraftRecipes, i) && CraftRecipeData[i][rTable] == tableid) count++;
	return count;
}

Crafttable_GetRecipeSlot(tableid, slot)
{
	new count;
	for(new i; i < MAX_CRAFT_RECIPES; i++)
	{
		if(!Iter_Contains(CraftRecipes, i) || CraftRecipeData[i][rTable] != tableid) continue;
		if(count == slot) return i;
		count++;
	}
	return -1;
}

Crafttable_GetRecipeIndex(recipeid)
{
	for(new i; i < MAX_CRAFT_RECIPES; i++)
		if(Iter_Contains(CraftRecipes, i) && CraftRecipeData[i][rID] == recipeid) return i;
	return -1;
}

Crafttable_CanCraft(playerid, index, bool:notify = true)
{
	if(index == -1 || !Iter_Contains(CraftRecipes, index)) return 0;

	for(new m; m < CraftRecipeData[index][rMaterialCount]; m++)
	{
		if(Inventory_Count(playerid, CraftMatItem[index][m]) < CraftMatAmount[index][m])
		{
			if(notify) ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Anda tidak memiliki cukup %s! (Min: %d)", CraftMatItem[index][m], CraftMatAmount[index][m]));
			return 0;
		}
	}

	if(CraftRecipeData[index][rDirtyMoney] > 0 && AccountData[playerid][pDirtyMoney] < CraftRecipeData[index][rDirtyMoney])
	{
		if(notify) ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Anda perlu dirty money $%s untuk membuat %s!", FormatMoney(CraftRecipeData[index][rDirtyMoney]), CraftRecipeData[index][rName]));
		return 0;
	}

	if(CraftRecipeData[index][rResultType] == 1)
	{
		new Float:countingtotalweight = GetTotalWeightFloat(playerid) + float(CraftRecipeData[index][rItemAmount] * GetItemWeight(CraftRecipeData[index][rItemName]))/1000;
		if(countingtotalweight > GetPlayerInventoryWeight(playerid))
		{
			if(notify) ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda penuh!");
			return 0;
		}
	}
	return 1;
}

Crafttable_TakeMaterials(playerid, index)
{
	for(new m; m < CraftRecipeData[index][rMaterialCount]; m++)
		Inventory_Remove(playerid, CraftMatItem[index][m], CraftMatAmount[index][m]);

	if(CraftRecipeData[index][rDirtyMoney] > 0)
		TakePlayerDirtyMoney(playerid, CraftRecipeData[index][rDirtyMoney]);
	return 1;
}

Crafttable_GiveReward(playerid, index)
{
	if(index == -1 || !Iter_Contains(CraftRecipes, index)) return 0;

	if(CraftRecipeData[index][rResultType] == 0)
	{
		GivePlayerWeaponEx(playerid, CraftRecipeData[index][rWeaponID], CraftRecipeData[index][rAmmo], WEAPON_TYPE_PLAYER);
		AmmoType_SetForWeapon(playerid, CraftRecipeData[index][rWeaponID], (CraftRecipeData[index][rAmmoType] == AMMO_TYPE_SURPLUS) ? AMMO_TYPE_SURPLUS : AMMO_TYPE_STANDARD);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil membuat %s", CraftRecipeData[index][rName]));
	}
	else
	{
		Inventory_Add(playerid, CraftRecipeData[index][rItemName], CraftRecipeData[index][rItemModel], CraftRecipeData[index][rItemAmount]);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil membuat %s", CraftRecipeData[index][rName]));
		ShowItemBox(playerid, CraftRecipeData[index][rName], sprintf("Received %dx", CraftRecipeData[index][rItemAmount]), CraftRecipeData[index][rItemModel], 5);
	}
	return 1;
}

Crafttable_Refresh(id)
{
	UpdateDynamic3DTextLabelText(CrafttableData[id][Label], 0xffffffff, "Gunakan "YELLOW"'/usetable' "WHITE"untuk akses table ini!");

	Streamer_SetItemPos(STREAMER_TYPE_3D_TEXT_LABEL, CrafttableData[id][Label], CrafttableData[id][Pos][0], CrafttableData[id][Pos][1], CrafttableData[id][Pos][2]+1.5);
	Streamer_SetIntData(STREAMER_TYPE_3D_TEXT_LABEL, CrafttableData[id][Label], E_STREAMER_WORLD_ID, CrafttableData[id][World]);
	Streamer_SetIntData(STREAMER_TYPE_3D_TEXT_LABEL, CrafttableData[id][Label], E_STREAMER_INTERIOR_ID, CrafttableData[id][Interior]);

	SetDynamicObjectPos(CrafttableData[id][Object], CrafttableData[id][Pos][0], CrafttableData[id][Pos][1], CrafttableData[id][Pos][2]);
	SetDynamicObjectRot(CrafttableData[id][Object], CrafttableData[id][Pos][3], CrafttableData[id][Pos][4], CrafttableData[id][Pos][5]);
	Streamer_SetIntData(STREAMER_TYPE_OBJECT, CrafttableData[id][Object], E_STREAMER_WORLD_ID, CrafttableData[id][World]);
	Streamer_SetIntData(STREAMER_TYPE_OBJECT, CrafttableData[id][Object], E_STREAMER_INTERIOR_ID, CrafttableData[id][Interior]);
}

Crafttable_Rebuild(id)
{
	if(id != -1)
	{
	    if(DestroyDynamic3DTextLabel(CrafttableData[id][Label]))
	       	CrafttableData[id][Label] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

		if(DestroyDynamicObject(CrafttableData[id][Object]))
		    CrafttableData[id][Object] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;

		CrafttableData[id][Label] = CreateDynamic3DTextLabel("Gunakan "YELLOW"'/usetable' "WHITE"untuk akses table ini", 0xffffffff, CrafttableData[id][Pos][0], CrafttableData[id][Pos][1], CrafttableData[id][Pos][2]+1.5, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, CrafttableData[id][World], CrafttableData[id][Interior], -1, 10.0, -1, 0);
        CrafttableData[id][Object] = CreateDynamicObject(937, CrafttableData[id][Pos][0], CrafttableData[id][Pos][1], CrafttableData[id][Pos][2], CrafttableData[id][Pos][3], CrafttableData[id][Pos][4], CrafttableData[id][Pos][5], CrafttableData[id][World], CrafttableData[id][Interior], -1, 100.00, 100.00);
    }
	return 1;
}

Crafttable_Save(id)
{
	new
	    query[512];
        
	format(query, sizeof(query), "UPDATE `crafttables` SET `X` = '%f', `Y` = '%f', `Z` = '%f', `Rx` = '%f', `Ry` = '%f', `Rz` = '%f', `Interior` = %d, `World` = %d, `Family` = %d, `Type` = %d WHERE `id` = %d",
        CrafttableData[id][Pos][0],
        CrafttableData[id][Pos][1],
        CrafttableData[id][Pos][2],
        CrafttableData[id][Pos][3],
        CrafttableData[id][Pos][4],
        CrafttableData[id][Pos][5],
        CrafttableData[id][Interior],
        CrafttableData[id][World],
        CrafttableData[id][Family],
        CrafttableData[id][Type],
        id
	);
	return mysql_pquery(g_SQL, query);
}

forward LoadCraftTables();
public LoadCraftTables()
{
    new rows = cache_num_rows();
 	if(rows)
  	{
 		new id;
		for(new i; i < rows; i++)
		{
            cache_get_value_name_int(i, "id", id);
            cache_get_value_name_float(i, "X", CrafttableData[id][Pos][0]);
            cache_get_value_name_float(i, "Y", CrafttableData[id][Pos][1]);
            cache_get_value_name_float(i, "Z", CrafttableData[id][Pos][2]);
            cache_get_value_name_float(i, "Rx", CrafttableData[id][Pos][3]);
            cache_get_value_name_float(i, "Ry", CrafttableData[id][Pos][4]);
            cache_get_value_name_float(i, "Rz", CrafttableData[id][Pos][5]);
            cache_get_value_name_int(i, "Interior", CrafttableData[id][Interior]);
            cache_get_value_name_int(i, "World", CrafttableData[id][World]);
            cache_get_value_name_int(i, "Family", CrafttableData[id][Family]);
            cache_get_value_name_int(i, "Type", CrafttableData[id][Type]);
            
			Crafttable_Rebuild(id);
			Iter_Add(CraftTables, id);
        }
        printf("[Dynamic Craft Tables] Jumlah total Craft Table yang dimuat: %d.", rows);
	}
	Crafttable_ReloadRecipes();
	return 1;
}

forward OnCraftTableAdded(playerid, id);
public OnCraftTableAdded(playerid, id)
{
	Crafttable_Save(id);
	Crafttable_Refresh(id);
	SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s membuat Craft Table dengan ID: %d.", AccountData[playerid][pAdminname], id);
	return 1;
}

hook OnPlayerEditDynObject(playerid, STREAMER_TAG_OBJECT: objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
	if(AccountData[playerid][EditingCraftTableID] != -1 && Iter_Contains(CraftTables, AccountData[playerid][EditingCraftTableID]))
	{
		if(response == EDIT_RESPONSE_FINAL)
	    {
	        new edgid = AccountData[playerid][EditingCraftTableID];
	        CrafttableData[edgid][Pos][0] = x;
	        CrafttableData[edgid][Pos][1] = y;
	        CrafttableData[edgid][Pos][2] = z;
	        CrafttableData[edgid][Pos][3] = rx;
	        CrafttableData[edgid][Pos][4] = ry;
	        CrafttableData[edgid][Pos][5] = rz;

			SetDynamicObjectPos(objectid, CrafttableData[edgid][Pos][0], CrafttableData[edgid][Pos][1], CrafttableData[edgid][Pos][2]);
	        SetDynamicObjectRot(objectid, CrafttableData[edgid][Pos][3], CrafttableData[edgid][Pos][4], CrafttableData[edgid][Pos][5]);

			Streamer_SetItemPos(STREAMER_TYPE_3D_TEXT_LABEL, CrafttableData[edgid][Label], CrafttableData[edgid][Pos][0], CrafttableData[edgid][Pos][1], CrafttableData[edgid][Pos][2]+1.5);
			
		    Crafttable_Save(edgid);
	        AccountData[playerid][EditingCraftTableID] = -1;
	    }

	    else if(response == EDIT_RESPONSE_CANCEL)
	    {
	        new edgid = AccountData[playerid][EditingCraftTableID];
	        SetDynamicObjectPos(objectid, CrafttableData[edgid][Pos][0], CrafttableData[edgid][Pos][1], CrafttableData[edgid][Pos][2]);
	        SetDynamicObjectRot(objectid, CrafttableData[edgid][Pos][3], CrafttableData[edgid][Pos][4], CrafttableData[edgid][Pos][5]);
	        AccountData[playerid][EditingCraftTableID] = -1;
	    }
	}
	return 0;
}