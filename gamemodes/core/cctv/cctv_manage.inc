//------ manajemen kamera CCTV (add / edit / remove, tersimpan di MySQL) ----------//

new CctvEditIndex[MAX_PLAYERS];
new CctvPendingID[MAX_PLAYERS];
new CctvPendingName[MAX_PLAYERS][CCTV_NAME_SIZE];
new Float:CctvPendingCam[MAX_PLAYERS][6];
new CctvPendingInterior[MAX_PLAYERS];
new CctvPendingWorld[MAX_PLAYERS];

// state mode atur POV (ala editobject)
new CctvEditorIdx[MAX_PLAYERS];
new Float:CctvEditorPos[MAX_PLAYERS][3];
new Float:CctvEditorYaw[MAX_PLAYERS];
new Float:CctvEditorPitch[MAX_PLAYERS];
new CctvEditorOldInterior[MAX_PLAYERS];
new CctvEditorOldWorld[MAX_PLAYERS];

#define CCTV_EDIT_STEP_YAW     2.0
#define CCTV_EDIT_STEP_PITCH   1.5
#define CCTV_EDIT_STEP_HEIGHT  0.25

static Cctv_CaptureView(playerid, Float:cam[6], &interior, &world)
{
    new Float:x, Float:y, Float:z, Float:angle;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angle);

    cam[0] = x;
    cam[1] = y;
    cam[2] = z + 0.6;
    cam[3] = x + (15.0 * floatsin(-angle, degrees));
    cam[4] = y + (15.0 * floatcos(-angle, degrees));
    cam[5] = cam[2];

    interior = GetPlayerInterior(playerid);
    world = GetPlayerVirtualWorld(playerid);
    return 1;
}

static Cctv_Log(playerid, const prefix[], const target[], const message[])
{
    static string[256];
    mysql_format(g_SQL, string, sizeof(string), "INSERT INTO `admin_logs` SET `Prefix` = '%s', `Admin` = '%e', `AdminUCP` = '%e', `UCPTarget` = '%e'", prefix, AccountData[playerid][pAdminname], AccountData[playerid][pUCP], target);
    mysql_pquery(g_SQL, string);
    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s %s", AccountData[playerid][pAdminname], message);
    return 1;
}

