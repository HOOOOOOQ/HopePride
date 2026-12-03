#define CHAR_TD_MAX             66
#define CHAR_TD_SLOT1           53
#define CHAR_TD_SLOT2           54
#define CHAR_TD_SLOT3           55
#define CHAR_TD_MALE            56
#define CHAR_TD_FEMALE          57
#define CHAR_TD_NAME            58
#define CHAR_TD_BIRTHDAY        59
#define CHAR_TD_ORIGIN          60
#define CHAR_TD_HAIR            61
#define CHAR_TD_PANTS           62
#define CHAR_TD_HEIGHT          63
#define CHAR_TD_DESCRIPTION     64
#define CHAR_TD_CREATE          65

#define CHARUI_TEAL             0x00D4C0FF
#define CHARUI_DTEAL            0x0B3A3AFF
#define CHARUI_PANEL            0x14181DE6
#define CHARUI_ICON             0x2A3038FF
#define CHARUI_GRAY             0x8A9099FF
#define CHARUI_DIM              0x5A6068FF
#define CHARUI_WHITE            0xFFFFFFFF
#define CHARUI_BTN              0x1B2026FF
#define CHARUI_LINE             0xFFFFFF26
#define CHARUI_HIT              0xFFFFFF01

enum e_char_select_draft
{
    CharDraftName[MAX_PLAYER_NAME + 1],
    CharDraftBirthday[11],
    CharDraftOrigin[64],
    CharDraftHair[32],
    CharDraftPants[32],
    CharDraftDescription[129],
    CharDraftHeight,
    CharDraftGender
};

new PlayerText:CharSelectTD[MAX_PLAYERS][CHAR_TD_MAX];
new CharSelectDraft[MAX_PLAYERS][e_char_select_draft];
new bool:CharSelectActive[MAX_PLAYERS];
new bool:CharSelectCreated[MAX_PLAYERS];
new bool:CharSelectCreating[MAX_PLAYERS];
new bool:CharSelectEditing[MAX_PLAYERS];
new bool:CharSelectBusy[MAX_PLAYERS];
new CharSelectSelectedSlot[MAX_PLAYERS];

forward CharSelect_NameChecked(playerid);
forward CharSelect_OnProfileSaved(playerid);
forward InsertPlayerName(playerid, const name[]);
forward CharSelect_ProfileColsChecked();
forward CharSelect_ProfileColsAdded();

stock CharSelect_EnsureProfileColumns()
{
    mysql_tquery(g_SQL,
        "SELECT `COLUMN_NAME` FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'player_characters' AND `COLUMN_NAME` IN ('Char_Hair', 'Char_Pants', 'Char_Description')",
        "CharSelect_ProfileColsChecked", "");
    return 1;
}

public CharSelect_ProfileColsChecked()
{
    if(mysql_errno(g_SQL) != 0)
    {
        static error[128];
        mysql_error(error, sizeof(error), g_SQL);
        printf("[Character Select] Gagal memeriksa kolom profil: %s", error);
        return 1;
    }

    new column[32], bool:hasHair, bool:hasPants, bool:hasDescription;
    for(new i, rows = cache_num_rows(); i < rows; i++)
    {
        cache_get_value_name(i, "COLUMN_NAME", column);
        if(!strcmp(column, "Char_Hair")) hasHair = true;
        else if(!strcmp(column, "Char_Pants")) hasPants = true;
        else if(!strcmp(column, "Char_Description")) hasDescription = true;
    }

    if(hasHair && hasPants && hasDescription) return 1;

    static query[512];
    strcopy(query, "ALTER TABLE `player_characters` ", sizeof(query));
    if(!hasHair) strcat(query, "ADD COLUMN `Char_Hair` VARCHAR(32) NOT NULL DEFAULT 'Bald', ", sizeof(query));
    if(!hasPants) strcat(query, "ADD COLUMN `Char_Pants` VARCHAR(32) NOT NULL DEFAULT 'Black', ", sizeof(query));
    if(!hasDescription) strcat(query, "ADD COLUMN `Char_Description` VARCHAR(128) NOT NULL DEFAULT '', ", sizeof(query));
    query[strlen(query) - 2] = EOS;

    mysql_tquery(g_SQL, query, "CharSelect_ProfileColsAdded", "");
    return 1;
}

public CharSelect_ProfileColsAdded()
{
    if(mysql_errno(g_SQL) != 0)
    {
        static error[128];
        mysql_error(error, sizeof(error), g_SQL);
        printf("[Character Select] Gagal menambahkan kolom profil: %s", error);
        return 1;
    }

    printf("[Character Select] Kolom profil karakter siap digunakan.");
    return 1;
}

static PlayerText:CharUIBox(playerid, Float:x, Float:y, Float:w, Float:h, color, bool:click = false)
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, td, 4);
    PlayerTextDrawTextSize(playerid, td, w, h);
    PlayerTextDrawColor(playerid, td, color);
    PlayerTextDrawSetSelectable(playerid, td, click);
    return td;
}

static PlayerText:CharUIText(playerid, Float:x, Float:y, const text[], Float:lx, Float:ly, color, align = 1, font = 1)
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawLetterSize(playerid, td, lx, ly);
    PlayerTextDrawAlignment(playerid, td, align);
    PlayerTextDrawColor(playerid, td, color);
    PlayerTextDrawSetShadow(playerid, td, 0);
    PlayerTextDrawSetOutline(playerid, td, 0);
    PlayerTextDrawBackgroundColor(playerid, td, 0x000000FF);
    PlayerTextDrawFont(playerid, td, font);
    PlayerTextDrawSetProportional(playerid, td, 1);
    return td;
}

