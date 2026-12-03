// Box Motor
// Item inventory yang bisa dipasang di sepeda motor.
// Isi box memakai tabel `vehicle_bagasi` dengan batas 2 kg
// (lihat GetVehicleStorageCapacityKg di vehicles_functions.inc).

VehicleBox_EnsureColumn()
{
	static query[320];
	mysql_format(g_SQL, query, sizeof(query),
		"SELECT COUNT(*) AS `cnt` FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'player_vehicles' AND `COLUMN_NAME` = 'PVeh_Box'");
	mysql_tquery(g_SQL, query, "VehicleBox_OnColumnChecked", "");
	return 1;
}

forward VehicleBox_OnColumnChecked();
public VehicleBox_OnColumnChecked()
{
	new exists;
	if(cache_num_rows() > 0) cache_get_value_name_int(0, "cnt", exists);
	if(exists == 0)
	{
		mysql_pquery(g_SQL, "ALTER TABLE `player_vehicles` ADD COLUMN `PVeh_Box` TINYINT(1) NOT NULL DEFAULT 0 COMMENT '1 = box motor terpasang' AFTER `PVeh_TireLocked`");
		printf("[Vehicle Box] Kolom PVeh_Box ditambahkan otomatis ke tabel player_vehicles.");
	}

	VehicleBox_EnsureLockColumn();
	return 1;
}

VehicleBox_EnsureLockColumn()
{
	static query[320];
	mysql_format(g_SQL, query, sizeof(query),
		"SELECT COUNT(*) AS `cnt` FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'player_vehicles' AND `COLUMN_NAME` = 'PVeh_BoxLock'");
	mysql_tquery(g_SQL, query, "VehicleBox_OnLockColumnChecked", "");
	return 1;
}

forward VehicleBox_OnLockColumnChecked();
public VehicleBox_OnLockColumnChecked()
{
	new exists;
	if(cache_num_rows() > 0) cache_get_value_name_int(0, "cnt", exists);
	if(exists > 0) return 1;

	mysql_pquery(g_SQL, "ALTER TABLE `player_vehicles` ADD COLUMN `PVeh_BoxLock` TINYINT(1) NOT NULL DEFAULT 0 COMMENT '1 = box motor terkunci' AFTER `PVeh_Box`");
	printf("[Vehicle Box] Kolom PVeh_BoxLock ditambahkan otomatis ke tabel player_vehicles.");
	return 1;
}

VehicleBox_SetInstalled(carid, bool:installed)
{
	if(carid < 0 || carid >= MAX_PRIVATE_VEHICLE) return 0;
	VehicleBoxInstalled[carid] = installed;

	static query[160];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_vehicles` SET `PVeh_Box` = %d WHERE `id` = %d", installed ? 1 : 0, PlayerVehicle[carid][pVehID]);
	mysql_pquery(g_SQL, query);
	return 1;
}

VehicleBox_SetLocked(carid, bool:locked)
{
	if(carid < 0 || carid >= MAX_PRIVATE_VEHICLE) return 0;
	VehicleBoxLocked[carid] = locked;

	static query[160];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_vehicles` SET `PVeh_BoxLock` = %d WHERE `id` = %d", locked ? 1 : 0, PlayerVehicle[carid][pVehID]);
	mysql_pquery(g_SQL, query);
	return 1;
}

VehicleBox_HasItems(carid)
{
	if(carid < 0 || carid >= MAX_PRIVATE_VEHICLE) return 0;

	for(new x; x < MAX_BAGASI_ITEMS; x++)
	{
		if(VehicleBagasi[carid][x][vehicleBagasiExists] && VehicleBagasi[carid][x][vehicleBagasiVDBID] == PlayerVehicle[carid][pVehID] && VehicleBagasi[carid][x][vehicleBagasiQuant] > 0)
			return 1;
	}
	return 0;
}

//----- OBJEK 3D BOX DI BELAKANG MOTOR -----

VehicleBox_LoadOffsets()
{
	for(new i; i < VEHICLE_BOX_MAX_MODEL_ID; i++)
	{
		VehicleBoxObjModel[i] = VEHICLE_BOX_ITEM_MODEL;
		VehicleBoxObjOffset[i][0] = VEHICLE_BOX_DEFAULT_X;
		VehicleBoxObjOffset[i][1] = VEHICLE_BOX_DEFAULT_Y;
		VehicleBoxObjOffset[i][2] = VEHICLE_BOX_DEFAULT_Z;
		VehicleBoxObjOffset[i][3] = 0.0;
		VehicleBoxObjOffset[i][4] = 0.0;
		VehicleBoxObjOffset[i][5] = 0.0;
	}

	mysql_tquery(g_SQL, "CREATE TABLE IF NOT EXISTS `vehicle_box_offsets` (\
		`Model` SMALLINT UNSIGNED NOT NULL, \
		`BoxModel` SMALLINT UNSIGNED NOT NULL DEFAULT 2912, \
		`OffsetX` FLOAT NOT NULL DEFAULT 0, \
		`OffsetY` FLOAT NOT NULL DEFAULT -0.78, \
		`OffsetZ` FLOAT NOT NULL DEFAULT 0.60, \
		`RotX` FLOAT NOT NULL DEFAULT 0, \
		`RotY` FLOAT NOT NULL DEFAULT 0, \
		`RotZ` FLOAT NOT NULL DEFAULT 0, \
		PRIMARY KEY (`Model`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4", "VehicleBox_OnTableReady", "");
	return 1;
}

