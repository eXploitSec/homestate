CMD:revive(playerid, params[])
{
    CheckLogged(playerid);
    CheckAdmin(playerid, ADMIN_SENIOR);

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, COLOR_GREY, "Usage: /revive [Player ID/Name]");

    if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogged])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Player tidak ditemukan atau belum login.");

    Spawn_RevivePlayer(targetid);

    new str[128];
    format(str, sizeof(str), "[ADMIN] Kamu telah memulihkan kondisi %s [%d].", ReturnRPName(targetid), targetid);
    SendClientMessage(playerid, COLOR_GREEN, str);

    format(str, sizeof(str), "[ADMIN] Kondisi health kamu telah dipulihkan oleh Staff %s.", UCPData[playerid][uName]);
    SendClientMessage(targetid, COLOR_YELLOW, str);
    return 1;
}