stock CreateCharTD(playerid)
{
    CharSelectTD[playerid][3] = CharUIBox(playerid, 35.0, 147.0, 17.0, 17.0, CHARUI_TEAL);
    CharSelectTD[playerid][4] = CharUIText(playerid, 37.0, 177.0, "Character selection", 0.52, 1.50, CHARUI_WHITE);
    CharSelectTD[playerid][5] = CharUIText(playerid, 37.0, 198.0, "Select an identity, then spawn", 0.19, 0.85, CHARUI_GRAY);

    CharSelectTD[playerid][6] = CharUIBox(playerid, 37.0, 223.0, 113.0, 32.0, CHARUI_PANEL);
    CharSelectTD[playerid][7] = CharUIBox(playerid, 44.0, 231.0, 16.0, 16.0, CHARUI_ICON);
    CharSelectTD[playerid][8] = CharUIText(playerid, 52.0, 233.0, "1", 0.26, 1.00, CHARUI_WHITE, 2);
    CharSelectTD[playerid][9] = CharUIText(playerid, 66.0, 228.0, "CHARACTER #1", 0.17, 0.70, CHARUI_GRAY);
    CharSelectTD[playerid][10] = CharUIText(playerid, 66.0, 237.0, "Isaiah Davies", 0.26, 1.00, CHARUI_WHITE);

    CharSelectTD[playerid][11] = CharUIBox(playerid, 39.0, 261.0, 115.0, 34.0, CHARUI_TEAL);
    CharSelectTD[playerid][12] = CharUIBox(playerid, 39.6, 261.6, 113.8, 32.8, CHARUI_DTEAL);
    CharSelectTD[playerid][13] = CharUIBox(playerid, 46.0, 270.0, 16.0, 16.0, CHARUI_TEAL);
    CharSelectTD[playerid][14] = CharUIBox(playerid, 47.0, 271.0, 14.0, 14.0, CHARUI_DTEAL);
    CharSelectTD[playerid][15] = CharUIText(playerid, 54.0, 270.0, "+", 0.35, 1.20, CHARUI_TEAL, 2);
    CharSelectTD[playerid][16] = CharUIText(playerid, 68.0, 266.0, "SLOT AVAILABLE", 0.17, 0.70, CHARUI_TEAL);
    CharSelectTD[playerid][17] = CharUIText(playerid, 68.0, 275.0, "Create New Character", 0.26, 1.00, CHARUI_TEAL);

    CharSelectTD[playerid][18] = CharUIBox(playerid, 37.0, 300.0, 113.0, 32.0, CHARUI_PANEL);
    CharSelectTD[playerid][19] = CharUIBox(playerid, 44.0, 308.0, 16.0, 16.0, CHARUI_ICON);
    CharSelectTD[playerid][20] = CharUIText(playerid, 52.0, 308.0, "+", 0.30, 1.10, CHARUI_GRAY, 2);
    CharSelectTD[playerid][21] = CharUIText(playerid, 66.0, 305.0, "SLOT AVAILABLE", 0.17, 0.70, CHARUI_GRAY);
    CharSelectTD[playerid][22] = CharUIText(playerid, 66.0, 314.0, "Create New Character", 0.26, 1.00, 0xC8CCD2FF);

    CharSelectTD[playerid][23] = CharUIText(playerid, 597.0, 104.0, "Establish Identity", 0.42, 1.30, CHARUI_WHITE, 3);
    CharSelectTD[playerid][24] = CharUIText(playerid, 597.0, 121.0, "REGISTRATION FORM", 0.23, 0.75, CHARUI_TEAL, 3);

    CharSelectTD[playerid][25] = CharUIText(playerid, 592.0, 144.0, "FULL NAME", 0.17, 0.60, CHARUI_GRAY, 3);
    CharSelectTD[playerid][26] = CharUIText(playerid, 592.0, 153.0, "Gopis Abraham", 0.27, 1.00, CHARUI_DIM, 3);
    CharSelectTD[playerid][27] = CharUIBox(playerid, 490.0, 167.0, 102.0, 0.5, CHARUI_LINE);

    CharSelectTD[playerid][28] = CharUIText(playerid, 592.0, 173.0, "SEX", 0.17, 0.60, CHARUI_GRAY, 3);
    CharSelectTD[playerid][29] = CharUIBox(playerid, 549.0, 183.0, 18.0, 13.0, CHARUI_TEAL);
    CharSelectTD[playerid][30] = CharUIText(playerid, 558.0, 184.5, "Male", 0.17, 0.75, 0x000000FF, 2);
    CharSelectTD[playerid][31] = CharUIBox(playerid, 570.0, 183.0, 22.0, 13.0, CHARUI_BTN);
    CharSelectTD[playerid][32] = CharUIText(playerid, 581.0, 184.5, "Female", 0.17, 0.75, CHARUI_WHITE, 2);

    static const Float:fy[6] = {207.0, 236.0, 265.0, 294.0, 323.0, 352.0};
    static const lbl[6][] = {"DATE OF BIRTH", "ETHNICITY", "HAIR STYLE", "PANTS COLOR", "HEIGHT (CM)", "DESCRIPTION"};
    static const val[6][] = {"DD/MM/YYYY", "White...", "Bald...", "Black...", "180", "Physical description..."};

    for(new i; i < 6; i++)
    {
        new b = 33 + (i * 3);
        CharSelectTD[playerid][b] = CharUIText(playerid, 592.0, fy[i], lbl[i], 0.17, 0.60, CHARUI_GRAY, 3);
        CharSelectTD[playerid][b + 1] = CharUIText(playerid, 592.0, fy[i] + 9.0, val[i], 0.27, 1.00, CHARUI_DIM, 3);
        CharSelectTD[playerid][b + 2] = CharUIBox(playerid, 490.0, fy[i] + 23.0, 102.0, 0.5, CHARUI_LINE);
    }

    CharSelectTD[playerid][51] = CharUIBox(playerid, 265.0, 435.0, 110.0, 23.0, CHARUI_TEAL);
    CharSelectTD[playerid][52] = CharUIText(playerid, 320.0, 442.0, "CREATE CHARACTER", 0.30, 0.90, 0x0A1A1AFF, 2, 2);

    CharSelectTD[playerid][CHAR_TD_SLOT1] = CharUIBox(playerid, 37.0, 223.0, 113.0, 32.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_SLOT2] = CharUIBox(playerid, 39.0, 261.0, 115.0, 34.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_SLOT3] = CharUIBox(playerid, 37.0, 300.0, 113.0, 32.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_MALE] = CharUIBox(playerid, 549.0, 183.0, 18.0, 13.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_FEMALE] = CharUIBox(playerid, 570.0, 183.0, 22.0, 13.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_NAME] = CharUIBox(playerid, 490.0, 142.0, 102.0, 24.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_BIRTHDAY] = CharUIBox(playerid, 490.0, 205.0, 102.0, 24.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_ORIGIN] = CharUIBox(playerid, 490.0, 234.0, 102.0, 24.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_HAIR] = CharUIBox(playerid, 490.0, 263.0, 102.0, 24.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_PANTS] = CharUIBox(playerid, 490.0, 292.0, 102.0, 24.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_HEIGHT] = CharUIBox(playerid, 490.0, 321.0, 102.0, 24.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_DESCRIPTION] = CharUIBox(playerid, 490.0, 350.0, 102.0, 24.0, CHARUI_HIT, true);
    CharSelectTD[playerid][CHAR_TD_CREATE] = CharUIBox(playerid, 265.0, 435.0, 110.0, 23.0, CHARUI_HIT, true);

    CharSelectCreated[playerid] = true;
    return 1;
}

