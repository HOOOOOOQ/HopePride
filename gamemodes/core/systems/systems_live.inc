/*
    Fitur live streaming pemain:
    - /live  : pilih platform (YouTube / TikTok) lalu isi nama sosmed
    - Label 3D di atas kepala player yang live
    - Pesan global ke semua player saat mulai live
    - /livestream : lihat daftar player yang sedang live (command lama)

    Data live tetap memakai AccountData[pLivestreamMode] / pLivestreamTitle
    supaya /livestream yang sudah ada otomatis ikut menampilkannya.
*/

#if defined _systems_live_included
	#endinput
#endif
#define _systems_live_included

#define LIVE_PLATFORM_NONE      0
#define LIVE_PLATFORM_YOUTUBE   1
#define LIVE_PLATFORM_TIKTOK    2

#define LIVE_NAME_SIZE          32

new LivePlatform[MAX_PLAYERS];
new bool:LiveActive[MAX_PLAYERS];
new LiveActivePlatform[MAX_PLAYERS];
new LiveName[MAX_PLAYERS][LIVE_NAME_SIZE];
new STREAMER_TAG_3D_TEXT_LABEL:LiveLabel[MAX_PLAYERS] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;

static Live_LabelText(playerid, dest[], size)
{
	if(LiveActive[playerid])
	{
		format(dest, size, "Live %s: %s",
			(LiveActivePlatform[playerid] == LIVE_PLATFORM_YOUTUBE) ? ("YouTube") : ("TikTok"),
			LiveName[playerid]);
	}
	else if(AccountData[playerid][pLivestreamMode])
	{
		format(dest, size, "Live: %s", AccountData[playerid][pLivestreamTitle]);
	}
	else
	{
		dest[0] = EOS;
	}
	return 1;
}

static Live_UpdateLabel(playerid)
{
	static text[160];
	Live_LabelText(playerid, text, sizeof(text));

	if(text[0] == EOS)
	{
		if(IsValidDynamic3DTextLabel(LiveLabel[playerid]))
		{
			DestroyDynamic3DTextLabel(LiveLabel[playerid]);
			LiveLabel[playerid] = STREAMER_TAG_3D_TEXT_LABEL:INVALID_STREAMER_ID;
		}
		return 1;
	}

	new color = 0xFFFFFFFF;

	if(LiveActive[playerid])
		color = (LiveActivePlatform[playerid] == LIVE_PLATFORM_YOUTUBE) ? 0xFF4444FF : 0x22E7FFFF;

	if(IsValidDynamic3DTextLabel(LiveLabel[playerid]))
		UpdateDynamic3DTextLabelText(LiveLabel[playerid], color, text);
	else
		LiveLabel[playerid] = CreateDynamic3DTextLabel(text, color, 0.0, 0.0, 0.7, 20.0, playerid, INVALID_VEHICLE_ID, 1, -1, -1, -1, 20.0, -1, 0);

	return 1;
}

static Live_ResetState(playerid)
{
	LiveActive[playerid] = false;
	LiveActivePlatform[playerid] = LIVE_PLATFORM_NONE;
	LiveName[playerid][0] = EOS;
	LivePlatform[playerid] = LIVE_PLATFORM_NONE;
	return 1;
}

stock Live_StartCustom(playerid, const title[])
{
	Live_ResetState(playerid);

	AccountData[playerid][pLivestreamMode] = true;
	strcopy(AccountData[playerid][pLivestreamTitle], title, 144);

	Live_UpdateLabel(playerid);
	return 1;
}

stock Live_Stop(playerid)
{
	Live_ResetState(playerid);

	AccountData[playerid][pLivestreamMode] = false;
	AccountData[playerid][pLivestreamTitle][0] = EOS;

	Live_UpdateLabel(playerid);
	return 1;
}

YCMD:live(playerid, params[], help)
{
	#pragma unused params, help

	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
		return 1;

	Dialog_Show(playerid, "LivePlatform", DIALOG_STYLE_LIST, ""HopePride"HopePride Roleplay "WHITE"- Live Streaming",
		"YouTube\nTikTok", "Pilih", "Batal");
	return 1;
}

Dialog:LivePlatform(playerid, response, listitem, inputtext[])
{
	#pragma unused inputtext

	if(!response) return 1;

	if(listitem == 0) LivePlatform[playerid] = LIVE_PLATFORM_YOUTUBE;
	else if(listitem == 1) LivePlatform[playerid] = LIVE_PLATFORM_TIKTOK;
	else return 1;

	static caption[192];
	format(caption, sizeof(caption), "Kamu memilih "YELLOW"%s"WHITE".\n\nMasukkan nama akun %s kamu (tanpa @):",
		(LivePlatform[playerid] == LIVE_PLATFORM_YOUTUBE) ? ("YouTube") : ("TikTok"),
		(LivePlatform[playerid] == LIVE_PLATFORM_YOUTUBE) ? ("YouTube") : ("TikTok"));

	Dialog_Show(playerid, "LiveName", DIALOG_STYLE_INPUT, ""HopePride"HopePride Roleplay "WHITE"- Live Streaming", caption, "Mulai Live", "Batal");
	return 1;
}

Dialog:LiveName(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem

	if(!response) return 1;

	if(isnull(inputtext))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Nama sosmed tidak boleh kosong.");
		return 1;
	}

	static name[LIVE_NAME_SIZE];
	strcopy(name, inputtext, sizeof(name));

	if(name[0] == '@') strdel(name, 0, 1);

	if(isnull(name))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Nama sosmed tidak valid.");
		return 1;
	}

	LiveActive[playerid] = true;
	LiveActivePlatform[playerid] = LivePlatform[playerid];
	strcopy(LiveName[playerid], name, LIVE_NAME_SIZE);

	// agar /livestream lama juga menampilkan player ini
	AccountData[playerid][pLivestreamMode] = true;
	format(AccountData[playerid][pLivestreamTitle], 144, "%s: %s",
		(LiveActivePlatform[playerid] == LIVE_PLATFORM_YOUTUBE) ? ("YouTube") : ("TikTok"),
		LiveName[playerid]);

	Live_UpdateLabel(playerid);

	SendClientMessageToAllEx(Y_SERVER, "[LIVE] "YELLOW"%s "WHITE"sedang live streaming di "RED"%s "WHITE"sebagai "YELLOW"%s"WHITE". Ketik "YELLOW"'/livestream' "WHITE"untuk melihat.",
		GetName(playerid),
		(LiveActivePlatform[playerid] == LIVE_PLATFORM_YOUTUBE) ? ("YouTube") : ("TikTok"),
		LiveName[playerid]);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Kamu sekarang live! Label live tampil di atas kepalamu.");
	return 1;
}