static Cctv_ShowManager(playerid)
{
    static string[4096], line[96];
    string[0] = EOS;

    strcat(string, "Tambah kamera (dari posisi & arah saya)\n", sizeof(string));

    for(new i = 0; i < CctvCount; i++)
    {
        if(CctvData[i][cctvID] > 0)
            format(line, sizeof(line), "%d. %s (ID %d)\n", i + 1, CctvData[i][cctvName], CctvData[i][cctvID]);
        else
            format(line, sizeof(line), "%d. %s (bawaan)\n", i + 1, CctvData[i][cctvName]);

        strcat(string, line, sizeof(string));
    }

    Dialog_Show(playerid, "CctvManage", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Manajemen CCTV", string, "Pilih", "Tutup");
    return 1;
}

static Cctv_ShowEdit(playerid)
{
    new idx = CctvEditIndex[playerid];
    if(idx < 0 || idx >= CctvCount) return Cctv_ShowManager(playerid);

    new caption[96];
    format(caption, sizeof(caption), "CCTV%s - %s", (CctvData[idx][cctvID] > 0) ? ("") : (" (bawaan)"), CctvData[idx][cctvName]);

    Dialog_Show(playerid, "CctvEdit", DIALOG_STYLE_LIST, caption,
        "Ubah nama\nAtur POV (tinggi & putar kiri/kanan/atas/bawah)\nPindahkan ke posisi & arah saya sekarang\nTeleport ke kamera\nHapus kamera\nKembali ke daftar",
        "Pilih", "Tutup");
    return 1;
}

static Cctv_MoveToView(playerid, idx)
{
    Cctv_CaptureView(playerid, CctvPendingCam[playerid], CctvPendingInterior[playerid], CctvPendingWorld[playerid]);
    CctvPendingID[playerid] = CctvData[idx][cctvID];

    static string[512];
    mysql_format(g_SQL, string, sizeof(string), "UPDATE `cctv_cameras` SET `PosX` = %f, `PosY` = %f, `PosZ` = %f, `LookX` = %f, `LookY` = %f, `LookZ` = %f, `Interior` = %d, `World` = %d WHERE `ID` = %d",
        CctvPendingCam[playerid][0], CctvPendingCam[playerid][1], CctvPendingCam[playerid][2],
        CctvPendingCam[playerid][3], CctvPendingCam[playerid][4], CctvPendingCam[playerid][5],
        CctvPendingInterior[playerid], CctvPendingWorld[playerid], CctvPendingID[playerid]);
    mysql_pquery(g_SQL, string, "Cctv_OnCameraMoved", "i", playerid);
    return 1;
}

//------ mode atur POV kamera (tinggi & arah) ala editobject ----------//
static Cctv_EditorApply(playerid)
{
    new Float:lx, Float:ly, Float:lz;
    Cctv_GetLookAt(CctvEditorPos[playerid][0], CctvEditorPos[playerid][1], CctvEditorPos[playerid][2],
        CctvEditorYaw[playerid], CctvEditorPitch[playerid], lx, ly, lz);

    SetPlayerCameraPos(playerid, CctvEditorPos[playerid][0], CctvEditorPos[playerid][1], CctvEditorPos[playerid][2]);
    SetPlayerCameraLookAt(playerid, lx, ly, lz, CAMERA_CUT);
    return 1;
}

static Cctv_EditorHUD(playerid)
{
    static text[128];
    format(text, sizeof(text), "~y~Z~w~ %.2f  ~y~Yaw~w~ %.0f  ~y~Pitch~w~ %.0f", CctvEditorPos[playerid][2], CctvEditorYaw[playerid], CctvEditorPitch[playerid]);
    GameTextForPlayer(playerid, text, 5000, 4);
    return 1;
}

static Cctv_StartEditor(playerid, idx)
{
    if(idx < 0 || idx >= CctvCount) return Cctv_ShowManager(playerid);
    if(CctvEditing[playerid]) return 1;
    if(InCctv[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Keluar dulu dari mode CCTV!");

    if(IsPlayerInAnyVehicle(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Turun dari kendaraan dulu untuk mengatur POV kamera.");

    CctvEditorIdx[playerid] = idx;
    CctvEditorPos[playerid][0] = CctvData[idx][cctvCamX];
    CctvEditorPos[playerid][1] = CctvData[idx][cctvCamY];
    CctvEditorPos[playerid][2] = CctvData[idx][cctvCamZ];

    Cctv_GetAngles(CctvData[idx][cctvCamX], CctvData[idx][cctvCamY], CctvData[idx][cctvCamZ],
        CctvData[idx][cctvLookX], CctvData[idx][cctvLookY], CctvData[idx][cctvLookZ],
        CctvEditorYaw[playerid], CctvEditorPitch[playerid]);

    CctvEditorOldInterior[playerid] = GetPlayerInterior(playerid);
    CctvEditorOldWorld[playerid] = GetPlayerVirtualWorld(playerid);

    SetPlayerInterior(playerid, CctvData[idx][cctvInterior]);
    SetPlayerVirtualWorld(playerid, CctvData[idx][cctvWorld]);

    CctvEditing[playerid] = true;
    TogglePlayerControllable(playerid, false);
    Cctv_EditorApply(playerid);
    Cctv_EditorHUD(playerid);

    SendClientMessage(playerid, Y_WHITE, "[CCTV] Panah: putar arah (kiri/kanan = geser pandangan, atas/bawah = pitch)");
    SendClientMessage(playerid, Y_WHITE, "[CCTV] SPACE: naik  |  C: turun  |  ENTER: simpan  |  N: batal");
    return 1;
}

static Cctv_EndEditor(playerid, bool:backToMenu)
{
    if(!CctvEditing[playerid]) return 1;
    CctvEditing[playerid] = false;

    TogglePlayerControllable(playerid, true);
    SetCameraBehindPlayer(playerid);
    SetPlayerInterior(playerid, CctvEditorOldInterior[playerid]);
    SetPlayerVirtualWorld(playerid, CctvEditorOldWorld[playerid]);
    GameTextForPlayer(playerid, " ", 100, 4);

    if(backToMenu && IsPlayerConnected(playerid))
        Cctv_ShowEdit(playerid);
    return 1;
}

static Cctv_SaveEditor(playerid)
{
    new idx = CctvEditorIdx[playerid];
    if(idx < 0 || idx >= CctvCount) return Cctv_EndEditor(playerid, true);

    new Float:lx, Float:ly, Float:lz;
    Cctv_GetLookAt(CctvEditorPos[playerid][0], CctvEditorPos[playerid][1], CctvEditorPos[playerid][2],
        CctvEditorYaw[playerid], CctvEditorPitch[playerid], lx, ly, lz);

    CctvData[idx][cctvCamX] = CctvEditorPos[playerid][0];
    CctvData[idx][cctvCamY] = CctvEditorPos[playerid][1];
    CctvData[idx][cctvCamZ] = CctvEditorPos[playerid][2];
    CctvData[idx][cctvLookX] = lx;
    CctvData[idx][cctvLookY] = ly;
    CctvData[idx][cctvLookZ] = lz;
    CctvEditIndex[playerid] = idx;

    if(CctvData[idx][cctvID] > 0)
    {
        static query[512];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `cctv_cameras` SET `PosX` = %f, `PosY` = %f, `PosZ` = %f, `LookX` = %f, `LookY` = %f, `LookZ` = %f WHERE `ID` = %d",
            CctvData[idx][cctvCamX], CctvData[idx][cctvCamY], CctvData[idx][cctvCamZ],
            CctvData[idx][cctvLookX], CctvData[idx][cctvLookY], CctvData[idx][cctvLookZ],
            CctvData[idx][cctvID]);
        mysql_pquery(g_SQL, query);

        ShowTDN(playerid, NOTIFICATION_SUCCESS, "POV kamera disimpan ke database.");
    }
    else
    {
        ShowTDN(playerid, NOTIFICATION_INFO, "Kamera bawaan: POV hanya berlaku sampai restart (tidak tersimpan di DB).");
    }

    static message[160];
    format(message, sizeof(message), "mengubah POV kamera CCTV '%s' (Z %.2f).", CctvData[idx][cctvName], CctvData[idx][cctvCamZ]);
    Cctv_Log(playerid, "cctv_edit", CctvData[idx][cctvName], message);

    Cctv_EndEditor(playerid, false);
    Cctv_ShowEdit(playerid);
    Cctv_RefreshAll();
    return 1;
}

Cctv_EditorKey(playerid, newkeys)
{
    if(!CctvEditing[playerid]) return 0;

    if(AccountData[playerid][pAdmin] < 5)
    {
        Cctv_EndEditor(playerid, false);
        return 0;
    }

    new bool:changed = false;

    if(newkeys & KEY_ANALOG_LEFT)  { CctvEditorYaw[playerid] -= CCTV_EDIT_STEP_YAW;   changed = true; }
    if(newkeys & KEY_ANALOG_RIGHT) { CctvEditorYaw[playerid] += CCTV_EDIT_STEP_YAW;   changed = true; }
    if(newkeys & KEY_ANALOG_UP)    { CctvEditorPitch[playerid] += CCTV_EDIT_STEP_PITCH; changed = true; }
    if(newkeys & KEY_ANALOG_DOWN)  { CctvEditorPitch[playerid] -= CCTV_EDIT_STEP_PITCH; changed = true; }
    if(newkeys & KEY_JUMP)         { CctvEditorPos[playerid][2] += CCTV_EDIT_STEP_HEIGHT; changed = true; }
    if(newkeys & KEY_CROUCH)       { CctvEditorPos[playerid][2] -= CCTV_EDIT_STEP_HEIGHT; changed = true; }

    if(CctvEditorYaw[playerid] > 180.0) CctvEditorYaw[playerid] -= 360.0;
    if(CctvEditorYaw[playerid] < -180.0) CctvEditorYaw[playerid] += 360.0;
    if(CctvEditorPitch[playerid] > 89.0) CctvEditorPitch[playerid] = 89.0;
    if(CctvEditorPitch[playerid] < -89.0) CctvEditorPitch[playerid] = -89.0;

    if(newkeys & KEY_SECONDARY_ATTACK) return Cctv_SaveEditor(playerid);
    if(newkeys & KEY_NO) return Cctv_EndEditor(playerid, true);

    if(changed)
    {
        Cctv_EditorApply(playerid);
        Cctv_EditorHUD(playerid);
    }
    return 1;
}

YCMD:cctvmanage(playerid, params[], help)
{
    #pragma unused params, help

    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);
    if(AccountData[playerid][pAdminDuty] == false) return PermissionErrorDuty(playerid);

    Cctv_ShowManager(playerid);
    return 1;
}

Dialog:CctvManage(playerid, response, listitem, inputtext[])
{
    #pragma unused inputtext

    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);
    if(!response) return 1;

    if(listitem == 0)
    {
        if(CctvCount >= MAX_CCTV_CAMERAS)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Slot kamera CCTV sudah penuh!");

        Dialog_Show(playerid, "CctvAddName", DIALOG_STYLE_INPUT, ""HopePride"CCTV "WHITE"- Tambah Kamera",
            "Masukkan nama kamera.\n\nBerdiri di titik tempat kamera dipasang dan hadapkan badan ke arah yang ingin direkam, lalu simpan.", "Tambah", "Batal");
        return 1;
    }

    new idx = listitem - 1;
    if(idx < 0 || idx >= CctvCount) return 1;

    CctvEditIndex[playerid] = idx;
    Cctv_ShowEdit(playerid);
    return 1;
}

Dialog:CctvAddName(playerid, response, listitem, inputtext[])
{
    #pragma unused listitem

    if(!response)
    {
        Cctv_ShowManager(playerid);
        return 1;
    }

    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    if(isnull(inputtext))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Nama kamera tidak boleh kosong.");
        Cctv_ShowManager(playerid);
        return 1;
    }

    if(CctvCount >= MAX_CCTV_CAMERAS)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Slot kamera CCTV sudah penuh!");

    strcopy(CctvPendingName[playerid], inputtext, CCTV_NAME_SIZE);
    Cctv_CaptureView(playerid, CctvPendingCam[playerid], CctvPendingInterior[playerid], CctvPendingWorld[playerid]);

    static string[512];
    mysql_format(g_SQL, string, sizeof(string), "INSERT INTO `cctv_cameras` (`Name`, `PosX`, `PosY`, `PosZ`, `LookX`, `LookY`, `LookZ`, `Interior`, `World`) VALUES ('%e', %f, %f, %f, %f, %f, %f, %d, %d)",
        CctvPendingName[playerid],
        CctvPendingCam[playerid][0], CctvPendingCam[playerid][1], CctvPendingCam[playerid][2],
        CctvPendingCam[playerid][3], CctvPendingCam[playerid][4], CctvPendingCam[playerid][5],
        CctvPendingInterior[playerid], CctvPendingWorld[playerid]);
    mysql_pquery(g_SQL, string, "Cctv_OnCameraAdded", "i", playerid);
    return 1;
}

forward Cctv_OnCameraAdded(playerid);
public Cctv_OnCameraAdded(playerid)
{
    if(!IsPlayerConnected(playerid)) return 1;

    new newid = cache_insert_id();
    if(newid <= 0)
    {
        static err[128];
        mysql_error(err, sizeof(err), g_SQL);
        printf("[CCTV] Insert kamera baru gagal: %s", err);

        ShowTDN(playerid, NOTIFICATION_ERROR, "Gagal menyimpan kamera. Cek tabel `cctv_cameras` di database.");
        Cctv_ShowManager(playerid);
        return 1;
    }

    if(CctvCount >= MAX_CCTV_CAMERAS) return 1;

    new idx = CctvCount;
    CctvData[idx][cctvID] = newid;
    format(CctvData[idx][cctvName], CCTV_NAME_SIZE, "%s", CctvPendingName[playerid]);
    CctvData[idx][cctvCamX] = CctvPendingCam[playerid][0];
    CctvData[idx][cctvCamY] = CctvPendingCam[playerid][1];
    CctvData[idx][cctvCamZ] = CctvPendingCam[playerid][2];
    CctvData[idx][cctvLookX] = CctvPendingCam[playerid][3];
    CctvData[idx][cctvLookY] = CctvPendingCam[playerid][4];
    CctvData[idx][cctvLookZ] = CctvPendingCam[playerid][5];
    CctvData[idx][cctvInterior] = CctvPendingInterior[playerid];
    CctvData[idx][cctvWorld] = CctvPendingWorld[playerid];
    CctvCount++;

    new message[128];
    format(message, sizeof(message), "menambahkan kamera CCTV '%s'.", CctvPendingName[playerid]);
    Cctv_Log(playerid, "cctv_add", CctvPendingName[playerid], message);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Kamera CCTV berhasil ditambahkan.");
    Cctv_ShowManager(playerid);
    return 1;
}

Dialog:CctvEdit(playerid, response, listitem, inputtext[])
{
    #pragma unused inputtext

    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);
    if(!response) return 1;

    new idx = CctvEditIndex[playerid];
    if(idx < 0 || idx >= CctvCount) return Cctv_ShowManager(playerid);

    switch(listitem)
    {
        case 0: // ubah nama
        {
            if(CctvData[idx][cctvID] <= 0)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamera bawaan tidak tersimpan di database. Tambahkan kamera baru untuk mengeditnya.");

            Dialog_Show(playerid, "CctvRename", DIALOG_STYLE_INPUT, ""HopePride"CCTV "WHITE"- Ubah Nama",
                "Masukkan nama baru untuk kamera ini:", "Simpan", "Batal");
        }
        case 1: // atur POV kamera (tinggi & arah)
        {
            Cctv_StartEditor(playerid, idx);
        }
        case 2: // pindahkan ke posisi & arah admin sekarang
        {
            if(CctvData[idx][cctvID] <= 0)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamera bawaan tidak tersimpan di database. Tambahkan kamera baru untuk mengeditnya.");

            Cctv_MoveToView(playerid, idx);
        }
        case 3: // teleport ke kamera
        {
            if(InCctv[playerid])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Keluar dulu dari mode CCTV!");

            SetPlayerInterior(playerid, CctvData[idx][cctvInterior]);
            SetPlayerVirtualWorld(playerid, CctvData[idx][cctvWorld]);
            SetPlayerPos(playerid, CctvData[idx][cctvCamX], CctvData[idx][cctvCamY], CctvData[idx][cctvCamZ]);
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda teleport ke kamera CCTV tersebut.");
        }
        case 4: // hapus
        {
            if(CctvData[idx][cctvID] <= 0)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamera bawaan tidak tersimpan di database.");

            CctvPendingID[playerid] = CctvData[idx][cctvID];
            Dialog_Show(playerid, "CctvDeleteConfirm", DIALOG_STYLE_MSGBOX, ""HopePride"CCTV "WHITE"- Hapus Kamera",
                "Hapus kamera ini dari database? Tindakan ini tidak dapat dibatalkan.", "Hapus", "Batal");
        }
        default:
        {
            Cctv_ShowManager(playerid);
        }
    }
    return 1;
}