static CharSelect_ResetDraft(playerid)
{
    CharSelectDraft[playerid][CharDraftName][0] = EOS;
    CharSelectDraft[playerid][CharDraftBirthday][0] = EOS;
    strcopy(CharSelectDraft[playerid][CharDraftOrigin], "Indonesia", 64);
    strcopy(CharSelectDraft[playerid][CharDraftHair], "Bald", 32);
    strcopy(CharSelectDraft[playerid][CharDraftPants], "Black", 32);
    CharSelectDraft[playerid][CharDraftDescription][0] = EOS;
    CharSelectDraft[playerid][CharDraftHeight] = 180;
    CharSelectDraft[playerid][CharDraftGender] = 1;
    return 1;
}

stock CharSelect_Reset(playerid)
{
    for(new i; i < CHAR_TD_MAX; i++) CharSelectTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    CharSelectCreated[playerid] = false;
    CharSelectActive[playerid] = false;
    CharSelectCreating[playerid] = false;
    CharSelectEditing[playerid] = false;
    CharSelectBusy[playerid] = false;
    CharSelectSelectedSlot[playerid] = -1;
    CharSelect_ResetDraft(playerid);
    return 1;
}

stock HideCharTD(playerid)
{
    if(CharSelectCreated[playerid])
    {
        for(new i = 3; i < CHAR_TD_MAX; i++)
        {
            PlayerTextDrawDestroy(playerid, CharSelectTD[playerid][i]);
            CharSelectTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
        CancelSelectTextDraw(playerid);
    }
    CharSelect_Reset(playerid);
    return 1;
}

static CharSelect_Resume(playerid)
{
    if(CharSelectActive[playerid]) SelectTextDraw(playerid, CHARUI_TEAL);
    return 1;
}

static CharSelect_ColorSlot(playerid, slot, bool:selected)
{
    switch(slot)
    {
        case 0:
        {
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][6], selected ? CHARUI_TEAL : CHARUI_PANEL);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][7], selected ? CHARUI_DTEAL : CHARUI_ICON);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][8], selected ? CHARUI_TEAL : CHARUI_WHITE);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][9], selected ? CHARUI_TEAL : CHARUI_GRAY);
        }
        case 1:
        {
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][11], selected ? CHARUI_TEAL : CHARUI_PANEL);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][12], selected ? CHARUI_DTEAL : CHARUI_PANEL);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][13], selected ? CHARUI_TEAL : CHARUI_ICON);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][14], selected ? CHARUI_DTEAL : CHARUI_ICON);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][15], selected ? CHARUI_TEAL : CHARUI_GRAY);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][16], selected ? CHARUI_TEAL : CHARUI_GRAY);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][17], selected ? CHARUI_TEAL : 0xC8CCD2FF);
        }
        case 2:
        {
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][18], selected ? CHARUI_TEAL : CHARUI_PANEL);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][19], selected ? CHARUI_DTEAL : CHARUI_ICON);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][20], selected ? CHARUI_TEAL : CHARUI_GRAY);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][21], selected ? CHARUI_TEAL : CHARUI_GRAY);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][22], selected ? CHARUI_TEAL : 0xC8CCD2FF);
        }
    }
    return 1;
}

