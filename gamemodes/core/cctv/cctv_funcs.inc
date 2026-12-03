#include <YSI_Coding\y_hooks>

new bool:InCctv[MAX_PLAYERS];
new CctvIndex[MAX_PLAYERS];
new Float:CctvPitch[MAX_PLAYERS];
new Float:CctvYaw[MAX_PLAYERS];
new bool:CctvEditing[MAX_PLAYERS];

forward Cctv_EditorKey(playerid, newkeys);

#define MAX_CCTV_CAMERAS    64
#define CCTV_NAME_SIZE      48
#define CCTV_DEFAULT_INTERIOR   10
#define CCTV_DEFAULT_WORLD      55

#define CCTV_PITCH_MIN  -30.0
#define CCTV_PITCH_MAX   30.0
#define CCTV_PITCH_STEP  0.1

enum e_cctv_camera
{
    cctvID,
    cctvName[CCTV_NAME_SIZE],
    Float:cctvCamX,
    Float:cctvCamY,
    Float:cctvCamZ,
    Float:cctvLookX,
    Float:cctvLookY,
    Float:cctvLookZ,
    cctvInterior,
    cctvWorld
};

new CctvData[MAX_CCTV_CAMERAS][e_cctv_camera];
new CctvCount = 0;

static const Float:CctvDefaultPos[][6] = {
    {1869.9292,120.2705,1338.9314,  1869.1766,119.7769,1338.9314},  // 0 - Lobby & Waiting Area
    {1847.8584,112.1861,1337.9949,  1847.4385,112.6147,1337.9949},  // 1 - Reception & Front Desk
    {1838.6208,119.7753,1338.6949,  1838.2014,119.4042,1338.6949},  // 2 - Officer Work Room
    {1829.5806,93.0036,1338.6949,  1829.9640,93.1748,1338.6949},  // 3 - Chief of Police Room
    {1829.6134,110.3400,1338.6949,  1829.7290,110.2611,1338.6949},  // 4 - Rooftop Area
    {1869.8247,100.8624,1338.0049,  1869.3828,100.4565,1338.0049},  // 5 - Duty Locker Room
    {1840.3293,73.2141,1338.5549,  1840.4194,73.3212,1338.5549},  // 6 - Briefing Room
    {1869.3314,87.3247,1338.8350,  1869.1805,87.0889,1338.8350},  // 7 - Conference Room
    {1854.8046,109.4657,1337.7148,  1854.8009,109.0457,1337.7148},  // 8 - Evidence Inspect Area
    {1854.7388,71.6767,1338.4149,  1854.7635,70.9772,1338.4149},  // 9 - Arrest & Holding Area
    {1861.7753,71.4115,1338.4149,  1861.9523,71.1947,1338.4149},  // 10 - Interrogation Room
    {1840.8959,63.6053,1338.1903,  1841.1233,63.8009,1338.1903}   // 11 - Mugshot Photo Room
};

static const CctvDefaultName[][] = {
    "Lobby & Waiting Area",
    "Reception & Front Desk",
    "Officer Work Room",
    "Chief of Police Room",
    "Rooftop Area",
    "Duty Locker Room",
    "Briefing Room",
    "Conference Room",
    "Evidence Inspect Area",
    "Arrest & Holding Area",
    "Interrogation Room",
    "Mugshot Photo Room"
};

//------ store kamera dinamis ----------//
Cctv_FindCamera(cameraid)
{
    for(new i = 0; i < CctvCount; i++)
    {
        if(CctvData[i][cctvID] == cameraid)
            return i;
    }
    return -1;
}