Dialog:CctvRename(playerid, response, listitem, inputtext[])
{
    #pragma unused listitem

    if(!response)
    {
        Cctv_ShowEdit(playerid);
        return 1;
    }

    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    if(isnull(inputtext))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Nama kamera tidak boleh kosong.");
        Cctv_ShowEdit(playerid);
        return 1;
    }

    new idx = CctvEditIndex[playerid];
    if(idx < 0 || idx >= CctvCount) return Cctv_ShowManager(playerid);

    strcopy(CctvPendingName[playerid], inputtext, CCTV_NAME_SIZE);
    CctvPendingID[playerid] = CctvData[idx][cctvID];

    static string[256];
    mysql_format(g_SQL, string, sizeof(string), "UPDATE `cctv_cameras` SET `Name` = '%e' WHERE `ID` = %d", CctvPendingName[playerid], CctvPendingID[playerid]);
    mysql_pquery(g_SQL, string, "Cctv_OnCameraRenamed", "i", playerid);
    return 1;
}

forward Cctv_OnCameraRenamed(playerid);
public Cctv_OnCameraRenamed(playerid)
{
    if(!IsPlayerConnected(playerid)) return 1;

    new idx = Cctv_FindCamera(CctvPendingID[playerid]);
    if(idx < 0)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Kamera tidak ditemukan, muat ulang daftar.");
        Cctv_ShowManager(playerid);
        return 1;
    }

    format(CctvData[idx][cctvName], CCTV_NAME_SIZE, "%s", CctvPendingName[playerid]);
    CctvEditIndex[playerid] = idx;

    new message[128];
    format(message, sizeof(message), "mengubah nama kamera CCTV menjadi '%s'.", CctvPendingName[playerid]);
    Cctv_Log(playerid, "cctv_edit", CctvPendingName[playerid], message);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Nama kamera berhasil diubah.");
    Cctv_ShowEdit(playerid);
    return 1;
}