static CharSelect_Refresh(playerid)
{
    static const iconIds[3] = {8, 15, 20};
    static const labelIds[3] = {9, 16, 21};
    static const nameIds[3] = {10, 17, 22};
    static const fieldIds[7] = {26, 34, 37, 40, 43, 46, 49};
    new buffer[129];

    for(new slot; slot < MAX_CHARS; slot++)
    {
        new bool:selected = slot == CharSelectSelectedSlot[playerid];
        new bool:occupied = !isnull(PlayerChar[playerid][slot]);
        CharSelect_ColorSlot(playerid, slot, selected);

        if(occupied)
        {
            format(buffer, sizeof(buffer), "%d", slot + 1);
            PlayerTextDrawSetString(playerid, CharSelectTD[playerid][iconIds[slot]], buffer);
            format(buffer, sizeof(buffer), "CHARACTER #%d", slot + 1);
            PlayerTextDrawSetString(playerid, CharSelectTD[playerid][labelIds[slot]], buffer);
            PlayerTextDrawSetString(playerid, CharSelectTD[playerid][nameIds[slot]], PlayerChar[playerid][slot]);
            PlayerTextDrawColor(playerid, CharSelectTD[playerid][nameIds[slot]], CHARUI_WHITE);
        }
        else
        {
            PlayerTextDrawSetString(playerid, CharSelectTD[playerid][iconIds[slot]], "+");
            PlayerTextDrawSetString(playerid, CharSelectTD[playerid][labelIds[slot]], "SLOT AVAILABLE");
            PlayerTextDrawSetString(playerid, CharSelectTD[playerid][nameIds[slot]], "Create New Character");
        }
    }

    if(CharSelectDraft[playerid][CharDraftName][0])
        PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[0]], CharSelectDraft[playerid][CharDraftName]);
    else
        PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[0]], "Gopis Abraham");

    if(CharSelectDraft[playerid][CharDraftBirthday][0])
        PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[1]], CharSelectDraft[playerid][CharDraftBirthday]);
    else
        PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[1]], "DD/MM/YYYY");
    PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[2]], CharSelectDraft[playerid][CharDraftOrigin]);
    PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[3]], CharSelectDraft[playerid][CharDraftHair]);
    PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[4]], CharSelectDraft[playerid][CharDraftPants]);
    format(buffer, sizeof(buffer), "%d", CharSelectDraft[playerid][CharDraftHeight]);
    PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[5]], buffer);
    if(CharSelectDraft[playerid][CharDraftDescription][0])
        PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[6]], CharSelectDraft[playerid][CharDraftDescription]);
    else
        PlayerTextDrawSetString(playerid, CharSelectTD[playerid][fieldIds[6]], "Physical description...");

    if(CharSelectDraft[playerid][CharDraftGender] == 2)
    {
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][29], CHARUI_BTN);
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][30], CHARUI_WHITE);
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][31], CHARUI_TEAL);
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][32], 0x000000FF);
    }
    else
    {
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][29], CHARUI_TEAL);
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][30], 0x000000FF);
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][31], CHARUI_BTN);
        PlayerTextDrawColor(playerid, CharSelectTD[playerid][32], CHARUI_WHITE);
    }
    return 1;
}

stock bool:CharSelect_CanEdit(playerid)
{
    return CharSelectActive[playerid] && (CharSelectCreating[playerid] || CharSelectEditing[playerid]) && !CharSelectBusy[playerid];
}

stock ShowCharTD(playerid)
{
    if(CharSelectActive[playerid]) return 1;
    if(!AccountData[playerid][pUCP][0]) return 0;

    HideCharTD(playerid);
    CharSelect_ResetDraft(playerid);

    new slot = -1;
    for(new i; i < MAX_CHARS; i++)
    {
        if(isnull(PlayerChar[playerid][i]))
        {
            slot = i;
            break;
        }
    }

    CharSelectSelectedSlot[playerid] = slot;
    CharSelectCreating[playerid] = slot != -1;
    CharSelectEditing[playerid] = false;
    CreateCharTD(playerid);
    CharSelectActive[playerid] = true;
    CharSelect_Refresh(playerid);

    for(new i = 3; i < CHAR_TD_MAX; i++) PlayerTextDrawShow(playerid, CharSelectTD[playerid][i]);
    SelectTextDraw(playerid, CHARUI_TEAL);
    return 1;
}

stock ShowCharTDForExisting(playerid)
{
    if(CharSelectActive[playerid]) HideCharTD(playerid);
    if(!AccountData[playerid][pUCP][0] || !AccountData[playerid][pName][0]) return 0;

    new slot = -1;
    for(new i; i < MAX_CHARS; i++)
    {
        if(!strcmp(PlayerChar[playerid][i], AccountData[playerid][pName], true))
        {
            slot = i;
            break;
        }
    }
    if(slot == -1) return 0;

    HideLoadScreen(playerid);
    CharSelect_ResetDraft(playerid);
    CharSelectSelectedSlot[playerid] = slot;
    CharSelectCreating[playerid] = false;
    CharSelectEditing[playerid] = true;

    strcopy(CharSelectDraft[playerid][CharDraftName], AccountData[playerid][pName], MAX_PLAYER_NAME + 1);
    strcopy(CharSelectDraft[playerid][CharDraftBirthday], AccountData[playerid][pBirthday], 11);
    if(AccountData[playerid][pOrigin][0])
        strcopy(CharSelectDraft[playerid][CharDraftOrigin], AccountData[playerid][pOrigin], 64);
    else
        strcopy(CharSelectDraft[playerid][CharDraftOrigin], "Indonesia", 64);
    if(AccountData[playerid][pCharHair][0])
        strcopy(CharSelectDraft[playerid][CharDraftHair], AccountData[playerid][pCharHair], 32);
    else
        strcopy(CharSelectDraft[playerid][CharDraftHair], "Bald", 32);
    if(AccountData[playerid][pCharPants][0])
        strcopy(CharSelectDraft[playerid][CharDraftPants], AccountData[playerid][pCharPants], 32);
    else
        strcopy(CharSelectDraft[playerid][CharDraftPants], "Black", 32);
    strcopy(CharSelectDraft[playerid][CharDraftDescription], AccountData[playerid][pCharDescription], 129);
    CharSelectDraft[playerid][CharDraftHeight] = (AccountData[playerid][pBodyHeight] >= 140 && AccountData[playerid][pBodyHeight] <= 200) ? AccountData[playerid][pBodyHeight] : 180;
    CharSelectDraft[playerid][CharDraftGender] = (AccountData[playerid][pGender] == 2) ? 2 : 1;

    CreateCharTD(playerid);
    CharSelectActive[playerid] = true;
    CharSelect_Refresh(playerid);

    for(new i = 3; i < CHAR_TD_MAX; i++) PlayerTextDrawShow(playerid, CharSelectTD[playerid][i]);
    SelectTextDraw(playerid, CHARUI_TEAL);
    return 1;
}

