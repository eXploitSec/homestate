new Text3D:PlayerNametag[MAX_PLAYERS] = {Text3D:INVALID_3DTEXT_ID, ...};

Nametag_Create(playerid)
{
    Nametag_Destroy(playerid);

    PlayerNametag[playerid] = CreateDynamic3DTextLabel(
        "Loading...",
        COLOR_WHITE,
        0.0, 0.0, 0.28,
        15.0,
        .attachedplayer = playerid,
        .testlos = 1
    );

    Nametag_Update(playerid);
    return 1;
}

Nametag_Update(playerid)
{
    if(PlayerNametag[playerid] == Text3D:INVALID_3DTEXT_ID) return 0;

    new str[128];
    if(PlayerData[playerid][pAdminDuty])
    {
        format(str, sizeof(str), "{FF4747}[ADMIN] %s (%d)", UCPData[playerid][uName], playerid);
    }
    else if(PlayerData[playerid][pInjured])
    {
        format(str, sizeof(str), "{FF4747}[INJURED]\n{FFFFFF}%s (%d)", ReturnRPName(playerid), playerid);
    }
    else
    {
        format(str, sizeof(str), "{FFFFFF}%s (%d)", ReturnRPName(playerid), playerid);
    }

    UpdateDynamic3DTextLabelText(PlayerNametag[playerid], COLOR_WHITE, str);
    return 1;
}

Nametag_Destroy(playerid)
{
    if(PlayerNametag[playerid] != Text3D:INVALID_3DTEXT_ID)
    {
        DestroyDynamic3DTextLabel(PlayerNametag[playerid]);
        PlayerNametag[playerid] = Text3D:INVALID_3DTEXT_ID;
    }
    return 1;
}