Cctv_LoadDefaults()
{
    CctvCount = 0;
    for(new i = 0; i < sizeof(CctvDefaultName); i++)
    {
        CctvData[CctvCount][cctvID] = 0;
        format(CctvData[CctvCount][cctvName], CCTV_NAME_SIZE, "%s", CctvDefaultName[i]);
        CctvData[CctvCount][cctvCamX] = CctvDefaultPos[i][0];
        CctvData[CctvCount][cctvCamY] = CctvDefaultPos[i][1];
        CctvData[CctvCount][cctvCamZ] = CctvDefaultPos[i][2];
        CctvData[CctvCount][cctvLookX] = CctvDefaultPos[i][3];
        CctvData[CctvCount][cctvLookY] = CctvDefaultPos[i][4];
        CctvData[CctvCount][cctvLookZ] = CctvDefaultPos[i][5];
        CctvData[CctvCount][cctvInterior] = CCTV_DEFAULT_INTERIOR;
        CctvData[CctvCount][cctvWorld] = CCTV_DEFAULT_WORLD;
        CctvCount++;
    }
    return 1;
}

new const CctvCreateTableQuery[] = "CREATE TABLE IF NOT EXISTS `cctv_cameras` (`ID` int(11) NOT NULL AUTO_INCREMENT, `Name` varchar(48) NOT NULL DEFAULT 'Camera', `PosX` float NOT NULL DEFAULT 0, `PosY` float NOT NULL DEFAULT 0, `PosZ` float NOT NULL DEFAULT 0, `LookX` float NOT NULL DEFAULT 0, `LookY` float NOT NULL DEFAULT 0, `LookZ` float NOT NULL DEFAULT 0, `Interior` int(11) NOT NULL DEFAULT 0, `World` int(11) NOT NULL DEFAULT 0, PRIMARY KEY (`ID`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4";

static bool:CctvCreateTried = false;

Cctv_LoadFromDB()
{
    mysql_tquery(g_SQL, "SHOW TABLES LIKE 'cctv_cameras'", "Cctv_OnTableChecked", "");
    return 1;
}

forward Cctv_OnTableChecked();
public Cctv_OnTableChecked()
{
    if(cache_num_rows() <= 0)
    {
        // Belum pernah dicoba -> buat tabel otomatis supaya fitur add kamera langsung jalan
        if(!CctvCreateTried)
        {
            CctvCreateTried = true;
            printf("[CCTV] Tabel `cctv_cameras` belum ada, membuat otomatis...");
            mysql_tquery(g_SQL, CctvCreateTableQuery, "Cctv_OnTableCreated", "");
            return 1;
        }

        printf("[CCTV] Tabel `cctv_cameras` tidak tersedia, memakai %d kamera bawaan (in-memory).", sizeof(CctvDefaultName));
        return 1;
    }

    mysql_tquery(g_SQL, "SELECT `ID`, `Name`, `PosX`, `PosY`, `PosZ`, `LookX`, `LookY`, `LookZ`, `Interior`, `World` FROM `cctv_cameras` ORDER BY `ID` ASC", "Cctv_OnCamerasLoaded", "");
    return 1;
}

forward Cctv_OnTableCreated();
public Cctv_OnTableCreated()
{
    static query[3072], row[192], full[3584];

    query[0] = EOS;
    for(new i = 0; i < sizeof(CctvDefaultName); i++)
    {
        if(i > 0) strcat(query, ", ", sizeof(query));

        format(row, sizeof(row), "(%d, '%s', %f, %f, %f, %f, %f, %f, %d, %d)",
            i + 1, CctvDefaultName[i],
            CctvDefaultPos[i][0], CctvDefaultPos[i][1], CctvDefaultPos[i][2],
            CctvDefaultPos[i][3], CctvDefaultPos[i][4], CctvDefaultPos[i][5],
            CCTV_DEFAULT_INTERIOR, CCTV_DEFAULT_WORLD);
        strcat(query, row, sizeof(query));
    }

    mysql_format(g_SQL, full, sizeof(full), "INSERT IGNORE INTO `cctv_cameras` (`ID`, `Name`, `PosX`, `PosY`, `PosZ`, `LookX`, `LookY`, `LookZ`, `Interior`, `World`) VALUES %s", query);
    mysql_tquery(g_SQL, full, "Cctv_OnDefaultsSeeded", "");
    return 1;
}