static bool:CharSelect_IsSafeText(const text[])
{
    for(new i, len = strlen(text); i < len; i++)
    {
        if(text[i] < 32 || text[i] == 127 || text[i] == '~') return false;
    }
    return true;
}

static bool:CharSelect_ValidName(const name[])
{
    new len = strlen(name);
    if(len < 1 || len > MAX_PLAYER_NAME || !CharSelect_IsSafeText(name)) return false;
    return bool:IsRoleplayName(name);
}

static bool:CharSelect_IsNumeric(const text[])
{
    if(!text[0]) return false;
    for(new i, len = strlen(text); i < len; i++)
    {
        if(text[i] < '0' || text[i] > '9') return false;
    }
    return true;
}

static bool:CharSelect_ValidBirthday(const value[])
{
    if(strlen(value) != 10 || value[2] != '/' || value[5] != '/') return false;
    for(new i; i < 10; i++)
    {
        if(i != 2 && i != 5 && (value[i] < '0' || value[i] > '9')) return false;
    }

    new day = ((value[0] - '0') * 10) + (value[1] - '0');
    new month = ((value[3] - '0') * 10) + (value[4] - '0');
    new year = ((value[6] - '0') * 1000) + ((value[7] - '0') * 100) + ((value[8] - '0') * 10) + (value[9] - '0');
    new currentYear, currentMonth, currentDay;
    getdate(currentYear, currentMonth, currentDay);

    if(year < 1900 || year > currentYear || month < 1 || month > 12) return false;
    if(year == currentYear && (month > currentMonth || (month == currentMonth && day > currentDay))) return false;

    static const monthDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    new maxDay = monthDays[month - 1];
    if(month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) maxDay = 29;
    return day >= 1 && day <= maxDay;
}

static CharSelect_ShowNameDialog(playerid)
{
    static info[256], current[MAX_PLAYER_NAME + 1];
    if(CharSelectDraft[playerid][CharDraftName][0])
        strcopy(current, CharSelectDraft[playerid][CharDraftName], sizeof(current));
    else
        strcopy(current, "-", sizeof(current));
    format(info, sizeof(info), "Nama saat ini: %s\n\nGunakan format Nama_Nama dengan huruf kapital di awal.\nContoh: Udin_Ahmad, Jefri_Sianturi", current);
    return Dialog_Show(playerid, "CharSelectName", DIALOG_STYLE_INPUT, "HopePride Roleplay - Full Name", info, "Simpan", "Batal");
}

static CharSelect_ShowBirthdayDialog(playerid)
{
    return Dialog_Show(playerid, "CharSelectBirthday", DIALOG_STYLE_INPUT, "HopePride Roleplay - Date of Birth", "Masukkan tanggal lahir dengan format DD/MM/YYYY.\nContoh: 25/08/2001", "Simpan", "Batal");
}

static CharSelect_ShowOriginDialog(playerid)
{
    static list[4096];
    list[0] = EOS;
    for(new i; i < sizeof(_g_originName); i++) format(list, sizeof(list), "%s%s\n", list, _g_originName[i]);
    return Dialog_Show(playerid, "CharSelectOrigin", DIALOG_STYLE_LIST, "HopePride Roleplay - Ethnicity", list, "Pilih", "Batal");
}

static CharSelect_ShowHairDialog(playerid)
{
    static info[192];
    format(info, sizeof(info), "Gaya rambut saat ini: %s\n\nMasukkan nama gaya rambut, maksimal 31 karakter.", CharSelectDraft[playerid][CharDraftHair]);
    return Dialog_Show(playerid, "CharSelectHair", DIALOG_STYLE_INPUT, "HopePride Roleplay - Hair Style", info, "Simpan", "Batal");
}

static CharSelect_ShowPantsDialog(playerid)
{
    static info[192];
    format(info, sizeof(info), "Warna celana saat ini: %s\n\nMasukkan nama warna, maksimal 31 karakter.", CharSelectDraft[playerid][CharDraftPants]);
    return Dialog_Show(playerid, "CharSelectPants", DIALOG_STYLE_INPUT, "HopePride Roleplay - Pants Color", info, "Simpan", "Batal");
}

static CharSelect_ShowHeightDialog(playerid)
{
    return Dialog_Show(playerid, "CharSelectHeight", DIALOG_STYLE_INPUT, "HopePride Roleplay - Height", "Masukkan tinggi badan dalam cm.\nRentang yang diizinkan: 140 - 200 cm.", "Simpan", "Batal");
}

