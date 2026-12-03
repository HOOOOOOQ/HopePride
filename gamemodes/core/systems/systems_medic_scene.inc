/* ------------------------------------------------------------------ */
/* MEDIC SCENE                                                         */
/* - dokter lokal  : NPC menolong korban saat /dokterlokal             */
/* - evakuasi      : NPC memasukkan korban ke ambulans lalu ke RS      */
/* ------------------------------------------------------------------ */

#include <YSI_Coding\y_hooks>

#define MS_LOCAL_SKIN          276
#define MS_PARAMEDIC_SKIN      274
#define MS_AMBULANCE_MODEL     416
#define MS_DRIVE_STEP          4.0
#define MS_STAGE_CARRY         3
#define MS_STAGE_LOADED        4
#define MS_STAGE_DRIVE_FIRST   5
#define MS_STAGE_DRIVE_LAST    20
#define MS_STAGE_ARRIVE        21

enum e_MedSceneData
{
    bool:MSLocalBusy,
    bool:MSHospitalBusy,
    STREAMER_TAG_ACTOR:MSActor,
    MSVehicle,
    MSStage
};

new gMedicScene[MAX_PLAYERS][e_MedSceneData];

forward MedScene_HospitalTick(playerid);

MedScene_Reset(playerid)
{
    gMedicScene[playerid][MSLocalBusy] = false;
    gMedicScene[playerid][MSHospitalBusy] = false;
    gMedicScene[playerid][MSActor] = STREAMER_TAG_ACTOR: INVALID_STREAMER_ID;
    gMedicScene[playerid][MSVehicle] = INVALID_VEHICLE_ID;
    gMedicScene[playerid][MSStage] = 0;
    return 1;
}

MedScene_IsBusy(playerid)
{
    return gMedicScene[playerid][MSHospitalBusy];
}

/* ------------------------------------------------------------------ */
/* dokter lokal                                                        */
/* ------------------------------------------------------------------ */

MedScene_LocalStart(playerid)
{
    MedScene_LocalStop(playerid);

    if(IsPlayerInAnyVehicle(playerid)) return 1;

    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);

    new Float:ax = x + floatcos(a, degrees) * 1.40;
    new Float:ay = y - floatsin(a, degrees) * 1.40;

    gMedicScene[playerid][MSActor] = CreateDynamicActor(MS_LOCAL_SKIN, ax, ay, z, a - 90.0, true, 100.0,
        GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), playerid, 50.0, -1, 0);

    if(gMedicScene[playerid][MSActor] == STREAMER_TAG_ACTOR: INVALID_STREAMER_ID) return 1;

    ApplyDynamicActorAnimation(gMedicScene[playerid][MSActor], "MEDIC", "CPR", 4.1, 1, 0, 0, 0, 0);
    gMedicScene[playerid][MSLocalBusy] = true;
    return 1;
}

MedScene_LocalStop(playerid)
{
    if(gMedicScene[playerid][MSActor] != STREAMER_TAG_ACTOR: INVALID_STREAMER_ID)
    {
        DestroyDynamicActor(gMedicScene[playerid][MSActor]);
    }

    gMedicScene[playerid][MSActor] = STREAMER_TAG_ACTOR: INVALID_STREAMER_ID;
    gMedicScene[playerid][MSLocalBusy] = false;
    return 1;
}

/* ------------------------------------------------------------------ */
/* evakuasi ambulans ke rumah sakit                                    */
/* ------------------------------------------------------------------ */

