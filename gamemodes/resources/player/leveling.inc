new PlayerLevelingTimer[MAX_PLAYERS];

Leveling_StartTimer(playerid)
{
    if(!IsPlayerConnected(playerid) || !PlayerData[playerid][pLogged]) return 0;

    if(PlayerLevelingTimer[playerid] != 0)
        KillTimer(PlayerLevelingTimer[playerid]);

    PlayerLevelingTimer[playerid] = SetTimerEx("OnPlayerLevelingTick", 60000, true, "i", playerid);
    return 1;
}

Leveling_StopTimer(playerid)
{
    if(PlayerLevelingTimer[playerid] != 0)
    {
        KillTimer(PlayerLevelingTimer[playerid]);
        PlayerLevelingTimer[playerid] = 0;
    }
    return 1;
}

forward OnPlayerLevelingTick(playerid);
public OnPlayerLevelingTick(playerid)
{
    if(!IsPlayerConnected(playerid) || !PlayerData[playerid][pLogged])
    {
        Leveling_StopTimer(playerid);
        return 0;
    }

    // Only count active play sessions; spectating, injured, or AFK players do not progress.
    if(IsPlayerInAnyVehicle(playerid) || GetPlayerSpecialAction(playerid) != SPECIAL_ACTION_NONE)
        return 1;

    PlayerData[playerid][pPlayMinutes]++;
    if(PlayerData[playerid][pPlayMinutes] >= 60)
    {
        PlayerData[playerid][pPlayMinutes] = 0;
        PlayerData[playerid][pLevel]++;
        SetPlayerScore(playerid, PlayerData[playerid][pLevel]);

        new message[128];
        format(message, sizeof(message), "[LEVEL] Selamat! Character kamu naik ke level %d.", PlayerData[playerid][pLevel]);
        SendClientMessage(playerid, COLOR_GREEN, message);
    }

    Account_SaveCharacter(playerid);
    return 1;
}
