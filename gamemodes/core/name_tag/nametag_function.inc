#include <YSI_Coding\y_hooks>

#define NT_DISTANCE (25.0)
#define NT_HEIGHT (0.55)
#define NT_DOT "\149"

new STREAMER_TAG_3D_TEXT_LABEL: NameTag[MAX_PLAYERS][MAX_PLAYERS];
new STREAMER_TAG_3D_TEXT_LABEL: AdminNameTag[MAX_PLAYERS][MAX_PLAYERS];
new STREAMER_TAG_3D_TEXT_LABEL: cNametag[MAX_PLAYERS];

forward CustomNametag_Update();

hook OnPlayerConnect(playerid)
{
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsValidDynamic3DTextLabel(NameTag[playerid][i]))
        {
            DestroyDynamic3DTextLabel(NameTag[playerid][i]);
            NameTag[playerid][i] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
        }

        if (IsValidDynamic3DTextLabel(AdminNameTag[playerid][i]))
        {
            DestroyDynamic3DTextLabel(AdminNameTag[playerid][i]);
            AdminNameTag[playerid][i] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
        }
    }

    cNametag[playerid] = CreateDynamic3DTextLabel("Loading nametag...", 0xFFFFFFFF, 0.0, 0.0, NT_HEIGHT, NT_DISTANCE, playerid, INVALID_VEHICLE_ID, 1, -1, -1, -1, NT_DISTANCE, -1, 0);
    return 1;
}

// Custom nametag (gaya Stateside/Lunar), update tiap 500 ms.
CustomNametag_Init()
{
    SetTimer("CustomNametag_Update", 500, true);
    return 1;
}

NT_FillDots(Float:value, const darkcol[], out[], size)
{
    new filled = floatround(value / 10.0);
    if(filled < 0) filled = 0;
    if(filled > 10) filled = 10;

    out[0] = EOS;
    for(new i; i < 10; i++)
    {
        if(i == filled) strcat(out, darkcol, size);
        strcat(out, NT_DOT, size);
    }
    return 1;
}

public CustomNametag_Update()
{
    static nametag[192], pname[MAX_PLAYER_NAME], dotsHP[128], dotsAR[128];

    foreach(new i : Player)
    {
        if(!IsPlayerConnected(i) || !IsValidDynamic3DTextLabel(cNametag[i])) continue;

        new Float:armour, Float:HP;
        GetPlayerName(i, pname, sizeof(pname));
        GetPlayerArmour(i, armour);
        GetPlayerHealth(i, HP);

        NT_FillDots(HP, "{660000}", dotsHP, sizeof(dotsHP));

        if(armour > 1.0)
        {
            NT_FillDots(armour, "{666666}", dotsAR, sizeof(dotsAR));
            format(nametag, sizeof(nametag), "{%06x}%s {FFFFFF}(%i)\n{FFFFFF}%s\n{FF0000}%s", GetPlayerColor(i) >>> 8, pname, i, dotsAR, dotsHP);
        }
        else
        {
            format(nametag, sizeof(nametag), "{%06x}%s {FFFFFF}(%i)\n{FF0000}%s", GetPlayerColor(i) >>> 8, pname, i, dotsHP);
        }

        UpdateDynamic3DTextLabelText(cNametag[i], 0xFFFFFFFF, nametag);
    }
    return 1;
}

DisplayAdminNameTag(playerid)
{
    if (!AccountData[playerid][pToggleNameID])
    {
        new string[300];
        foreach (new i : Player)
        {
            if (AccountData[i][IsLoggedIn] && AccountData[i][pSpawned])
            {
                new Float:health, Float:armour;
                GetPlayerHealth(i, health);
                GetPlayerArmour(i, armour);

                format(string, sizeof(string), "%s | %s (PID: %d)\n"RED"%.2f"WHITE" | %.2f", AccountData[i][pName], AccountData[i][pUCP], i, health, armour);

                if (AdminNameTag[playerid][i] == STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID)
                {
                    AdminNameTag[playerid][i] = CreateDynamic3DTextLabel(string, -1, 0.0, 0.0, 0.30, 25.0, i, INVALID_VEHICLE_ID, 0, -1, -1, playerid, 25.0, -1, 0);
                }
            }
        }
        AccountData[playerid][pToggleNameID] = true;
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Name NTAG ID telah diaktifkan");
    }
    else
    {
        foreach (new i : Player)
        {
            if (AccountData[i][IsLoggedIn])
            {
                if (AdminNameTag[playerid][i] != STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID)
                {
                    DestroyDynamic3DTextLabel(AdminNameTag[playerid][i]);
                    AdminNameTag[playerid][i] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
                }
            }
        }
        AccountData[playerid][pToggleNameID] = false;
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Name NTAG ID telah dimatikan");
    }
    return true;
}

DisplayPlayerNameTag(playerid)
{
    if (!AccountData[playerid][pNameTagShown])
    {
        new string[300];
        foreach (new i : Player)
        {
            if (AccountData[i][IsLoggedIn] && AccountData[i][pSpawned])
            {
                format(string, sizeof(string), "%s (PID: %d)", AccountData[i][pUCP], i);

                if (NameTag[playerid][i] == STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID)
                {
                    NameTag[playerid][i] = CreateDynamic3DTextLabel(string, 0xFFFFFFFF, 0.0, 0.0, 0.30, 15.0, i, INVALID_VEHICLE_ID, 1, -1, -1, playerid, 15.0, -1, 0);
                }
            }
        }
        AccountData[playerid][pNameTagShown] = true;
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Name SID telah diaktifkan");
    }
    else
    {
        foreach (new i : Player)
        {
            if (AccountData[i][IsLoggedIn])
            {
                if (NameTag[playerid][i] != STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID)
                {
                    DestroyDynamic3DTextLabel(NameTag[playerid][i]);
                    NameTag[playerid][i] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
                }
            }
        }
        AccountData[playerid][pNameTagShown] = false;
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Name SID telah dimatikan");
    }
    return true;
}