MedScene_HospitalStart(playerid)
{
    if(gMedicScene[playerid][MSHospitalBusy]) return 1;

    if(!IsPlayerConnected(playerid))
        return 1;

    /* interior tidak cocok untuk scene kendaraan */
    if(GetPlayerInterior(playerid) != 0)
    {
        AssignPlayerComma(playerid);
        return 1;
    }

    MedScene_HospitalAbort(playerid);

    if(AccountData[playerid][pDuringUseLocalMedic] || pMedisLokalTimer[playerid])
    {
        AccountData[playerid][pDuringUseLocalMedic] = false;
        AccountData[playerid][pActivityTime] = 0;
        pMedisLokalTimer[playerid] = false;
        HideProgressBar(playerid);
    }

    if(IsPlayerInAnyVehicle(playerid)) RemovePlayerFromVehicle(playerid);

    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);

    new Float:cx = x + floatcos(a, degrees) * 5.0;
    new Float:cy = y - floatsin(a, degrees) * 5.0;

    gMedicScene[playerid][MSVehicle] = CreateVehicle(MS_AMBULANCE_MODEL, cx, cy, z + 1.0, a, 1, 3, -1, true);

    new veh = gMedicScene[playerid][MSVehicle];

    /* kendaraan scene ikut terdaftar di iterator Vehicle (hook YSI),
       jadi VehicleCore wajib valid supaya AntiCheatCheck tidak memaksa health ke 0 */
    VehicleCore[veh][vCoreHealth] = 1000.0;
    VehicleCore[veh][vMaxHealth] = 1000.0;
    VehicleCore[veh][vCoreFuel] = 100;
    VehicleCore[veh][vIsDeath] = false;
    VehicleCore[veh][vCoreLocked] = false;

    SetVehicleVirtualWorld(veh, GetPlayerVirtualWorld(playerid));
    SetVehicleParamsEx(veh, 0, 0, 0, 0, 0, 0, 0);
    SetValidVehicleHealth(veh, 1000.0);

    new Float:px = x - floatcos(a, degrees) * 1.30;
    new Float:py = y + floatsin(a, degrees) * 1.30;

    gMedicScene[playerid][MSActor] = CreateDynamicActor(MS_PARAMEDIC_SKIN, px, py, z, a - 90.0, true, 100.0,
        GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), playerid, 50.0, -1, 0);

    if(gMedicScene[playerid][MSActor] != STREAMER_TAG_ACTOR: INVALID_STREAMER_ID)
    {
        ApplyDynamicActorAnimation(gMedicScene[playerid][MSActor], "MEDIC", "CPR", 4.1, 1, 0, 0, 0, 0);
    }

    TogglePlayerControllable(playerid, false);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    SetCameraBehindPlayer(playerid);
    HideKnockTD(playerid);

    /* penalti koma diterapkan sekarang supaya disconnect tidak bisa dipakai kabur */
    ResetPlayerMoneyEx(playerid);
    Inventory_Clear(playerid);
    ResetPlayerWeaponsEx(playerid);

    gMedicScene[playerid][MSStage] = 1;
    gMedicScene[playerid][MSHospitalBusy] = true;

    /* koma sudah dikunci supaya reconnect tetap dihitung koma */
    AccountData[playerid][pComma] = true;

    SendClientMessage(playerid, Y_SERVER, "* Tim paramedis lokal tiba dan mulai mengevakuasi anda...");
    SetTimerEx("MedScene_HospitalTick", 500, false, "i", playerid);
    return 1;
}

MedScene_HospitalAbort(playerid)
{
    if(gMedicScene[playerid][MSVehicle] != INVALID_VEHICLE_ID)
    {
        DestroyVehicle(gMedicScene[playerid][MSVehicle]);
    }

    if(gMedicScene[playerid][MSActor] != STREAMER_TAG_ACTOR: INVALID_STREAMER_ID)
    {
        DestroyDynamicActor(gMedicScene[playerid][MSActor]);
    }

    gMedicScene[playerid][MSVehicle] = INVALID_VEHICLE_ID;
    gMedicScene[playerid][MSActor] = STREAMER_TAG_ACTOR: INVALID_STREAMER_ID;
    gMedicScene[playerid][MSStage] = 0;
    gMedicScene[playerid][MSHospitalBusy] = false;
    return 1;
}

MedScene_KeepAlive(veh)
{
    new Float:health;
    GetVehicleHealth(veh, health);

    /* paksa core tetap valid setiap saat, jaga-jaga kalau ada sistem lain yang menimpanya */
    if(VehicleCore[veh][vMaxHealth] < 1000.0)
        VehicleCore[veh][vMaxHealth] = 1000.0;

    if(health < 995.0)
    {
        RepairVehicle(veh);
        SetValidVehicleHealth(veh, 1000.0);
    }
    return 1;
}

MedScene_DriveStep(playerid)
{
    new veh = gMedicScene[playerid][MSVehicle];
    if(veh == INVALID_VEHICLE_ID) return 0;

    /* scene ini tidak boleh meledak walaupun menabrak objek saat teleport */
    MedScene_KeepAlive(veh);

    new Float:x, Float:y, Float:z, Float:a;
    GetVehiclePos(veh, x, y, z);
    GetVehicleZAngle(veh, a);

    x += floatsin(a, degrees) * MS_DRIVE_STEP;
    y += floatcos(a, degrees) * MS_DRIVE_STEP;

    SetVehiclePos(veh, x, y, z);
    SetVehicleZAngle(veh, a);
    return 1;
}

MedScene_HospitalFinish(playerid)
{
    new veh = gMedicScene[playerid][MSVehicle];

    if(veh != INVALID_VEHICLE_ID)
    {
        if(IsPlayerInVehicle(playerid, veh))
        {
            TogglePlayerControllable(playerid, true);
            RemovePlayerFromVehicle(playerid);
        }

        DestroyVehicle(veh);
        gMedicScene[playerid][MSVehicle] = INVALID_VEHICLE_ID;
    }

    if(gMedicScene[playerid][MSActor] != STREAMER_TAG_ACTOR: INVALID_STREAMER_ID)
    {
        DestroyDynamicActor(gMedicScene[playerid][MSActor]);
    }

    gMedicScene[playerid][MSActor] = STREAMER_TAG_ACTOR: INVALID_STREAMER_ID;
    gMedicScene[playerid][MSStage] = 0;
    gMedicScene[playerid][MSHospitalBusy] = false;

    AssignPlayerComma(playerid);
    SendClientMessage(playerid, Y_SERVER, "* Anda tiba di rumah sakit dan langsung dibawa ke ruang ICU.");
    return 1;
}