forward Cctv_OnDefaultsSeeded();
public Cctv_OnDefaultsSeeded()
{
    if(mysql_errno(g_SQL) != 0)
    {
        static err[128];
        mysql_error(err, sizeof(err), g_SQL);
        printf("[CCTV] Gagal mengisi kamera bawaan ke database: %s (memakai data in-memory)", err);
        return 1;
    }

    printf("[CCTV] Tabel `cctv_cameras` dibuat dan diisi %d kamera bawaan.", sizeof(CctvDefaultName));
    Cctv_LoadFromDB();
    return 1;
}

forward Cctv_OnCamerasLoaded();
public Cctv_OnCamerasLoaded()
{
    new rows = cache_num_rows();
    if(rows <= 0)
    {
        // Tabel kosong -> jangan sampai daftar kamera hilang, pakai kamera bawaan
        printf("[CCTV] Tabel `cctv_cameras` kosong, memakai %d kamera bawaan.", sizeof(CctvDefaultName));
        Cctv_LoadDefaults();
        return 1;
    }

    CctvCount = 0;
    for(new i = 0; i < rows; i++)
    {
        if(CctvCount >= MAX_CCTV_CAMERAS) break;

        cache_get_value_name_int(i, "ID", CctvData[CctvCount][cctvID]);
        cache_get_value_name(i, "Name", CctvData[CctvCount][cctvName], CCTV_NAME_SIZE);
        cache_get_value_name_float(i, "PosX", CctvData[CctvCount][cctvCamX]);
        cache_get_value_name_float(i, "PosY", CctvData[CctvCount][cctvCamY]);
        cache_get_value_name_float(i, "PosZ", CctvData[CctvCount][cctvCamZ]);
        cache_get_value_name_float(i, "LookX", CctvData[CctvCount][cctvLookX]);
        cache_get_value_name_float(i, "LookY", CctvData[CctvCount][cctvLookY]);
        cache_get_value_name_float(i, "LookZ", CctvData[CctvCount][cctvLookZ]);
        cache_get_value_name_int(i, "Interior", CctvData[CctvCount][cctvInterior]);
        cache_get_value_name_int(i, "World", CctvData[CctvCount][cctvWorld]);

        CctvCount++;
    }

    printf("[CCTV] %d kamera dimuat dari database.", CctvCount);
    return 1;
}

//------ update zoom bar ----------//
static UpdateCctvPitchBar(playerid)
{
    new Float:percent = (CctvPitch[playerid] - CCTV_PITCH_MIN) / (CCTV_PITCH_MAX - CCTV_PITCH_MIN);
    new Float:barHeight = -(percent * 83.0);
    PlayerTextDrawTextSize(playerid, CctvNSRP[playerid][24], 2.0, barHeight);
    PlayerTextDrawShow(playerid, CctvNSRP[playerid][24]);
}
//------ konversi posisi kamera <-> sudut (yaw/pitch) ----------//
Cctv_GetAngles(Float:px, Float:py, Float:pz, Float:lx, Float:ly, Float:lz, &Float:yaw, &Float:pitch)
{
    new Float:dx = lx - px;
    new Float:dy = ly - py;
    new Float:dz = lz - pz;
    new Float:hDist = floatsqroot((dx * dx) + (dy * dy));

    yaw = atan2(dy, dx);
    pitch = atan2(dz, hDist);
    return 1;
}

Cctv_GetLookAt(Float:px, Float:py, Float:pz, Float:yaw, Float:pitch, &Float:lx, &Float:ly, &Float:lz)
{
    new Float:hDist = 20.0 * floatcos(pitch, degrees);

    lx = px + (hDist * floatcos(yaw, degrees));
    ly = py + (hDist * floatsin(yaw, degrees));
    lz = pz + (20.0 * floatsin(pitch, degrees));
    return 1;
}