static CharSelect_ShowDescDialog(playerid)
{
    static info[256], current[129];
    if(CharSelectDraft[playerid][CharDraftDescription][0])
        strcopy(current, CharSelectDraft[playerid][CharDraftDescription], sizeof(current));
    else
        strcopy(current, "-", sizeof(current));
    format(info, sizeof(info), "Deskripsi saat ini: %s\n\nMasukkan deskripsi fisik, 3 - 128 karakter.", current);
    return Dialog_Show(playerid, "CharSelectDescription", DIALOG_STYLE_INPUT, "HopePride Roleplay - Description", info, "Simpan", "Batal");
}

Dialog:CharSelectName(playerid, response, listitem, inputtext[])
{
    if(!CharSelectActive[playerid]) return 1;
    if(!response) return CharSelect_Resume(playerid);

    if(!CharSelect_ValidName(inputtext))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Format nama harus Nama_Nama, maksimal 24 karakter!");
        return CharSelect_ShowNameDialog(playerid);
    }

    strcopy(CharSelectDraft[playerid][CharDraftName], inputtext, MAX_PLAYER_NAME + 1);
    CharSelect_Refresh(playerid);
    return CharSelect_Resume(playerid);
}

Dialog:CharSelectBirthday(playerid, response, listitem, inputtext[])
{
    if(!CharSelectActive[playerid]) return 1;
    if(!response) return CharSelect_Resume(playerid);

    if(!CharSelect_ValidBirthday(inputtext))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Tanggal lahir tidak valid! Gunakan format DD/MM/YYYY.");
        return CharSelect_ShowBirthdayDialog(playerid);
    }

    strcopy(CharSelectDraft[playerid][CharDraftBirthday], inputtext, 11);
    CharSelect_Refresh(playerid);
    return CharSelect_Resume(playerid);
}

Dialog:CharSelectOrigin(playerid, response, listitem, inputtext[])
{
    if(!CharSelectActive[playerid]) return 1;
    if(!response) return CharSelect_Resume(playerid);
    if(listitem < 0 || listitem >= sizeof(_g_originName)) return CharSelect_ShowOriginDialog(playerid);

    strcopy(CharSelectDraft[playerid][CharDraftOrigin], _g_originName[listitem], 64);
    CharSelect_Refresh(playerid);
    return CharSelect_Resume(playerid);
}

Dialog:CharSelectHair(playerid, response, listitem, inputtext[])
{
    if(!CharSelectActive[playerid]) return 1;
    if(!response) return CharSelect_Resume(playerid);

    new len = strlen(inputtext);
    if(len < 1 || len > 31 || !CharSelect_IsSafeText(inputtext))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gaya rambut harus berisi 1 - 31 karakter!");
        return CharSelect_ShowHairDialog(playerid);
    }

    strcopy(CharSelectDraft[playerid][CharDraftHair], inputtext, 32);
    CharSelect_Refresh(playerid);
    return CharSelect_Resume(playerid);
}

Dialog:CharSelectPants(playerid, response, listitem, inputtext[])
{
    if(!CharSelectActive[playerid]) return 1;
    if(!response) return CharSelect_Resume(playerid);

    new len = strlen(inputtext);
    if(len < 1 || len > 31 || !CharSelect_IsSafeText(inputtext))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Warna celana harus berisi 1 - 31 karakter!");
        return CharSelect_ShowPantsDialog(playerid);
    }

    strcopy(CharSelectDraft[playerid][CharDraftPants], inputtext, 32);
    CharSelect_Refresh(playerid);
    return CharSelect_Resume(playerid);
}

Dialog:CharSelectHeight(playerid, response, listitem, inputtext[])
{
    if(!CharSelectActive[playerid]) return 1;
    if(!response) return CharSelect_Resume(playerid);

    new height = strval(inputtext);
    if(!CharSelect_IsNumeric(inputtext) || height < 140 || height > 200)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Tinggi badan harus berupa angka 140 - 200 cm!");
        return CharSelect_ShowHeightDialog(playerid);
    }

    CharSelectDraft[playerid][CharDraftHeight] = height;
    CharSelect_Refresh(playerid);
    return CharSelect_Resume(playerid);
}

Dialog:CharSelectDescription(playerid, response, listitem, inputtext[])
{
    if(!CharSelectActive[playerid]) return 1;
    if(!response) return CharSelect_Resume(playerid);

    new len = strlen(inputtext);
    if(len < 3 || len > 128 || !CharSelect_IsSafeText(inputtext))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Deskripsi harus berisi 3 - 128 karakter!");
        return CharSelect_ShowDescDialog(playerid);
    }

    strcopy(CharSelectDraft[playerid][CharDraftDescription], inputtext, 129);
    CharSelect_Refresh(playerid);
    return CharSelect_Resume(playerid);
}

stock CharSelect_NameTaken(playerid)
{
    CharSelectBusy[playerid] = false;
    if(!CharSelectActive[playerid]) return 0;
    ShowTDN(playerid, NOTIFICATION_ERROR, "Nama karakter sudah digunakan, pilih nama lain!");
    return CharSelect_ShowNameDialog(playerid);
}

stock bool:CharSelect_IsCreating(playerid)
{
    return CharSelectActive[playerid] && CharSelectCreating[playerid];
}

