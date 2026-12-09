CMD:me(playerid, params[])
{
    CheckLogged(playerid);
    if(isnull(params)) return SendClientMessage(playerid, COLOR_GREY, "Usage: /me [action]");

    new str[160];
    format(str, sizeof(str), "* %s %s", ReturnRPName(playerid), params);
    ProxDetector(20.0, playerid, str, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
    return 1;
}

CMD:do(playerid, params[])
{
    CheckLogged(playerid);
    if(isnull(params)) return SendClientMessage(playerid, COLOR_GREY, "Usage: /do [situation]");

    new str[160];
    format(str, sizeof(str), "* %s (( %s ))", params, ReturnRPName(playerid));
    ProxDetector(20.0, playerid, str, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
    return 1;
}

CMD:s(playerid, params[])
{
    CheckLogged(playerid);
    if(isnull(params)) return SendClientMessage(playerid, COLOR_GREY, "Usage: /s [shout text]");

    if(!IsPlayerInAnyVehicle(playerid))
        ApplyAnimation(playerid, "ON_LOOKERS", "shout_01", 4.1, false, false, false, false, 1500, SYNC_ALL);

    new str[160];
    format(str, sizeof(str), "%s shouts: %s!!", ReturnRPName(playerid), params);
    ProxDetector(40.0, playerid, str, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_GREY, COLOR_GREY);
    return 1;
}
alias:s("shout");

CMD:low(playerid, params[])
{
    CheckLogged(playerid);
    if(isnull(params)) return SendClientMessage(playerid, COLOR_GREY, "Usage: /low [whisper text]");

    if(!IsPlayerInAnyVehicle(playerid))
        ApplyAnimation(playerid, "PED", "IDLE_chat", 4.1, false, true, true, false, 1200, SYNC_ALL);

    new str[160];
    format(str, sizeof(str), "%s whispers: %s", ReturnRPName(playerid), params);
    ProxDetector(5.0, playerid, str, COLOR_GREY, COLOR_GREY, COLOR_GREY, COLOR_GREY, COLOR_GREY);
    return 1;
}
alias:low("l");

CMD:b(playerid, params[])
{
    CheckLogged(playerid);
    if(isnull(params)) return SendClientMessage(playerid, COLOR_GREY, "Usage: /b [local OOC text]");

    new str[160];
    format(str, sizeof(str), "(( [%d] %s: %s ))", playerid, ReturnRPName(playerid), params);
    ProxDetector(15.0, playerid, str, COLOR_OOC, COLOR_OOC, COLOR_OOC, COLOR_OOC, COLOR_OOC);
    return 1;
}

CMD:pm(playerid, params[])
{
    CheckLogged(playerid);

    new targetid, msg[128];
    if(sscanf(params, "us[128]", targetid, msg))
        return SendClientMessage(playerid, COLOR_GREY, "Usage: /pm [Player ID/Name] [message]");

    if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogged])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Player tidak ditemukan atau belum login.");

    if(targetid == playerid)
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Kamu tidak bisa mengirim PM ke diri sendiri.");

    new str[160];
    format(str, sizeof(str), "(( PM sent to %s [%d]: %s ))", ReturnRPName(targetid), targetid, msg);
    SendClientMessage(playerid, COLOR_YELLOW, str);

    format(str, sizeof(str), "(( PM from %s [%d]: %s ))", ReturnRPName(playerid), playerid, msg);
    SendClientMessage(targetid, COLOR_YELLOW, str);
    return 1;
}
