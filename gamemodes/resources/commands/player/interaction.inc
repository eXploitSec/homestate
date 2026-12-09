CMD:pay(playerid, params[])
{
    CheckLogged(playerid);

    new targetid, amount;
    if(sscanf(params, "ud", targetid, amount))
        return SendClientMessage(playerid, COLOR_GREY, "Penggunaan: /pay [ID/Nama] [jumlah]");

    if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogged])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Pemain tidak ditemukan.");

    if(targetid == playerid)
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Anda tidak bisa memberikan uang ke diri sendiri.");

    if(amount < 1 || amount > PlayerData[playerid][pMoney])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Jumlah uang tidak valid atau uang tunai Anda tidak mencukupi.");

    if(PlayerData[targetid][pMoney] > 2147483647 - amount)
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Uang tunai penerima mencapai batas maksimum.");

    new Float:tx, Float:ty, Float:tz;
    GetPlayerPos(targetid, tx, ty, tz);
    if(!IsPlayerInRangeOfPoint(playerid, 5.0, tx, ty, tz)
        || GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid)
        || GetPlayerInterior(playerid) != GetPlayerInterior(targetid))
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Anda terlalu jauh dari pemain tersebut.");

    if(!IsPlayerInAnyVehicle(playerid))
        ApplyAnimation(playerid, "DEALER", "shop_pay", 4.1, false, false, false, false, 0, SYNC_ALL);

    if(!IsPlayerInAnyVehicle(targetid))
        ApplyAnimation(targetid, "DEALER", "shop_pay", 4.1, false, false, false, false, 0, SYNC_ALL);

    PlayerData[playerid][pMoney] -= amount;
    PlayerData[targetid][pMoney] += amount;

    GivePlayerMoney(playerid, -amount);
    GivePlayerMoney(targetid, amount);
    Account_SaveCharacter(playerid);
    Account_SaveCharacter(targetid);

    new str[144];
    format(str, sizeof(str), "* %s mengambil sejumlah uang dan memberikannya kepada %s.", ReturnRPName(playerid), ReturnRPName(targetid));
    ProxDetector(15.0, playerid, str, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

    format(str, sizeof(str), "[UANG] Anda memberikan %s kepada %s.", FormatMoney(amount), ReturnRPName(targetid));
    SendClientMessage(playerid, COLOR_GREEN, str);

    format(str, sizeof(str), "[UANG] Anda menerima %s dari %s.", FormatMoney(amount), ReturnRPName(playerid));
    SendClientMessage(targetid, COLOR_GREEN, str);
    return 1;
}

CMD:showid(playerid, params[])
{
    CheckLogged(playerid);

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, COLOR_GREY, "Penggunaan: /showid [ID/Nama]");

    if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogged])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Pemain tidak ditemukan.");

    if(targetid == playerid)
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Anda tidak bisa menunjukkan ID kepada diri sendiri.");

    new Float:tx, Float:ty, Float:tz;
    GetPlayerPos(targetid, tx, ty, tz);
    if(!IsPlayerInRangeOfPoint(playerid, 5.0, tx, ty, tz)
        || GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid)
        || GetPlayerInterior(playerid) != GetPlayerInterior(targetid))
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Anda terlalu jauh dari pemain tersebut.");

    if(!IsPlayerInAnyVehicle(playerid))
        ApplyAnimation(playerid, "GANGS", "prtial_gngtlkB", 4.1, false, false, false, false, 0, SYNC_ALL);

    new genderStr[16];
    format(genderStr, sizeof(genderStr), (PlayerData[playerid][pGender] == 1) ? ("Laki-laki") : ("Perempuan"));

    new str[256];
    format(str, sizeof(str), "* %s mengeluarkan kartu identitasnya dan menunjukkannya kepada %s.", ReturnRPName(playerid), ReturnRPName(targetid));
    ProxDetector(15.0, playerid, str, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

    format(str, sizeof(str),
        ""EMBED_YELLOW"Informasi\t"EMBED_YELLOW"Data Warga\n"\
        ""EMBED_WHITE"Nomor ID Warga\t"EMBED_WHITE"#%05d\n"\
        ""EMBED_WHITE"Nama Lengkap\t"EMBED_WHITE"%s\n"\
        ""EMBED_WHITE"Jenis Kelamin\t"EMBED_WHITE"%s\n"\
        ""EMBED_WHITE"Usia Kota (Level)\t"EMBED_WHITE"%d Tahun",
        PlayerData[playerid][pID],
        ReturnRPName(playerid),
        genderStr,
        PlayerData[playerid][pLevel]
    );

    ShowPlayerDialog(targetid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Kartu Identitas Warga", str, "Tutup", "");
    return 1;
}

CMD:frisk(playerid, params[])
{
    CheckLogged(playerid);

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, COLOR_GREY, "Penggunaan: /frisk [ID/Nama]");

    if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogged])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Pemain tidak ditemukan.");

    if(targetid == playerid)
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Anda tidak bisa menggeledah diri sendiri.");

    if(IsPlayerInAnyVehicle(playerid) || IsPlayerInAnyVehicle(targetid))
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Penggeledahan tidak bisa dilakukan di dalam kendaraan.");

    new Float:tx, Float:ty, Float:tz;
    GetPlayerPos(targetid, tx, ty, tz);
    if(!IsPlayerInRangeOfPoint(playerid, 3.0, tx, ty, tz)
        || GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid)
        || GetPlayerInterior(playerid) != GetPlayerInterior(targetid))
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Anda terlalu jauh dari pemain tersebut.");

    ApplyAnimation(playerid, "POLICE", "plc_drgbst_01", 4.1, false, false, false, false, 0, SYNC_ALL);

    new str[256];
    format(str, sizeof(str), "* %s memeriksa seluruh bagian tubuh %s dari atas hingga bawah.", ReturnRPName(playerid), ReturnRPName(targetid));
    ProxDetector(15.0, playerid, str, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

    format(str, sizeof(str),
        ""EMBED_YELLOW"Barang Bawaan\t"EMBED_YELLOW"Jumlah\n"\
        ""EMBED_WHITE"Uang Tunai\t"EMBED_GREEN"%s",
        FormatMoney(PlayerData[targetid][pMoney])
    );

    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Hasil Penggeledahan", str, "Tutup", "");
    return 1;
}