forward VehicleBox_OnTableReady();
public VehicleBox_OnTableReady()
{
	mysql_tquery(g_SQL, "SELECT `Model`, `BoxModel`, `OffsetX`, `OffsetY`, `OffsetZ`, `RotX`, `RotY`, `RotZ` FROM `vehicle_box_offsets`", "VehicleBox_OnOffsetsLoaded", "");
	return 1;
}

forward VehicleBox_OnOffsetsLoaded();
public VehicleBox_OnOffsetsLoaded()
{
	new rows = cache_num_rows(), model, boxmodel;

	for(new i; i < rows; i++)
	{
		cache_get_value_name_int(i, "Model", model);
		if(model < 0 || model >= VEHICLE_BOX_MAX_MODEL_ID) continue;

		if(cache_get_value_name_int(i, "BoxModel", boxmodel) && boxmodel > 0)
			VehicleBoxObjModel[model] = boxmodel;

		cache_get_value_name_float(i, "OffsetX", VehicleBoxObjOffset[model][0]);
		cache_get_value_name_float(i, "OffsetY", VehicleBoxObjOffset[model][1]);
		cache_get_value_name_float(i, "OffsetZ", VehicleBoxObjOffset[model][2]);
		cache_get_value_name_float(i, "RotX", VehicleBoxObjOffset[model][3]);
		cache_get_value_name_float(i, "RotY", VehicleBoxObjOffset[model][4]);
		cache_get_value_name_float(i, "RotZ", VehicleBoxObjOffset[model][5]);
	}

	if(rows > 0) printf("[Vehicle Box] %d offset box motor dimuat dari database.", rows);
	return 1;
}

