/*
 * Samp Logic Ammo - tipe amunisi SUR+ / JHP / MM
 *
 * Pemain memilih tipe amunisi lewat /ammo. Tipe berlaku untuk semua
 * senjata api dan hanya mengubah damage, tidak mengubah jumlah peluru.
 *
 *  Standard : damage normal
 *  SUR+     : +20% damage
 *  JHP      : +40% damage saat target tanpa armor, -20% saat target berarmor
 *  MM       : +10% damage, 50% damage menembus armor
 */

#if defined _INC_AMMO_TYPES
	#endinput
#endif
#define _INC_AMMO_TYPES

// Konstanta AMMO_TYPE_* / MAX_AMMO_TYPES / AMMO_NATIVE_INFINITE didefinisikan
// di gun_functions.inc karena GunData (enum e_gundetails) membutuhkannya.

new AmmoEmptyNotif[MAX_PLAYERS];
new PlayerText:Text_Player[MAX_PLAYERS][2];

// Tipe amunisi disimpan per senjata di GunData, jadi tiap senjata bisa
// memakai tipe berbeda dan ikut tersimpan saat relog.
AmmoType_GetForWeapon(playerid, weaponid)
{
	if(weaponid < 1 || weaponid > 46)
		return AMMO_TYPE_STANDARD;

	return GunData[playerid][g_aWeaponSlots[weaponid]][WeaponAmmoType];
}

AmmoType_SetForWeapon(playerid, weaponid, type)
{
	if(type < 0 || type >= MAX_AMMO_TYPES) return 0;
	if(weaponid < 1 || weaponid > 46) return 0;

	GunData[playerid][g_aWeaponSlots[weaponid]][WeaponAmmoType] = type;
	AmmoType_UpdateHUD(playerid);
	return 1;
}

// Senjata api selalu dibekali ammo native besar supaya model senjatanya
// tetap di tangan; jumlah peluru yang berlaku diatur di GunData.
AmmoType_GiveWeaponNative(playerid, weaponid, ammo)
{
	if(weaponid >= 22 && weaponid <= 38)
	{
		GivePlayerWeapon(playerid, weaponid, 1);
		SetPlayerAmmo(playerid, weaponid, AMMO_NATIVE_INFINITE);
	}
	else
	{
		GivePlayerWeapon(playerid, weaponid, ammo);
	}
	return 1;
}

AmmoType_GetName(type, dest[], size)
{
	switch(type)
	{
		case AMMO_TYPE_SURPLUS: strcopy(dest, "SUR+", size);
		case AMMO_TYPE_JHP: strcopy(dest, "JHP", size);
		case AMMO_TYPE_MM: strcopy(dest, "MM", size);
		default: strcopy(dest, "Standard", size);
	}
	return 1;
}

Float:AmmoType_DamageMultiplier(playerid, weaponid, bool:target_has_armor)
{
	switch(AmmoType_GetForWeapon(playerid, weaponid))
	{
		case AMMO_TYPE_SURPLUS: return 1.20;
		case AMMO_TYPE_JHP: return target_has_armor ? 0.80 : 1.40;
		case AMMO_TYPE_MM: return 1.10;
	}
	return 1.0;
}

AmmoType_ArmorPierce(playerid, weaponid)
{
	if(AmmoType_GetForWeapon(playerid, weaponid) == AMMO_TYPE_MM) return 50;
	return 0;
}

AmmoType_Reset(playerid)
{
	AmmoEmptyNotif[playerid] = 0;
	return 1;
}