public MedScene_HospitalTick(playerid)
{
    if(!IsPlayerConnected(playerid) || !gMedicScene[playerid][MSHospitalBusy])
    {
        MedScene_HospitalAbort(playerid);
        return 1;
    }

    gMedicScene[playerid][MSStage]++;

    if(gMedicScene[playerid][MSVehicle] != INVALID_VEHICLE_ID)
        MedScene_KeepAlive(gMedicScene[playerid][MSVehicle]);

    switch(gMedicScene[playerid][MSStage])
    {
        case MS_STAGE_CARRY:
        {
            new veh = gMedicScene[playerid][MSVehicle];

            if(veh != INVALID_VEHICLE_ID)
            {
                SetValidVehicleHealth(veh, 1000.0);

                /* ambulans hanya punya kursi 0 & 1 */
                TogglePlayerControllable(playerid, true);
                PutPlayerInVehicle(playerid, veh, 1);
                TogglePlayerControllable(playerid, false);

                SetCameraBehindPlayer(playerid);
                SetVehicleParamsEx(veh, 1, 0, 0, 0, 0, 0, 0);

                new Float:vx, Float:vy, Float:vz, Float:va;
                GetVehiclePos(veh, vx, vy, vz);
                GetVehicleZAngle(veh, va);

                if(gMedicScene[playerid][MSActor] != STREAMER_TAG_ACTOR: INVALID_STREAMER_ID)
                {
                    SetDynamicActorPos(gMedicScene[playerid][MSActor],
                        vx - floatcos(va, degrees) * 2.6,
                        vy + floatsin(va, degrees) * 2.6,
                        vz);
                }
            }

            SendClientMessage(playerid, Y_SERVER, "* Paramedis mengangkat anda dan membaringkan anda di ambulans.");
        }
        case MS_STAGE_LOADED:
        {
            new veh = gMedicScene[playerid][MSVehicle];

            if(veh != INVALID_VEHICLE_ID && !IsPlayerInVehicle(playerid, veh))
            {
                TogglePlayerControllable(playerid, true);
                PutPlayerInVehicle(playerid, veh, 1);

                if(!IsPlayerInVehicle(playerid, veh)) PutPlayerInVehicle(playerid, veh, 0);

                TogglePlayerControllable(playerid, false);
                SetCameraBehindPlayer(playerid);
            }

            if(veh == INVALID_VEHICLE_ID || !IsPlayerInVehicle(playerid, veh))
            {
                /* gagal masuk mobil, langsung antar ke ICU supaya alur tidak macet */
                MedScene_HospitalFinish(playerid);
                return 1;
            }

            if(gMedicScene[playerid][MSActor] != STREAMER_TAG_ACTOR: INVALID_STREAMER_ID)
            {
                DestroyDynamicActor(gMedicScene[playerid][MSActor]);
                gMedicScene[playerid][MSActor] = STREAMER_TAG_ACTOR: INVALID_STREAMER_ID;
            }

            SendClientMessage(playerid, Y_SERVER, "* Pintu ambulans ditutup, mesin dinyalakan.");
        }
        case MS_STAGE_DRIVE_FIRST:
        {
            SendClientMessage(playerid, Y_SERVER, "* Ambulans melaju menuju rumah sakit kota...");
            MedScene_DriveStep(playerid);
        }
        case MS_STAGE_DRIVE_FIRST + 1 .. MS_STAGE_DRIVE_LAST:
        {
            MedScene_DriveStep(playerid);
        }
        case MS_STAGE_ARRIVE:
        {
            MedScene_HospitalFinish(playerid);
            return 1;
        }
    }

    SetTimerEx("MedScene_HospitalTick", 500, false, "i", playerid);
    return 1;
}

/* ------------------------------------------------------------------ */
/* hooks                                                               */
/* ------------------------------------------------------------------ */

hook OnGameModeInit()
{
    for(new i; i < MAX_PLAYERS; i++) MedScene_Reset(i);
    return 1;
}

hook OnPlayerConnect(playerid)
{
    MedScene_Reset(playerid);
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    MedScene_LocalStop(playerid);
    MedScene_HospitalAbort(playerid);
    return 1;
}

hook OnPlayerUpdate(playerid)
{
    if(!gMedicScene[playerid][MSHospitalBusy]) return 1;

    new veh = gMedicScene[playerid][MSVehicle];
    if(veh != INVALID_VEHICLE_ID) MedScene_KeepAlive(veh);

    return 1;
}

hook OnPlayerDeath(playerid, killerid, reason)
{
    MedScene_LocalStop(playerid);
    return 1;
}

hook OnVehicleDeath(vehicleid, killerid)
{
    for(new i; i < MAX_PLAYERS; i++)
    {
        if(gMedicScene[i][MSVehicle] != vehicleid) continue;

        gMedicScene[i][MSVehicle] = INVALID_VEHICLE_ID;

        if(gMedicScene[i][MSHospitalBusy]) MedScene_HospitalFinish(i);

        /* jangan biarkan OnVehicleDeath utama memproses kendaraan scene */
        return 0;
    }

    return 1;
}
