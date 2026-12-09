new PlayerInjuredTimer[MAX_PLAYERS];

Spawn_SetInjured(playerid, bool:resetTime = true)
{
    PlayerData[playerid][pInjured] = true;
    if(resetTime)
    {
        PlayerData[playerid][pInjuredTime] = 180;
    }

    if(IsPlayerInAnyVehicle(playerid))
    {
        RemovePlayerFromVehicle(playerid);
    }

    SetPlayerHealth(playerid, 25.0);
    TogglePlayerControllable(playerid, false);
    ApplyAnimation(playerid, "CRACK", "crckdeth2", 4.1, true, false, false, true, 0, SYNC_ALL);
    Nametag_Update(playerid);
    Account_SaveCharacter(playerid);

    if(PlayerInjuredTimer[playerid] != 0) KillTimer(PlayerInjuredTimer[playerid]);
    PlayerInjuredTimer[playerid] = SetTimerEx("OnPlayerInjuredTick", 1000, true, "i", playerid);

    new str[160];
    format(str, sizeof(str), "[INJURED] Character kamu dalam kondisi pingsan! Tunggu bantuan medis atau tunggu %d detik untuk /acceptdeath.", PlayerData[playerid][pInjuredTime]);
    SendClientMessage(playerid, COLOR_RED, str);
    return 1;
}

Spawn_RevivePlayer(playerid)
{
    PlayerData[playerid][pInjured] = false;
    PlayerData[playerid][pInjuredTime] = 0;

    if(PlayerInjuredTimer[playerid] != 0)
    {
        KillTimer(PlayerInjuredTimer[playerid]);
        PlayerInjuredTimer[playerid] = 0;
    }

    TogglePlayerControllable(playerid, true);
    ClearAnimations(playerid, SYNC_ALL);
    SetPlayerHealth(playerid, 100.0);
    Nametag_Update(playerid);
    Account_SaveCharacter(playerid);
    return 1;
}

forward OnPlayerInjuredTick(playerid);
public OnPlayerInjuredTick(playerid)
{
    if(!IsPlayerConnected(playerid) || !PlayerData[playerid][pLogged] || !PlayerData[playerid][pInjured])
    {
        if(PlayerInjuredTimer[playerid] != 0)
        {
            KillTimer(PlayerInjuredTimer[playerid]);
            PlayerInjuredTimer[playerid] = 0;
        }
        return 0;
    }

    if(!IsPlayerInAnyVehicle(playerid) && GetPlayerAnimationIndex(playerid) == 0)
    {
        ApplyAnimation(playerid, "CRACK", "crckdeth2", 4.1, true, false, false, true, 0, SYNC_ALL);
    }

    if(PlayerData[playerid][pInjuredTime] > 0)
    {
        PlayerData[playerid][pInjuredTime]--;

        new str[96];
        format(str, sizeof(str), "~r~INJURED~n~~w~Tunggu Medis atau ~y~/acceptdeath ~w~dalam ~r~%d ~w~detik", PlayerData[playerid][pInjuredTime]);
        GameTextForPlayer(playerid, str, 1100, 3);

        if(PlayerData[playerid][pInjuredTime] == 0)
        {
            SendClientMessage(playerid, COLOR_YELLOW, "[INJURED] Waktu tunggu habis! Ketik /acceptdeath untuk respawn ke Hospital.");
        }
    }
    else
    {
        GameTextForPlayer(playerid, "~r~INJURED~n~~w~Ketik ~y~/acceptdeath ~w~untuk respawn ke Hospital", 1100, 3);
    }
    return 1;
}

CMD:acceptdeath(playerid, params[])
{
    CheckLogged(playerid);

    if(!PlayerData[playerid][pInjured])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Character kamu tidak sedang dalam kondisi injured.");

    if(PlayerData[playerid][pInjuredTime] > 0)
    {
        new str[128];
        format(str, sizeof(str), "[ERROR] Kamu masih harus menunggu %d detik lagi sebelum bisa menggunakan /acceptdeath.", PlayerData[playerid][pInjuredTime]);
        return SendClientMessage(playerid, COLOR_RED, str);
    }

    Spawn_RevivePlayer(playerid);
    SetPlayerPos(playerid, 1177.96, -1323.22, 14.08);
    SetPlayerFacingAngle(playerid, 270.0);
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    Account_SaveCharacter(playerid);

    SendClientMessage(playerid, COLOR_GREEN, "[HOSPITAL] Kamu telah mendapatkan perawatan darurat di All Saints General Hospital.");
    return 1;
}