static ApplyCctvCamera(playerid)
{
    new idx = CctvIndex[playerid];
    if(idx < 0 || idx >= CctvCount) idx = 0;
    CctvIndex[playerid] = idx;

    SetPlayerInterior(playerid, CctvData[idx][cctvInterior]);
    SetPlayerVirtualWorld(playerid, CctvData[idx][cctvWorld]);

    new Float:yaw, Float:pitch, Float:lx, Float:ly, Float:lz;
    Cctv_GetAngles(CctvData[idx][cctvCamX], CctvData[idx][cctvCamY], CctvData[idx][cctvCamZ],
        CctvData[idx][cctvLookX], CctvData[idx][cctvLookY], CctvData[idx][cctvLookZ], yaw, pitch);

    yaw += CctvYaw[playerid];
    pitch += CctvPitch[playerid];
    if(pitch > 89.0) pitch = 89.0;
    if(pitch < -89.0) pitch = -89.0;

    Cctv_GetLookAt(CctvData[idx][cctvCamX], CctvData[idx][cctvCamY], CctvData[idx][cctvCamZ], yaw, pitch, lx, ly, lz);

    SetPlayerCameraPos(playerid, CctvData[idx][cctvCamX], CctvData[idx][cctvCamY], CctvData[idx][cctvCamZ]);
    SetPlayerCameraLookAt(playerid, lx, ly, lz, CAMERA_CUT);
    return 1;
}

//------ update semua textdraw info ----------//
static UpdateCctvUI(playerid)
{
    new idx = CctvIndex[playerid];
    if(idx < 0 || idx >= CctvCount) idx = 0;
    CctvIndex[playerid] = idx;

    PlayerTextDrawSetString(playerid, CctvNSRP[playerid][18], CctvData[idx][cctvName]);

    new szCoord[64];
    format(szCoord, sizeof(szCoord), "X: %.2f Y: %.2f Z: %.2f", CctvData[idx][cctvCamX], CctvData[idx][cctvCamY], CctvData[idx][cctvCamZ]);
    PlayerTextDrawSetString(playerid, CctvNSRP[playerid][7], szCoord);

    UpdateCctvPitchBar(playerid);
    ApplyCctvCamera(playerid);
}

static Cctv_StepCamera(playerid, step)
{
    if(CctvCount <= 0) return 0;

    CctvIndex[playerid] = (CctvIndex[playerid] + step + CctvCount) % CctvCount;
    CctvPitch[playerid] = 0.0;
    CctvYaw[playerid] = 0.0;
    UpdateCctvUI(playerid);
    FadeIn(playerid);
    return 1;
}

static Cctv_StopViewing(playerid)
{
    ShowCctv(playerid, false);
    TogglePlayerSpectating(playerid, false);
    InCctv[playerid] = false;
    CctvIndex[playerid] = 0;
    CctvPitch[playerid] = 0.0;
    CctvYaw[playerid] = 0.0;
    TogglePlayerControllable(playerid, true);
    SetCameraBehindPlayer(playerid);
    SetTimerEx("CctvExit", 100, false, "i", playerid);
    return 1;
}

//------ dipanggil dari OnDynamicPlayerTextdrawClicked di main.pwn ----------//
Cctv_OnClickPlayerTD(playerid, PlayerText:playertextid)
{
    if(!InCctv[playerid])
        return 0;

    if(playertextid == CctvNSRP[playerid][38])
    {
        Cctv_StopViewing(playerid);
        return 1;
    }
    if(playertextid == CctvNSRP[playerid][14])
    {
        Cctv_StepCamera(playerid, -1);
        return 1;
    }
    if(playertextid == CctvNSRP[playerid][15])
    {
        Cctv_StepCamera(playerid, 1);
        return 1;
    }
    if(playertextid == CctvNSRP[playerid][21])
    {
        if(CctvPitch[playerid] < CCTV_PITCH_MAX)
        {
            CctvPitch[playerid] += CCTV_PITCH_STEP;
            if(CctvPitch[playerid] > CCTV_PITCH_MAX) CctvPitch[playerid] = CCTV_PITCH_MAX;
            ApplyCctvCamera(playerid);
        }
        return 1;
    }
    if(playertextid == CctvNSRP[playerid][22])
    {
        if(CctvPitch[playerid] > CCTV_PITCH_MIN)
        {
            CctvPitch[playerid] -= CCTV_PITCH_STEP;
            if(CctvPitch[playerid] < CCTV_PITCH_MIN) CctvPitch[playerid] = CCTV_PITCH_MIN;
            ApplyCctvCamera(playerid);
        }
        return 1;
    }
    if(playertextid == CctvNSRP[playerid][40])
    {
        CctvYaw[playerid] -= 2.0;
        if(CctvYaw[playerid] < -180.0) CctvYaw[playerid] += 360.0;
        ApplyCctvCamera(playerid);
        return 1;
    }
    if(playertextid == CctvNSRP[playerid][41])
    {
        CctvYaw[playerid] += 2.0;
        if(CctvYaw[playerid] > 180.0) CctvYaw[playerid] -= 360.0;
        ApplyCctvCamera(playerid);
        return 1;
    }
    return 1;
}