stock CharSelect_ApplyDraft(playerid)
{
    strcopy(AccountData[playerid][pName], CharSelectDraft[playerid][CharDraftName], MAX_PLAYER_NAME + 1);
    strcopy(AccountData[playerid][pBirthday], CharSelectDraft[playerid][CharDraftBirthday], 50);
    strcopy(AccountData[playerid][pOrigin], CharSelectDraft[playerid][CharDraftOrigin], 64);
    strcopy(AccountData[playerid][pCharHair], CharSelectDraft[playerid][CharDraftHair], 32);
    strcopy(AccountData[playerid][pCharPants], CharSelectDraft[playerid][CharDraftPants], 32);
    strcopy(AccountData[playerid][pCharDescription], CharSelectDraft[playerid][CharDraftDescription], 129);
    AccountData[playerid][pBodyHeight] = CharSelectDraft[playerid][CharDraftHeight];
    if(AccountData[playerid][pBodyWeight] < 1) AccountData[playerid][pBodyWeight] = 75;
    AccountData[playerid][pGender] = CharSelectDraft[playerid][CharDraftGender];
    AccountData[playerid][pSkin] = AccountData[playerid][pGender] == 2 ? 193 : 2;
    return 1;
}

stock CharSelect_CommitProfile(playerid)
{
    if(!CharSelectActive[playerid]) return 0;
    if(AccountData[playerid][pID] < 1)
    {
        CharSelectBusy[playerid] = false;
        ShowTDN(playerid, NOTIFICATION_ERROR, "ID karakter belum siap. Coba lagi sebentar lagi!");
        return 0;
    }

    static query[1024];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `player_characters` SET `Char_Name`='%e', `Char_Birthday`='%e', `Char_Origin`='%e', `Char_Gender`=%d, `Char_BodyHeight`=%d, `Char_BodyWeight`=%d, `Char_Skin`=%d, `Char_Hair`='%e', `Char_Pants`='%e', `Char_Description`='%e' WHERE `pID`=%d",
        AccountData[playerid][pName], AccountData[playerid][pBirthday], AccountData[playerid][pOrigin],
        AccountData[playerid][pGender], AccountData[playerid][pBodyHeight], AccountData[playerid][pBodyWeight], AccountData[playerid][pSkin],
        AccountData[playerid][pCharHair], AccountData[playerid][pCharPants], AccountData[playerid][pCharDescription], AccountData[playerid][pID]);
    mysql_pquery(g_SQL, query, "CharSelect_OnProfileSaved");
    return 1;
}

static CharSelect_Submit(playerid)
{
    if(!CharSelect_CanEdit(playerid)) return 1;

    if(!CharSelect_ValidName(CharSelectDraft[playerid][CharDraftName]))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Lengkapi nama karakter dengan format Nama_Nama!");
        return CharSelect_ShowNameDialog(playerid);
    }
    if(!CharSelect_ValidBirthday(CharSelectDraft[playerid][CharDraftBirthday]))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Lengkapi tanggal lahir dengan format DD/MM/YYYY!");
        return CharSelect_ShowBirthdayDialog(playerid);
    }
    if(!CharSelectDraft[playerid][CharDraftOrigin][0] || !CharSelect_IsSafeText(CharSelectDraft[playerid][CharDraftOrigin]))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Lengkapi ethnicity karakter!");
        return CharSelect_ShowOriginDialog(playerid);
    }
    if(!CharSelectDraft[playerid][CharDraftHair][0] || !CharSelect_IsSafeText(CharSelectDraft[playerid][CharDraftHair]))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Lengkapi gaya rambut karakter!");
        return CharSelect_ShowHairDialog(playerid);
    }
    if(!CharSelectDraft[playerid][CharDraftPants][0] || !CharSelect_IsSafeText(CharSelectDraft[playerid][CharDraftPants]))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Lengkapi warna celana karakter!");
        return CharSelect_ShowPantsDialog(playerid);
    }
    if(CharSelectDraft[playerid][CharDraftHeight] < 140 || CharSelectDraft[playerid][CharDraftHeight] > 200)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Tinggi badan harus 140 - 200 cm!");
        return CharSelect_ShowHeightDialog(playerid);
    }
    new descLen = strlen(CharSelectDraft[playerid][CharDraftDescription]);
    if(descLen < 3 || descLen > 128 || !CharSelect_IsSafeText(CharSelectDraft[playerid][CharDraftDescription]))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Deskripsi karakter harus 3 - 128 karakter!");
        return CharSelect_ShowDescDialog(playerid);
    }
    if(CharSelectDraft[playerid][CharDraftGender] != 1 && CharSelectDraft[playerid][CharDraftGender] != 2)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Pilih jenis kelamin karakter!");
        return 1;
    }

    if(CharSelectEditing[playerid] && !strcmp(CharSelectDraft[playerid][CharDraftName], AccountData[playerid][pName], true))
    {
        CharSelect_ApplyDraft(playerid);
        CharSelectBusy[playerid] = true;
        return CharSelect_CommitProfile(playerid);
    }

    CharSelectBusy[playerid] = true;
    static query[192];
    mysql_format(g_SQL, query, sizeof(query), "SELECT `pID` FROM `player_characters` WHERE `Char_Name` = '%e' LIMIT 1", CharSelectDraft[playerid][CharDraftName]);
    mysql_pquery(g_SQL, query, "CharSelect_NameChecked", "i", playerid);
    return 1;
}

public CharSelect_NameChecked(playerid)
{
    if(!CharSelectActive[playerid] || !CharSelectBusy[playerid]) return 0;
    if(mysql_errno(g_SQL) != 0)
    {
        CharSelectBusy[playerid] = false;
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gagal memeriksa nama karakter di database, coba lagi!");
        return 1;
    }
    if(cache_num_rows() > 0) return CharSelect_NameTaken(playerid);

    if(CharSelectEditing[playerid])
    {
        CharSelect_ApplyDraft(playerid);
        return CharSelect_CommitProfile(playerid);
    }
    return InsertPlayerName(playerid, CharSelectDraft[playerid][CharDraftName]);
}