forward Cctv_OnCameraMoved(playerid);
public Cctv_OnCameraMoved(playerid)
{
    if(!IsPlayerConnected(playerid)) return 1;

    new idx = Cctv_FindCamera(CctvPendingID[playerid]);
    if(idx < 0)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Kamera tidak ditemukan, muat ulang daftar.");
        Cctv_ShowManager(playerid);
        return 1;
    }

    CctvData[idx][cctvCamX] = CctvPendingCam[playerid][0];
    CctvData[idx][cctvCamY] = CctvPendingCam[playerid][1];
    CctvData[idx][cctvCamZ] = CctvPendingCam[playerid][2];
    CctvData[idx][cctvLookX] = CctvPendingCam[playerid][3];
    CctvData[idx][cctvLookY] = CctvPendingCam[playerid][4];
    CctvData[idx][cctvLookZ] = CctvPendingCam[playerid][5];
    CctvData[idx][cctvInterior] = CctvPendingInterior[playerid];
    CctvData[idx][cctvWorld] = CctvPendingWorld[playerid];
    CctvEditIndex[playerid] = idx;

    new message[128];
    format(message, sizeof(message), "memindahkan kamera CCTV '%s' ke posisi & arah saat ini.", CctvData[idx][cctvName]);
    Cctv_Log(playerid, "cctv_edit", CctvData[idx][cctvName], message);

    Cctv_RefreshAll();

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Posisi kamera berhasil diperbarui.");
    Cctv_ShowEdit(playerid);
    return 1;
}

