new PlayerIdleTimer[MAX_PLAYERS];
new PlayerIdleSeconds[MAX_PLAYERS];

public OnPlayerConnect(playerid)
{
    Account_ResetData(playerid);
    PlayerIdleSeconds[playerid] = 0;

    TogglePlayerSpectating(playerid, true);
    Account_CheckUCP(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    if(PlayerIdleTimer[playerid] != 0)
    {
        KillTimer(PlayerIdleTimer[playerid]);
        PlayerIdleTimer[playerid] = 0;
    }

    if(PlayerInjuredTimer[playerid] != 0)
    {
        KillTimer(PlayerInjuredTimer[playerid]);
        PlayerInjuredTimer[playerid] = 0;
    }

    Leveling_StopTimer(playerid);
    Nametag_Destroy(playerid);
    Account_SaveCharacter(playerid);
    Account_ResetData(playerid);
    return 1;
}

public OnPlayerSpawn(playerid)
{
    if(!PlayerData[playerid][pLogged]) return Kick(playerid);

    PlayerIdleSeconds[playerid] = 0;
    if(PlayerIdleTimer[playerid] == 0)
        PlayerIdleTimer[playerid] = SetTimerEx("OnPlayerIdleCheck", 1000, true, "i", playerid);

    Leveling_StartTimer(playerid);
    SetPlayerSkin(playerid, PlayerData[playerid][pSkin]);
    SetPlayerHealth(playerid, PlayerData[playerid][pHealth]);
    SetPlayerArmour(playerid, PlayerData[playerid][pArmor]);
    SetPlayerInterior(playerid, PlayerData[playerid][pInterior]);
    SetPlayerVirtualWorld(playerid, PlayerData[playerid][pVirtualWorld]);
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, PlayerData[playerid][pMoney]);
    Nametag_Create(playerid);

    if(PlayerData[playerid][pInjured])
    {
        Spawn_SetInjured(playerid, false);
    }
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    if(!PlayerData[playerid][pLogged]) return 0;

    GetPlayerPos(playerid, PlayerData[playerid][pPosX], PlayerData[playerid][pPosY], PlayerData[playerid][pPosZ]);
    GetPlayerFacingAngle(playerid, PlayerData[playerid][pPosA]);
    PlayerData[playerid][pInterior] = GetPlayerInterior(playerid);
    PlayerData[playerid][pVirtualWorld] = GetPlayerVirtualWorld(playerid);
    PlayerData[playerid][pInjured] = true;
    PlayerData[playerid][pInjuredTime] = 180;

    SetSpawnInfo(playerid, NO_TEAM, PlayerData[playerid][pSkin], PlayerData[playerid][pPosX], PlayerData[playerid][pPosY], PlayerData[playerid][pPosZ], PlayerData[playerid][pPosA], WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
    return 1;
}

public OnPlayerText(playerid, text[])
{
    if(!PlayerData[playerid][pLogged]) return 0;

    PlayerIdleSeconds[playerid] = 0;

    if(!IsPlayerInAnyVehicle(playerid))
    {
        new time = strlen(text) * 100;
        if(time < 1000) time = 1000;
        if(time > 4000) time = 4000;
        ApplyAnimation(playerid, "PED", "IDLE_chat", 4.1, false, true, true, false, time, SYNC_ALL);
    }

    new str[160];
    format(str, sizeof(str), "%s said: %s", ReturnRPName(playerid), text);
    ProxDetector(20.0, playerid, str, COLOR_WHITE, COLOR_WHITE, COLOR_GREY, COLOR_GREY, COLOR_GREY);
    return 0;
}

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(PlayerData[playerid][pLogged])
    {
        PlayerIdleSeconds[playerid] = 0;
    }
    return 1;
}

forward OnPlayerIdleCheck(playerid);
public OnPlayerIdleCheck(playerid)
{
    if(!IsPlayerConnected(playerid) || !PlayerData[playerid][pLogged])
    {
        if(PlayerIdleTimer[playerid] != 0)
        {
            KillTimer(PlayerIdleTimer[playerid]);
            PlayerIdleTimer[playerid] = 0;
        }
        return 0;
    }

    new keys, updown, leftright;
    GetPlayerKeys(playerid, keys, updown, leftright);

    if(keys != 0 || updown != 0 || leftright != 0 || IsPlayerInAnyVehicle(playerid) || GetPlayerSpecialAction(playerid) != SPECIAL_ACTION_NONE)
    {
        PlayerIdleSeconds[playerid] = 0;
        return 1;
    }

    PlayerIdleSeconds[playerid]++;

    if(PlayerIdleSeconds[playerid] >= 15)
    {
        PlayerIdleSeconds[playerid] = 0;

        switch(random(4))
        {
            case 0: ApplyAnimation(playerid, "PLAYIDLES", "stretch", 4.1, false, false, false, false, 0, SYNC_ALL);
            case 1: ApplyAnimation(playerid, "PLAYIDLES", "time", 4.1, false, false, false, false, 0, SYNC_ALL);
            case 2: ApplyAnimation(playerid, "PLAYIDLES", "shldr", 4.1, false, false, false, false, 0, SYNC_ALL);
            case 3: ApplyAnimation(playerid, "PLAYIDLES", "strleg", 4.1, false, false, false, false, 0, SYNC_ALL);
        }
    }
    return 1;
}

public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
    if(result == -1)
    {
        new suggestion[32], str[144];
        if(GetClosestCommand(cmd, suggestion))
        {
            format(str, sizeof(str), "[ERROR] Unknown command '/%s'. Did you mean '/%s'?", cmd, suggestion);
            SendClientMessage(playerid, COLOR_RED, str);
        }
        else
        {
            format(str, sizeof(str), "[ERROR] Unknown command '/%s'. Type /help to view available commands.", cmd);
            SendClientMessage(playerid, COLOR_RED, str);
        }
        return 0;
    }
    return 1;
}