CreateAmmoTypeTD(playerid)
{
	Text_Player[playerid][0] = CreatePlayerTextDraw(playerid, 552.444, 61.714, "100");
	PlayerTextDrawLetterSize(playerid, Text_Player[playerid][0], 0.3055, 1.6229);
	PlayerTextDrawTextSize(playerid, Text_Player[playerid][0], 926.854, 930.000);
	PlayerTextDrawAlignment(playerid, Text_Player[playerid][0], 1);
	PlayerTextDrawColor(playerid, Text_Player[playerid][0], -1);
	PlayerTextDrawSetShadow(playerid, Text_Player[playerid][0], 1);
	PlayerTextDrawSetOutline(playerid, Text_Player[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, Text_Player[playerid][0], 255);
	PlayerTextDrawFont(playerid, Text_Player[playerid][0], 1);
	PlayerTextDrawSetProportional(playerid, Text_Player[playerid][0], 1);

	Text_Player[playerid][1] = CreatePlayerTextDraw(playerid, 545.568, 71.740, "surplus");
	PlayerTextDrawLetterSize(playerid, Text_Player[playerid][1], 0.3055, 1.6229);
	PlayerTextDrawTextSize(playerid, Text_Player[playerid][1], 919.979, 930.000);
	PlayerTextDrawAlignment(playerid, Text_Player[playerid][1], 1);
	PlayerTextDrawColor(playerid, Text_Player[playerid][1], -1);
	PlayerTextDrawSetShadow(playerid, Text_Player[playerid][1], 1);
	PlayerTextDrawSetOutline(playerid, Text_Player[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, Text_Player[playerid][1], 255);
	PlayerTextDrawFont(playerid, Text_Player[playerid][1], 1);
	PlayerTextDrawSetProportional(playerid, Text_Player[playerid][1], 1);
	return 1;
}

AmmoType_UpdateHUD(playerid)
{
	new weaponid = GetPlayerWeapon(playerid);

	if(!AccountData[playerid][pSpawned] || AccountData[playerid][pInEvent] || !IsFirearmWeapon(weaponid))
	{
		PlayerTextDrawHide(playerid, Text_Player[playerid][0]);
		PlayerTextDrawHide(playerid, Text_Player[playerid][1]);
		return 1;
	}

	new ammo = GunData[playerid][g_aWeaponSlots[weaponid]][WeaponAmmo];
	new name[16], count[16];

	AmmoType_GetName(AmmoType_GetForWeapon(playerid, weaponid), name, sizeof(name));
	format(count, sizeof(count), "%d", ammo);

	PlayerTextDrawSetString(playerid, Text_Player[playerid][0], count);
	PlayerTextDrawSetString(playerid, Text_Player[playerid][1], name);

	PlayerTextDrawShow(playerid, Text_Player[playerid][0]);
	PlayerTextDrawShow(playerid, Text_Player[playerid][1]);
	return 1;
}

YCMD:ammo(playerid, params[], help)
{
	#pragma unused params, help

	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum siap untuk melakukan ini.");

	if(AccountData[playerid][pInEvent])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat mengganti amunisi di dalam event!");

	new weaponid = GetPlayerWeapon(playerid);

	if(!IsFirearmWeapon(weaponid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pegang senjata api terlebih dahulu untuk mengganti tipe amunisi.");

	new name[16];
	AmmoType_GetName(AmmoType_GetForWeapon(playerid, weaponid), name, sizeof(name));

	ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Tipe amunisi %s: %s", ReturnWeaponName(weaponid), name));

	Dialog_Show(playerid, "AmmoTypeMenu", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Samp Logic Ammo",
		"Standard "GRAY"- damage normal\n\
		"ORANGE"SUR+ "GRAY"- damage 20 persen lebih besar\n\
		"RED"JHP "GRAY"- 40 persen lebih sakit tanpa armor, 20 persen lebih lemah ke armor\n\
		"YELLOW"MM "GRAY"- 10 persen lebih besar, 50 persen tembus armor",
		"Pilih", "Batal");
	return 1;
}

Dialog:AmmoTypeMenu(playerid, response, listitem, inputtext[])
{
	#pragma unused inputtext

	if(!response) return 1;

	new weaponid = GetPlayerWeapon(playerid);

	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned] || !IsFirearmWeapon(weaponid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pegang senjata api terlebih dahulu untuk mengganti tipe amunisi.");

	switch(listitem)
	{
		case 1: AmmoType_SetForWeapon(playerid, weaponid, AMMO_TYPE_SURPLUS);
		case 2: AmmoType_SetForWeapon(playerid, weaponid, AMMO_TYPE_JHP);
		case 3: AmmoType_SetForWeapon(playerid, weaponid, AMMO_TYPE_MM);
		default: AmmoType_SetForWeapon(playerid, weaponid, AMMO_TYPE_STANDARD);
	}

	new name[16];
	AmmoType_GetName(AmmoType_GetForWeapon(playerid, weaponid), name, sizeof(name));
	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Tipe amunisi %s diganti ke %s.", ReturnWeaponName(weaponid), name));
	return 1;
}