public CharSelect_OnProfileSaved(playerid)
{
    if(!IsPlayerConnected(playerid) || !CharSelectActive[playerid]) return 0;
    if(mysql_errno(g_SQL) != 0)
    {
        CharSelectBusy[playerid] = false;
        ShowTDN(playerid, NOTIFICATION_ERROR, "Gagal menyimpan karakter. Pastikan kolom profil MySQL sudah ditambahkan.");
        return 1;
    }

    new slot = CharSelectSelectedSlot[playerid];
    CharSelectBusy[playerid] = false;
    if(slot >= 0 && slot < MAX_CHARS)
    {
        strcopy(PlayerChar[playerid][slot], AccountData[playerid][pName], MAX_PLAYER_NAME + 1);
        PlayerCharLevel[playerid][slot] = AccountData[playerid][pLevel];
        PlayerCharCash[playerid][slot] = AccountData[playerid][pMoney];
        PlayerCharBank[playerid][slot] = AccountData[playerid][pBankMoney];
    }

    AccountData[playerid][pCharSelected] = true;
    HideCharTD(playerid);
    SetPlayerHealth(playerid, 100.0);
    SetPlayerArmour(playerid, 0.0);
    SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Karakter berhasil disimpan!");

    SetPlayerCameraPos(playerid, 642.535644, -2237.217285, 143.806137);
    SetPlayerCameraLookAt(playerid, 523.445556, -1929.099853, 0.045935);
    InterpolateCameraPos(playerid, 642.535644, -2237.217285, 143.806137, 523.445556, -1929.099853, 143.806137, 50000, CAMERA_MOVE);

    Dialog_Show(playerid, "SelectionRegSpawn", DIALOG_STYLE_TABLIST_HEADERS, ""HopePride"HopePride Roleplay "WHITE"- Pilih Lokasi Spawn",
        "Titik spawn\tDetail\tLokasi\nLos Santos International Airport\tAnda spawn di bandara\tLos Santos (LS)", "Pilih", "");
    return 1;
}

static CharSelect_ChooseExisting(playerid, slot)
{
    if(slot < 0 || slot >= MAX_CHARS || isnull(PlayerChar[playerid][slot])) return 0;

    strcopy(AccountData[playerid][pName], PlayerChar[playerid][slot], MAX_PLAYER_NAME + 1);
    HideCharTD(playerid);

    static query[315];
    mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `player_bans` WHERE (name = '%e') OR (longip & %i = %i) LIMIT 1",
        AccountData[playerid][pName], BAN_MASK, Ban_GetLongIP(AccountData[playerid][pIP]) & BAN_MASK);
    mysql_pquery(g_SQL, query, "CheckBan", "i", playerid);
    return 1;
}

static CharSelect_SelectSlot(playerid, slot)
{
    if(slot < 0 || slot >= MAX_CHARS || CharSelectBusy[playerid]) return 1;
    if(CharSelectEditing[playerid] && slot != CharSelectSelectedSlot[playerid])
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Selesaikan atau batalkan pembuatan karakter ini terlebih dahulu!");
        return 1;
    }

    if(!isnull(PlayerChar[playerid][slot])) return CharSelect_ChooseExisting(playerid, slot);

    CharSelectSelectedSlot[playerid] = slot;
    CharSelectCreating[playerid] = true;
    CharSelectEditing[playerid] = false;
    CharSelect_ResetDraft(playerid);
    CharSelect_Refresh(playerid);
    return 1;
}

stock CharSelect_OnPlayerTD(playerid, PlayerText:playertextid)
{
    if(!CharSelectActive[playerid]) return 0;
    if(CharSelectBusy[playerid]) return 1;

    if(playertextid == CharSelectTD[playerid][CHAR_TD_SLOT1]) return CharSelect_SelectSlot(playerid, 0);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_SLOT2]) return CharSelect_SelectSlot(playerid, 1);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_SLOT3]) return CharSelect_SelectSlot(playerid, 2);

    if(!CharSelect_CanEdit(playerid)) return 1;

    if(playertextid == CharSelectTD[playerid][CHAR_TD_MALE])
    {
        CharSelectDraft[playerid][CharDraftGender] = 1;
        CharSelect_Refresh(playerid);
        return 1;
    }
    if(playertextid == CharSelectTD[playerid][CHAR_TD_FEMALE])
    {
        CharSelectDraft[playerid][CharDraftGender] = 2;
        CharSelect_Refresh(playerid);
        return 1;
    }
    if(playertextid == CharSelectTD[playerid][CHAR_TD_NAME]) return CharSelect_ShowNameDialog(playerid);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_BIRTHDAY]) return CharSelect_ShowBirthdayDialog(playerid);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_ORIGIN]) return CharSelect_ShowOriginDialog(playerid);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_HAIR]) return CharSelect_ShowHairDialog(playerid);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_PANTS]) return CharSelect_ShowPantsDialog(playerid);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_HEIGHT]) return CharSelect_ShowHeightDialog(playerid);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_DESCRIPTION]) return CharSelect_ShowDescDialog(playerid);
    if(playertextid == CharSelectTD[playerid][CHAR_TD_CREATE]) return CharSelect_Submit(playerid);
    return 1;
}

stock CharSelect_OnGlobalClick(playerid, Text:clickedid)
{
    if(!CharSelectActive[playerid]) return 0;
    if(clickedid == Text:INVALID_TEXT_DRAW) SelectTextDraw(playerid, CHARUI_TEAL);
    return 1;
}
