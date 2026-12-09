CMD:balance(playerid, params[])
{
    CheckLogged(playerid);

    new message[128];
    format(message, sizeof(message), "[BANK] Saldo bank: %s | Uang tunai: %s",
        FormatMoney(PlayerData[playerid][pBank]),
        FormatMoney(PlayerData[playerid][pMoney])
    );
    SendClientMessage(playerid, COLOR_GREEN, message);
    return 1;
}

CMD:deposit(playerid, params[])
{
    CheckLogged(playerid);

    new amount;
    if(sscanf(params, "d", amount))
        return SendClientMessage(playerid, COLOR_GREY, "Penggunaan: /deposit [jumlah]");

    if(amount < 1 || amount > PlayerData[playerid][pMoney])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Jumlah tidak valid atau uang tunai tidak mencukupi.");

    if(PlayerData[playerid][pBank] > 2147483647 - amount)
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Saldo bank mencapai batas maksimum.");

    PlayerData[playerid][pMoney] -= amount;
    PlayerData[playerid][pBank] += amount;
    GivePlayerMoney(playerid, -amount);
    Account_SaveCharacter(playerid);

    new message[128];
    format(message, sizeof(message), "[BANK] Berhasil menyetor %s. Saldo bank sekarang: %s.",
        FormatMoney(amount), FormatMoney(PlayerData[playerid][pBank]));
    SendClientMessage(playerid, COLOR_GREEN, message);
    return 1;
}

CMD:withdraw(playerid, params[])
{
    CheckLogged(playerid);

    new amount;
    if(sscanf(params, "d", amount))
        return SendClientMessage(playerid, COLOR_GREY, "Penggunaan: /withdraw [jumlah]");

    if(amount < 1 || amount > PlayerData[playerid][pBank])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Jumlah tidak valid atau saldo bank tidak mencukupi.");

    if(PlayerData[playerid][pMoney] > 2147483647 - amount)
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Uang tunai mencapai batas maksimum.");

    PlayerData[playerid][pBank] -= amount;
    PlayerData[playerid][pMoney] += amount;
    GivePlayerMoney(playerid, amount);
    Account_SaveCharacter(playerid);

    new message[128];
    format(message, sizeof(message), "[BANK] Berhasil menarik %s. Saldo bank sekarang: %s.",
        FormatMoney(amount), FormatMoney(PlayerData[playerid][pBank]));
    SendClientMessage(playerid, COLOR_GREEN, message);
    return 1;
}