Dialog:CctvDeleteConfirm(playerid, response, listitem, inputtext[])
{
    #pragma unused listitem, inputtext

    if(!response)
    {
        Cctv_ShowEdit(playerid);
        return 1;
    }

    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    if(CctvPendingID[playerid] <= 0)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamera tidak valid.");

    static string[128];
    mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `cctv_cameras` WHERE `ID` = %d", CctvPendingID[playerid]);
    mysql_pquery(g_SQL, string, "Cctv_OnCameraDeleted", "i", playerid);
    return 1;
}

forward Cctv_OnCameraDeleted(playerid);
public Cctv_OnCameraDeleted(playerid)
{
    if(!IsPlayerConnected(playerid)) return 1;

    new idx = Cctv_FindCamera(CctvPendingID[playerid]);
    if(idx < 0) return 1;

    new name[CCTV_NAME_SIZE];
    format(name, sizeof(name), "%s", CctvData[idx][cctvName]);

    for(new i = idx; i < CctvCount - 1; i++)
    {
        CctvData[i][cctvID] = CctvData[i + 1][cctvID];
        format(CctvData[i][cctvName], CCTV_NAME_SIZE, "%s", CctvData[i + 1][cctvName]);
        CctvData[i][cctvCamX] = CctvData[i + 1][cctvCamX];
        CctvData[i][cctvCamY] = CctvData[i + 1][cctvCamY];
        CctvData[i][cctvCamZ] = CctvData[i + 1][cctvCamZ];
        CctvData[i][cctvLookX] = CctvData[i + 1][cctvLookX];
        CctvData[i][cctvLookY] = CctvData[i + 1][cctvLookY];
        CctvData[i][cctvLookZ] = CctvData[i + 1][cctvLookZ];
        CctvData[i][cctvInterior] = CctvData[i + 1][cctvInterior];
        CctvData[i][cctvWorld] = CctvData[i + 1][cctvWorld];
    }
    CctvCount--;

    if(IsPlayerConnected(playerid))
    {
        new message[128];
        format(message, sizeof(message), "menghapus kamera CCTV '%s'.", name);
        Cctv_Log(playerid, "cctv_remove", name, message);

        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Kamera CCTV berhasil dihapus.");
        Cctv_ShowManager(playerid);
    }

    Cctv_RefreshAll();
    return 1;
}