Cctv_RefreshAll()
{
    foreach(new pid : Player)
    {
        if(!InCctv[pid]) continue;

        if(CctvCount <= 0)
        {
            Cctv_StopViewing(pid);
            ShowTDN(pid, NOTIFICATION_ERROR, "Kamera CCTV sedang tidak tersedia.");
            continue;
        }

        if(CctvIndex[pid] >= CctvCount)
            CctvIndex[pid] = CctvCount - 1;

        CctvPitch[pid] = 0.0;
        CctvYaw[pid] = 0.0;
        UpdateCctvUI(pid);
    }
    return 1;
}

forward CctvInit(playerid);
public CctvInit(playerid)
{
    if(!IsPlayerConnected(playerid)) return 1;
    if(!InCctv[playerid]) return 1;
    UpdateCctvUI(playerid);
    return 1;
}

hook OnGameModeInit()
{
    Cctv_LoadDefaults();
    CreateDynamic3DTextLabel("Press "RED"[Y] "WHITE"akses Cctv", Y_WHITE, 1848.6569, 112.2898, 1335.5945, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 55, 10, -1, 2.5, -1, 0);
    return 1;
}

hook OnPlayerConnect(playerid)
{
    InCctv[playerid] = false;
    CctvEditing[playerid] = false;
    CctvIndex[playerid] = 0;
    CreateCctvTD(playerid);
    CctvPitch[playerid] = 0.0;
    CctvYaw[playerid] = 0.0;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    if(InCctv[playerid])
    {
        TogglePlayerControllable(playerid, true);
        SetCameraBehindPlayer(playerid);
        InCctv[playerid] = false;
    }
    CctvEditing[playerid] = false;
    CctvIndex[playerid] = 0;
    CctvPitch[playerid] = 0.0;
    CctvYaw[playerid] = 0.0;
    return 1;
}

hook OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    // Mode atur POV kamera (admin) memakai key sendiri
    if(CctvEditing[playerid])
    {
        Cctv_EditorKey(playerid, newkeys);
        return 1;
    }

    if((newkeys & KEY_YES) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(IsPlayerInRangeOfPoint(playerid, 3.0, 1848.6569, 112.2898, 1335.5945))
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari kepolisian!");

            if(!AccountData[playerid][pOnDuty])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belom onduty kepolisian!");

            if(InCctv[playerid])
                return 1;

            if(CctvCount <= 0)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Belum ada kamera CCTV terdaftar!");

            InCctv[playerid] = true;
            CctvIndex[playerid] = 0;
            CctvPitch[playerid] = 0.0;
            CctvYaw[playerid] = 0.0;

            TogglePlayerControllable(playerid, false);
            TogglePlayerSpectating(playerid, true);
            ShowCctv(playerid, true);
            SetTimerEx("CctvInit", 300, false, "i", playerid);
        }
    }
    return 1;
}

forward CctvExit(playerid);
public CctvExit(playerid)
{
    if(!IsPlayerConnected(playerid)) return 1;
    SetPlayerInterior(playerid, CCTV_DEFAULT_INTERIOR);
    SetPlayerVirtualWorld(playerid, CCTV_DEFAULT_WORLD);
    SetPlayerPos(playerid, 1848.6569, 112.2898, 1335.5945);
    return 1;
}