VehicleBox_DestroyObject(carid)
{
	if(carid < 0 || carid >= MAX_PRIVATE_VEHICLE) return 0;

	if(IsValidDynamicObject(VehicleBoxObject[carid]))
		DestroyDynamicObject(VehicleBoxObject[carid]);

	VehicleBoxObject[carid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
	VehicleBoxPhysic[carid] = -1;
	return 1;
}

VehicleBox_AttachObject(carid)
{
	if(carid < 0 || carid >= MAX_PRIVATE_VEHICLE) return 0;
	if(!VehicleBoxInstalled[carid]) return 0;
	if(!IsValidVehicle(PlayerVehicle[carid][pVehPhysic])) return 0;

	VehicleBox_DestroyObject(carid);

	new vmodel = PlayerVehicle[carid][pVehModelID];
	if(vmodel < 0 || vmodel >= VEHICLE_BOX_MAX_MODEL_ID) vmodel = 0;

	new objmodel = VehicleBoxObjModel[vmodel];
	if(objmodel < 1) objmodel = VEHICLE_BOX_ITEM_MODEL;

	VehicleBoxObject[carid] = CreateDynamicObject(objmodel, 0.0, 0.0, -1000.0,
		VehicleBoxObjOffset[vmodel][3], VehicleBoxObjOffset[vmodel][4], VehicleBoxObjOffset[vmodel][5],
		-1, -1, -1, 300.0, 300.0, -1);

	if(!IsValidDynamicObject(VehicleBoxObject[carid]))
	{
		VehicleBoxObject[carid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
		return 0;
	}

	AttachDynamicObjectToVehicle(VehicleBoxObject[carid], PlayerVehicle[carid][pVehPhysic],
		VehicleBoxObjOffset[vmodel][0],
		VehicleBoxObjOffset[vmodel][1],
		VehicleBoxObjOffset[vmodel][2],
		VehicleBoxObjOffset[vmodel][3],
		VehicleBoxObjOffset[vmodel][4],
		VehicleBoxObjOffset[vmodel][5]);

	VehicleBoxPhysic[carid] = PlayerVehicle[carid][pVehPhysic];
	return 1;
}

// Merapikan objek box: lepas saat motor hilang/parkir, tempel ulang saat spawn.
task VehicleBoxSync[1000]()
{
	foreach(new i : PvtVehicles)
	{
		if(VehicleBoxEditing[i]) continue;

		if(!VehicleBoxInstalled[i])
		{
			if(IsValidDynamicObject(VehicleBoxObject[i])) VehicleBox_DestroyObject(i);
			continue;
		}

		if(!IsValidVehicle(PlayerVehicle[i][pVehPhysic]))
		{
			if(VehicleBoxPhysic[i] != -1 || IsValidDynamicObject(VehicleBoxObject[i])) VehicleBox_DestroyObject(i);
			continue;
		}

		if(!IsValidDynamicObject(VehicleBoxObject[i]) || VehicleBoxPhysic[i] != PlayerVehicle[i][pVehPhysic])
			VehicleBox_AttachObject(i);
	}
}

#define VBOX_EDIT_PREVIEW 0
#define VBOX_EDIT_DRAG    1
#define VBOX_EDIT_LIMIT    10.0

new VehicleBoxEditorCar[MAX_PLAYERS] = {-1, ...};
new VehicleBoxEditorMode[MAX_PLAYERS];
new VehicleBoxEditorModel[MAX_PLAYERS];
new Float:VehicleBoxEditorOffset[MAX_PLAYERS][6];
new STREAMER_TAG_OBJECT:VehicleBoxEditorObject[MAX_PLAYERS];
new VehicleBoxEditorPhysic[MAX_PLAYERS] = {-1, ...};
new Float:VehicleBoxEditVehiclePos[MAX_PLAYERS][3];
new Float:VehicleBoxEditVehicleAngle[MAX_PLAYERS];

forward VehicleBox_ResetEditor(playerid);

VehicleBox_CheckSession(playerid)
{
	new carid = VehicleBoxEditorCar[playerid];
	if(carid < 0 || carid >= MAX_PRIVATE_VEHICLE) return 0;
	if(!IsPlayerConnected(playerid) || !AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return 0;
	if(AccountData[playerid][pAdmin] < 6 || !AccountData[playerid][pAdminDuty]) return 0;
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return 0;

	new physid = PlayerVehicle[carid][pVehPhysic];
	if(!IsValidVehicle(physid)) return 0;
	if(!IsPlayerNearVehicle(playerid, physid, 8.0)) return 0;
	return 1;
}

VehicleBox_ValidateSession(playerid)
{
	if(VehicleBox_CheckSession(playerid)) return 0;

	VehicleBox_ResetEditor(playerid);
	ShowTDN(playerid, NOTIFICATION_ERROR, "Editor Box Motor ditutup karena posisi, kendaraan, atau akses admin berubah.");
	return 1;
}

VehicleBox_ShowMenu(playerid)
{
	if(VehicleBox_ValidateSession(playerid)) return 1;

	new carid = VehicleBoxEditorCar[playerid];
	static caption[256];
	format(caption, sizeof(caption), "Box Motor - %s (%s)\nModel objek: %d\nOffset: %.2f / %.2f / %.2f\nRotasi: %.1f / %.1f / %.1f\nBerlaku untuk semua motor model %d.",
		GetVehicleModelName(PlayerVehicle[carid][pVehModelID]), PlayerVehicle[carid][pVehPlate],
		VehicleBoxEditorModel[playerid],
		VehicleBoxEditorOffset[playerid][0], VehicleBoxEditorOffset[playerid][1], VehicleBoxEditorOffset[playerid][2],
		VehicleBoxEditorOffset[playerid][3], VehicleBoxEditorOffset[playerid][4], VehicleBoxEditorOffset[playerid][5],
		PlayerVehicle[carid][pVehModelID]);

	Dialog_Show(playerid, "BoxEditMenu", DIALOG_STYLE_LIST, caption,
		"Ubah Model Objek\nEdit Posisi & Rotasi (Drag)\nInput Offset X Y Z\nInput Rotasi X Y Z\nReset Preview ke Default\nSimpan ke Database\nBatal", "Pilih", "Batal");
	return 1;
}

VehicleBox_DestroyPreview(playerid)
{
	if(IsValidDynamicObject(VehicleBoxEditorObject[playerid]))
		DestroyDynamicObject(VehicleBoxEditorObject[playerid]);

	VehicleBoxEditorObject[playerid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
	return 1;
}

VehicleBox_RebuildPreview(playerid)
{
	VehicleBox_DestroyPreview(playerid);
	VehicleBoxEditorMode[playerid] = VBOX_EDIT_PREVIEW;

	new carid = VehicleBoxEditorCar[playerid];
	if(carid < 0 || carid >= MAX_PRIVATE_VEHICLE) return 0;

	new physid = PlayerVehicle[carid][pVehPhysic];
	if(!IsValidVehicle(physid)) return 0;

	VehicleBoxEditorObject[playerid] = CreateDynamicObject(VehicleBoxEditorModel[playerid], 0.0, 0.0, -1000.0,
		VehicleBoxEditorOffset[playerid][3], VehicleBoxEditorOffset[playerid][4], VehicleBoxEditorOffset[playerid][5],
		-1, -1, -1, 300.0, 300.0, -1);

	if(!IsValidDynamicObject(VehicleBoxEditorObject[playerid]))
	{
		VehicleBoxEditorObject[playerid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
		ShowTDN(playerid, NOTIFICATION_ERROR, "Objek preview gagal dibuat. Periksa model objek Box Motor.");
		return 0;
	}

	AttachDynamicObjectToVehicle(VehicleBoxEditorObject[playerid], physid,
		VehicleBoxEditorOffset[playerid][0], VehicleBoxEditorOffset[playerid][1], VehicleBoxEditorOffset[playerid][2],
		VehicleBoxEditorOffset[playerid][3], VehicleBoxEditorOffset[playerid][4], VehicleBoxEditorOffset[playerid][5]);
	VehicleBoxEditorPhysic[playerid] = physid;
	return 1;
}

VehicleBox_ResetEditor(playerid)
{
	new carid = VehicleBoxEditorCar[playerid];
	VehicleBox_DestroyPreview(playerid);
	VehicleBoxEditorCar[playerid] = -1;
	VehicleBoxEditorMode[playerid] = VBOX_EDIT_PREVIEW;
	VehicleBoxEditorModel[playerid] = 0;
	VehicleBoxEditorPhysic[playerid] = -1;

	for(new i; i < 6; i++) VehicleBoxEditorOffset[playerid][i] = 0.0;

	if(carid >= 0 && carid < MAX_PRIVATE_VEHICLE)
	{
		VehicleBoxEditing[carid] = false;
		VehicleBox_DestroyObject(carid);
		if(VehicleBoxInstalled[carid] && IsValidVehicle(PlayerVehicle[carid][pVehPhysic]))
			VehicleBox_AttachObject(carid);
	}
	return 1;
}

VehicleBox_CheckModel(modelid)
{
	if(modelid < 1 || modelid > 19300) return 0;

	new STREAMER_TAG_OBJECT:objectid = CreateDynamicObject(modelid, 0.0, 0.0, -1000.0, 0.0, 0.0, 0.0,
		-1, -1, -1, 1.0, 1.0, -1);
	if(!IsValidDynamicObject(objectid)) return 0;

	DestroyDynamicObject(objectid);
	return 1;
}

VehicleBox_ShowModelInput(playerid)
{
	static dialog[512];
	format(dialog, sizeof(dialog), "Model objek saat ini: %d\n\nMasukkan model objek Box Motor (1 - 19300).\nModel 2912 adalah box bawaan.", VehicleBoxEditorModel[playerid]);
	Dialog_Show(playerid, "BoxEditModel", DIALOG_STYLE_INPUT, "Editor Box Motor - Model Objek", dialog, "Terapkan", "Kembali");
	return 1;
}

VehicleBox_ShowOffsetInput(playerid)
{
	static dialog[512];
	format(dialog, sizeof(dialog), "Offset saat ini: %.3f %.3f %.3f\n\nMasukkan tiga angka dipisah spasi:\nOffsetX OffsetY OffsetZ\nContoh: 0.000 -0.780 0.600\nJarak maksimal setiap sumbu: 10.0.",
		VehicleBoxEditorOffset[playerid][0], VehicleBoxEditorOffset[playerid][1], VehicleBoxEditorOffset[playerid][2]);
	Dialog_Show(playerid, "BoxEditOffset", DIALOG_STYLE_INPUT, "Editor Box Motor - Offset", dialog, "Terapkan", "Kembali");
	return 1;
}

VehicleBox_ShowRotInput(playerid)
{
	static dialog[512];
	format(dialog, sizeof(dialog), "Rotasi saat ini: %.1f %.1f %.1f\n\nMasukkan tiga angka dipisah spasi:\nRotX RotY RotZ\nContoh: 0.0 0.0 0.0\nRentang setiap sumbu: -360.0 sampai 360.0.",
		VehicleBoxEditorOffset[playerid][3], VehicleBoxEditorOffset[playerid][4], VehicleBoxEditorOffset[playerid][5]);
	Dialog_Show(playerid, "BoxEditRot", DIALOG_STYLE_INPUT, "Editor Box Motor - Rotasi", dialog, "Terapkan", "Kembali");
	return 1;
}

VehicleBox_BeginDrag(playerid)
{
	if(VehicleBox_ValidateSession(playerid)) return 1;

	new carid = VehicleBoxEditorCar[playerid];
	new physid = PlayerVehicle[carid][pVehPhysic];
	if(!IsVehicleEmpty(physid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Motor harus kosong saat mengedit posisi Box Motor!");
		return VehicleBox_ShowMenu(playerid);
	}

	new Float:vx, Float:vy, Float:vz, Float:angle;
	GetVehiclePos(physid, vx, vy, vz);
	GetVehicleZAngle(physid, angle);

	new Float:cosine = floatcos(angle, degrees), Float:sine = floatsin(angle, degrees);
	new Float:worldx = vx + VehicleBoxEditorOffset[playerid][0] * cosine + VehicleBoxEditorOffset[playerid][1] * sine;
	new Float:worldy = vy + VehicleBoxEditorOffset[playerid][1] * cosine - VehicleBoxEditorOffset[playerid][0] * sine;
	new Float:worldz = vz + VehicleBoxEditorOffset[playerid][2];
	new Float:worldrot = angle + VehicleBoxEditorOffset[playerid][5];

	VehicleBoxEditVehiclePos[playerid][0] = vx;
	VehicleBoxEditVehiclePos[playerid][1] = vy;
	VehicleBoxEditVehiclePos[playerid][2] = vz;
	VehicleBoxEditVehicleAngle[playerid] = angle;

	VehicleBox_DestroyPreview(playerid);
	VehicleBoxEditorObject[playerid] = CreateDynamicObject(VehicleBoxEditorModel[playerid], worldx, worldy, worldz,
		VehicleBoxEditorOffset[playerid][3], VehicleBoxEditorOffset[playerid][4], worldrot,
		-1, -1, -1, 300.0, 300.0, -1);

	if(!IsValidDynamicObject(VehicleBoxEditorObject[playerid]) || !EditDynamicObject(playerid, VehicleBoxEditorObject[playerid]))
	{
		VehicleBox_RebuildPreview(playerid);
		ShowTDN(playerid, NOTIFICATION_ERROR, "Mode edit posisi Box Motor gagal dimulai.");
		return VehicleBox_ShowMenu(playerid);
	}

	VehicleBoxEditorMode[playerid] = VBOX_EDIT_DRAG;
	ShowTDN(playerid, NOTIFICATION_INFO, "Geser atau putar box, lalu tekan ENTER untuk simpan atau ESC untuk batal.");
	return 1;
}

VehicleBox_EditCallback(playerid, STREAMER_TAG_OBJECT:objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
	if(VehicleBoxEditorMode[playerid] != VBOX_EDIT_DRAG || objectid != VehicleBoxEditorObject[playerid]) return 0;
	if(response == EDIT_RESPONSE_UPDATE) return 1;
	if(VehicleBox_ValidateSession(playerid)) return 1;

	new carid = VehicleBoxEditorCar[playerid];
	new physid = PlayerVehicle[carid][pVehPhysic];

	if(response == EDIT_RESPONSE_CANCEL)
	{
		VehicleBox_RebuildPreview(playerid);
		return VehicleBox_ShowMenu(playerid);
	}

	if(response != EDIT_RESPONSE_FINAL || !IsVehicleEmpty(physid))
	{
		VehicleBox_RebuildPreview(playerid);
		if(response == EDIT_RESPONSE_FINAL)
			ShowTDN(playerid, NOTIFICATION_ERROR, "Edit dibatalkan karena motor tidak kosong.");
		return VehicleBox_ShowMenu(playerid);
	}

	new Float:vx, Float:vy, Float:vz, Float:angle;
	GetVehiclePos(physid, vx, vy, vz);
	GetVehicleZAngle(physid, angle);

	new Float:anglediff = angle - VehicleBoxEditVehicleAngle[playerid];
	if(anglediff > 180.0) anglediff -= 360.0;
	else if(anglediff < -180.0) anglediff += 360.0;

	if(floatabs(vx - VehicleBoxEditVehiclePos[playerid][0]) > 0.1 ||
		floatabs(vy - VehicleBoxEditVehiclePos[playerid][1]) > 0.1 ||
		floatabs(vz - VehicleBoxEditVehiclePos[playerid][2]) > 0.1 || floatabs(anglediff) > 0.5)
	{
		VehicleBox_RebuildPreview(playerid);
		ShowTDN(playerid, NOTIFICATION_ERROR, "Edit dibatalkan karena posisi motor berubah.");
		return VehicleBox_ShowMenu(playerid);
	}

	new Float:dx = x - vx, Float:dy = y - vy;
	new Float:cosine = floatcos(angle, degrees), Float:sine = floatsin(angle, degrees);
	new Float:offsetx = dx * cosine - dy * sine;
	new Float:offsety = dx * sine + dy * cosine;
	new Float:offsetz = z - vz;
	new Float:rotx = rx, Float:roty = ry, Float:rotz = rz - angle;

	while(rotx > 360.0) rotx -= 360.0;
	while(rotx < -360.0) rotx += 360.0;
	while(roty > 360.0) roty -= 360.0;
	while(roty < -360.0) roty += 360.0;
	while(rotz > 360.0) rotz -= 360.0;
	while(rotz < -360.0) rotz += 360.0;

	if(floatabs(offsetx) > VBOX_EDIT_LIMIT || floatabs(offsety) > VBOX_EDIT_LIMIT || floatabs(offsetz) > VBOX_EDIT_LIMIT)
	{
		VehicleBox_RebuildPreview(playerid);
		ShowTDN(playerid, NOTIFICATION_ERROR, "Offset Box Motor maksimal 10.0 pada setiap sumbu.");
		return VehicleBox_ShowMenu(playerid);
	}

	VehicleBoxEditorOffset[playerid][0] = offsetx;
	VehicleBoxEditorOffset[playerid][1] = offsety;
	VehicleBoxEditorOffset[playerid][2] = offsetz;
	VehicleBoxEditorOffset[playerid][3] = rotx;
	VehicleBoxEditorOffset[playerid][4] = roty;
	VehicleBoxEditorOffset[playerid][5] = rotz;

	VehicleBox_RebuildPreview(playerid);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Posisi dan rotasi preview Box Motor diperbarui. Tekan Simpan untuk menyimpan.");
	return VehicleBox_ShowMenu(playerid);
}

VehicleBox_RefreshModel(modelid, skipcar)
{
	foreach(new carid : PvtVehicles)
	{
		if(carid == skipcar || VehicleBoxEditing[carid]) continue;
		if(PlayerVehicle[carid][pVehModelID] == modelid && VehicleBoxInstalled[carid])
			VehicleBox_AttachObject(carid);
	}
	return 1;
}

VehicleBox_SaveEditor(playerid)
{
	if(VehicleBox_ValidateSession(playerid)) return 1;

	new carid = VehicleBoxEditorCar[playerid];
	new bikemodel = PlayerVehicle[carid][pVehModelID];
	new boxmodel = VehicleBoxEditorModel[playerid];
	static query[640];

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `vehicle_box_offsets` (`Model`, `BoxModel`, `OffsetX`, `OffsetY`, `OffsetZ`, `RotX`, `RotY`, `RotZ`) VALUES (%d, %d, %.4f, %.4f, %.4f, %.4f, %.4f, %.4f) ON DUPLICATE KEY UPDATE `BoxModel` = VALUES(`BoxModel`), `OffsetX` = VALUES(`OffsetX`), `OffsetY` = VALUES(`OffsetY`), `OffsetZ` = VALUES(`OffsetZ`), `RotX` = VALUES(`RotX`), `RotY` = VALUES(`RotY`), `RotZ` = VALUES(`RotZ`)",
		bikemodel, boxmodel,
		VehicleBoxEditorOffset[playerid][0], VehicleBoxEditorOffset[playerid][1], VehicleBoxEditorOffset[playerid][2],
		VehicleBoxEditorOffset[playerid][3], VehicleBoxEditorOffset[playerid][4], VehicleBoxEditorOffset[playerid][5]);
	mysql_query(g_SQL, query);

	if(mysql_errno(g_SQL) != 0 || cache_affected_rows() < 0)
	{
		static error[128];
		mysql_error(error, sizeof(error), g_SQL);
		printf("[Vehicle Box] Gagal menyimpan editor: %s", error);
		ShowTDN(playerid, NOTIFICATION_ERROR, "Gagal menyimpan Box Motor ke database. Perubahan belum diterapkan.");
		return VehicleBox_ShowMenu(playerid);
	}

	VehicleBoxObjModel[bikemodel] = boxmodel;
	for(new i; i < 6; i++) VehicleBoxObjOffset[bikemodel][i] = VehicleBoxEditorOffset[playerid][i];

	VehicleBox_ResetEditor(playerid);
	VehicleBox_RefreshModel(bikemodel, carid);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Box Motor model %d berhasil disimpan ke database.", bikemodel));
	SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mengedit Box Motor untuk model %d (objek %d).", AccountData[playerid][pAdminname], bikemodel, boxmodel);
	return 1;
}

YCMD:editbox(playerid, params[], help)
{
	#pragma unused params, help

	if(AccountData[playerid][pAdmin] < 6) return PermissionError(playerid);
	if(!AccountData[playerid][pAdminDuty]) return PermissionErrorDuty(playerid);
	if(VehicleBoxEditorCar[playerid] != -1) return VehicleBox_ShowMenu(playerid);

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki untuk mengedit Box Motor!");

	new physid = GetNearestVehicleToPlayer(playerid, 3.5, false);
	if(physid == INVALID_VEHICLE_ID)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");
	if(!IsABike(physid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Box Motor hanya dapat diedit di dekat sepeda motor!");

	new carid = Vehicle_GetIterID(physid);
	if(carid == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini bukan kendaraan pribadi!");
	if(!IsPlayerNearVehicle(playerid, physid, 3.5))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan motor tersebut!");

	if(VehicleBoxEditing[carid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Motor tersebut sedang diedit oleh admin lain!");

	new bikemodel = PlayerVehicle[carid][pVehModelID];
	VehicleBoxEditorCar[playerid] = carid;
	VehicleBoxEditing[carid] = true;
	VehicleBoxEditorModel[playerid] = VehicleBoxObjModel[bikemodel];

	for(new i; i < 6; i++) VehicleBoxEditorOffset[playerid][i] = VehicleBoxObjOffset[bikemodel][i];

	VehicleBox_DestroyObject(carid);
	VehicleBox_RebuildPreview(playerid);
	VehicleBox_ShowMenu(playerid);
	return 1;
}

Dialog:BoxEditMenu(playerid, response, listitem, inputtext[])
{
	#pragma unused inputtext

	if(VehicleBoxEditorCar[playerid] == -1) return 1;
	if(!response)
	{
		VehicleBox_ResetEditor(playerid);
		ShowTDN(playerid, NOTIFICATION_INFO, "Editor Box Motor ditutup tanpa menyimpan perubahan.");
		return 1;
	}
	if(VehicleBox_ValidateSession(playerid)) return 1;

	switch(listitem)
	{
		case 0: VehicleBox_ShowModelInput(playerid);
		case 1: VehicleBox_BeginDrag(playerid);
		case 2: VehicleBox_ShowOffsetInput(playerid);
		case 3: VehicleBox_ShowRotInput(playerid);
		case 4:
		{
			VehicleBoxEditorModel[playerid] = VEHICLE_BOX_ITEM_MODEL;
			VehicleBoxEditorOffset[playerid][0] = VEHICLE_BOX_DEFAULT_X;
			VehicleBoxEditorOffset[playerid][1] = VEHICLE_BOX_DEFAULT_Y;
			VehicleBoxEditorOffset[playerid][2] = VEHICLE_BOX_DEFAULT_Z;
			VehicleBoxEditorOffset[playerid][3] = 0.0;
			VehicleBoxEditorOffset[playerid][4] = 0.0;
			VehicleBoxEditorOffset[playerid][5] = 0.0;
			VehicleBox_RebuildPreview(playerid);
			ShowTDN(playerid, NOTIFICATION_INFO, "Preview dikembalikan ke default. Tekan Simpan untuk menerapkannya.");
			VehicleBox_ShowMenu(playerid);
		}
		case 5: VehicleBox_SaveEditor(playerid);
		case 6:
		{
			VehicleBox_ResetEditor(playerid);
			ShowTDN(playerid, NOTIFICATION_INFO, "Editor Box Motor ditutup tanpa menyimpan perubahan.");
		}
	}
	return 1;
}

Dialog:BoxEditModel(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem

	if(VehicleBoxEditorCar[playerid] == -1) return 1;
	if(VehicleBox_ValidateSession(playerid)) return 1;
	if(!response) return VehicleBox_ShowMenu(playerid);

	new modelid;
	if(sscanf(inputtext, "d", modelid) || !VehicleBox_CheckModel(modelid))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Model objek tidak valid. Masukkan ID 1 - 19300 yang tersedia.");
		return VehicleBox_ShowModelInput(playerid);
	}

	VehicleBoxEditorModel[playerid] = modelid;
	VehicleBox_RebuildPreview(playerid);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Model preview Box Motor diubah menjadi %d.", modelid));
	return VehicleBox_ShowMenu(playerid);
}

Dialog:BoxEditOffset(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem

	if(VehicleBoxEditorCar[playerid] == -1) return 1;
	if(VehicleBox_ValidateSession(playerid)) return 1;
	if(!response) return VehicleBox_ShowMenu(playerid);

	new Float:offsetx, Float:offsety, Float:offsetz;
	if(sscanf(inputtext, "fff", offsetx, offsety, offsetz) ||
		floatabs(offsetx) > VBOX_EDIT_LIMIT || floatabs(offsety) > VBOX_EDIT_LIMIT || floatabs(offsetz) > VBOX_EDIT_LIMIT)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Format offset salah. Gunakan tiga angka dengan nilai -10.0 sampai 10.0.");
		return VehicleBox_ShowOffsetInput(playerid);
	}

	VehicleBoxEditorOffset[playerid][0] = offsetx;
	VehicleBoxEditorOffset[playerid][1] = offsety;
	VehicleBoxEditorOffset[playerid][2] = offsetz;
	VehicleBox_RebuildPreview(playerid);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Offset preview Box Motor diperbarui.");
	return VehicleBox_ShowMenu(playerid);
}

Dialog:BoxEditRot(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem

	if(VehicleBoxEditorCar[playerid] == -1) return 1;
	if(VehicleBox_ValidateSession(playerid)) return 1;
	if(!response) return VehicleBox_ShowMenu(playerid);

	new Float:rotx, Float:roty, Float:rotz;
	if(sscanf(inputtext, "fff", rotx, roty, rotz) ||
		floatabs(rotx) > 360.0 || floatabs(roty) > 360.0 || floatabs(rotz) > 360.0)
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Format rotasi salah. Gunakan tiga angka dengan nilai -360.0 sampai 360.0.");
		return VehicleBox_ShowRotInput(playerid);
	}

	VehicleBoxEditorOffset[playerid][3] = rotx;
	VehicleBoxEditorOffset[playerid][4] = roty;
	VehicleBoxEditorOffset[playerid][5] = rotz;
	VehicleBox_RebuildPreview(playerid);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Rotasi preview Box Motor diperbarui.");
	return VehicleBox_ShowMenu(playerid);
}

task VehicleBoxEditorSync[1000]()
{
	foreach(new playerid : Player)
	{
		if(VehicleBoxEditorCar[playerid] == -1 || VehicleBoxEditorMode[playerid] == VBOX_EDIT_DRAG) continue;
		if(VehicleBox_ValidateSession(playerid)) continue;

		new carid = VehicleBoxEditorCar[playerid];
		if(!IsValidDynamicObject(VehicleBoxEditorObject[playerid]) || VehicleBoxEditorPhysic[playerid] != PlayerVehicle[carid][pVehPhysic])
			VehicleBox_RebuildPreview(playerid);
	}
}

YCMD:pasangbox(playerid, params[], help)
{
	#pragma unused params, help

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

	new physid = GetNearestVehicleToPlayer(playerid, 3.5, false);
	if(physid == INVALID_VEHICLE_ID)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");
	if(!IsABike(physid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Box hanya dapat dipasang pada sepeda motor!");

	new carid = Vehicle_GetIterID(physid);
	if(carid == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini bukan kendaraan pribadi!");
	if(PlayerVehicle[carid][pVehOwnerID] != AccountData[playerid][pID])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik kendaraan ini!");
	if(VehicleBoxInstalled[carid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Motor ini sudah memiliki box!");
	if(!PlayerHasItem(playerid, VEHICLE_BOX_ITEM_NAME))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Box Motor di inventory!");

	Inventory_Remove(playerid, VEHICLE_BOX_ITEM_NAME, 1);
	VehicleBox_SetInstalled(carid, true);
	VehicleBox_AttachObject(carid);

	ShowItemBox(playerid, VEHICLE_BOX_ITEM_NAME, "Removed 1x", VEHICLE_BOX_ITEM_MODEL, 5);
	SendRPMeAboveHead(playerid, sprintf("Memasang box pada motor %s.", PlayerVehicle[carid][pVehPlate]));
	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Box Motor berhasil dipasang! Gunakan /box untuk membukanya.");
	return 1;
}

YCMD:lepasbox(playerid, params[], help)
{
	#pragma unused params, help

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

	new physid = GetNearestVehicleToPlayer(playerid, 3.5, false);
	if(physid == INVALID_VEHICLE_ID)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");
	if(!IsABike(physid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Box hanya terpasang pada sepeda motor!");

	new carid = Vehicle_GetIterID(physid);
	if(carid == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini bukan kendaraan pribadi!");
	if(PlayerVehicle[carid][pVehOwnerID] != AccountData[playerid][pID])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik kendaraan ini!");
	if(!VehicleBoxInstalled[carid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Motor ini tidak memiliki box!");
	if(VehicleBox_HasItems(carid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kosongkan isi box terlebih dahulu!");

	static Float:newweight;
	newweight = GetTotalWeightFloat(playerid) + float(GetItemWeight(VEHICLE_BOX_ITEM_NAME))/1000.0;
	if(newweight > GetPlayerInventoryWeight(playerid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda penuh!");

	VehicleBox_SetInstalled(carid, false);
	VehicleBox_DestroyObject(carid);
	Inventory_Add(playerid, VEHICLE_BOX_ITEM_NAME, VEHICLE_BOX_ITEM_MODEL, 1);

	ShowItemBox(playerid, VEHICLE_BOX_ITEM_NAME, "Received 1x", VEHICLE_BOX_ITEM_MODEL, 5);
	SendRPMeAboveHead(playerid, sprintf("Melepas box dari motor %s.", PlayerVehicle[carid][pVehPlate]));
	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Box Motor berhasil dilepas dan disimpan ke inventory.");
	return 1;
}

YCMD:box(playerid, params[], help)
{
	#pragma unused params, help

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

	new physid = GetNearestVehicleToPlayer(playerid, 3.5, false);
	if(physid == INVALID_VEHICLE_ID)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

	new carid = Vehicle_GetIterID(physid);
	if(carid == -1 || !VehicleBoxInstalled[carid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada box motor di dekat anda!");
	if(VehicleBoxLocked[carid] && PlayerVehicle[carid][pVehOwnerID] != AccountData[playerid][pID])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Box motor ini terkunci!");
	if(VehicleCore[physid][vCoreLocked])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");

	AccountData[playerid][pTempVehIterID] = carid;
	AccountData[playerid][pMenuShowed] = true;
	Dialog_Show(playerid, "BoxStorage", DIALOG_STYLE_LIST, sprintf("Box Motor "YELLOW"%s "HopePride"- %s", GetVehicleModelName(PlayerVehicle[carid][pVehModelID]), PlayerVehicle[carid][pVehPlate]), "Simpan Barang\nAmbil Barang", "Pilih", "Batal");
	return 1;
}

YCMD:kuncibox(playerid, params[], help)
{
	#pragma unused params, help

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

	new physid = GetNearestVehicleToPlayer(playerid, 3.5, false);
	if(physid == INVALID_VEHICLE_ID)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

	new carid = Vehicle_GetIterID(physid);
	if(carid == -1 || !VehicleBoxInstalled[carid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada box motor di dekat anda!");
	if(PlayerVehicle[carid][pVehOwnerID] != AccountData[playerid][pID])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya pemilik motor yang dapat mengunci box!");

	VehicleBox_SetLocked(carid, !VehicleBoxLocked[carid]);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, VehicleBoxLocked[carid] ? "Box motor dikunci." : "Kunci box motor dibuka.");
	return 1;
}

Dialog:BoxStorage(playerid, response, listitem, inputtext[])
{
	#pragma unused inputtext

	if(AccountData[playerid][pTempVehIterID] == -1)
	{
		AccountData[playerid][pMenuShowed] = false;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak sedang mengecek box!");
	}

	static vehid;
	vehid = AccountData[playerid][pTempVehIterID];

	if(!response)
	{
		AccountData[playerid][pMenuShowed] = false;
		AccountData[playerid][pTempVehIterID] = -1;
		return 1;
	}

	if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic]))
	{
		AccountData[playerid][pMenuShowed] = false;
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak ada di dalam server!");
	}

	if(!IsPlayerNearVehicle(playerid, PlayerVehicle[vehid][pVehPhysic], 3.5))
	{
		AccountData[playerid][pMenuShowed] = false;
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak dekat dengan anda!");
	}

	if(VehicleBoxLocked[vehid] && PlayerVehicle[vehid][pVehOwnerID] != AccountData[playerid][pID])
	{
		AccountData[playerid][pMenuShowed] = false;
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Box motor ini terkunci!");
	}

	switch(listitem)
	{
		case 0:
		{
			static string[1218];
			new count = 0;

			format(string, sizeof(string), "Nama Item\tJumlah\tBerat (%.3f/%d kg)\n", GetBagasiTotalWeightFloat(vehid), GetVehicleStorageCapacityKg(vehid));
			for(new index; index < MAX_INVENTORY; index++)
			{
				if(InventoryData[playerid][index][invExists])
				{
					for(new i; i < sizeof(g_aInventoryItems); i ++) if (!strcmp(g_aInventoryItems[i][e_InventoryItem], InventoryData[playerid][index][invItem], true))
					{
						if (i % 2 == 0)
							format(string, sizeof(string), "%s"WHITE"%s\t"WHITE"%d\t"WHITE"-\n", string, InventoryData[playerid][index][invItem], InventoryData[playerid][index][invQuantity]);
						else
							format(string, sizeof(string), "%s"GRAY"%s\t"GRAY"%d\t"GRAY"-\n", string, InventoryData[playerid][index][invItem], InventoryData[playerid][index][invQuantity]);

						PlayerListitem[playerid][count++] = index;
					}
				}
			}

			if(count == 0)
			{
				Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, sprintf("Box Motor "YELLOW"%s "HopePride"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]),
				"Anda tidak memiliki barang yang dapat disimpan!", "Tutup", "");
			}
			else
			{
				Dialog_Show(playerid, "VehicleStorageDeposit", DIALOG_STYLE_TABLIST_HEADERS, sprintf("Box Motor "YELLOW"%s "HopePride"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), string, "Pilih", "Batal");
			}
		}
		case 1:
		{
			index_pagination[playerid] = 0;
			Vehicle_ShowBagasi(playerid, vehid);
		}
	}
	return 1;
}
