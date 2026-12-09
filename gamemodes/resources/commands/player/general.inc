CMD:stats(playerid, params[])
{
    CheckLogged(playerid);

    new genderStr[16];
    format(genderStr, sizeof(genderStr), (PlayerData[playerid][pGender] == 1) ? ("Male") : ("Female"));

    new str[512];
    format(str, sizeof(str),
        "{FFFF00}Category\t{FFFF00}Character Info\n"\
        "{FFFFFF}Character Name\t{FFFFFF}%s\n"\
        "{FFFFFF}UCP Account\t{FFFFFF}%s\n"\
        "{FFFFFF}Gender\t{FFFFFF}%s\n"\
        "{FFFFFF}Date of Birth\t{FFFFFF}%s\n"\
        "{FFFFFF}Height / Weight\t{FFFFFF}%d cm / %d kg\n"\
        "{FFFFFF}Level / Playtime\t{FFFFFF}Level %d (%d / 60 Menit)\n"\
        "{FFFFFF}Cash Money\t{33AA33}%s\n"\
        "{FFFFFF}Bank Balance\t{33AA33}%s",
        PlayerData[playerid][pName],
        UCPData[playerid][uName],
        genderStr,
        PlayerData[playerid][pBirthDate],
        PlayerData[playerid][pHeight], PlayerData[playerid][pWeight],
        PlayerData[playerid][pLevel], PlayerData[playerid][pPlayMinutes],
        FormatMoney(PlayerData[playerid][pMoney]),
        FormatMoney(PlayerData[playerid][pBank])
    );

    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Character Statistics", str, "Close", "");
    return 1;
}

CMD:id(playerid, params[])
{
    CheckLogged(playerid);

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, COLOR_GREY, "Usage: /id [Player ID/Name]");

    if(!IsPlayerConnected(targetid) || !PlayerData[targetid][pLogged])
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Player tidak ditemukan atau sedang offline.");

    new genderStr[16];
    format(genderStr, sizeof(genderStr), (PlayerData[targetid][pGender] == 1) ? ("Male") : ("Female"));

    new str[350];
    format(str, sizeof(str),
        "{FFFF00}Category\t{FFFF00}Citizen ID Card\n"\
        "{FFFFFF}Citizen ID\t{FFFFFF}#%05d\n"\
        "{FFFFFF}Full Name\t{FFFFFF}%s\n"\
        "{FFFFFF}Gender\t{FFFFFF}%s\n"\
        "{FFFFFF}Date of Birth\t{FFFFFF}%s\n"\
        "{FFFFFF}Height / Weight\t{FFFFFF}%d cm / %d kg",
        PlayerData[targetid][pID],
        ReturnRPName(targetid),
        genderStr,
        PlayerData[targetid][pBirthDate],
        PlayerData[targetid][pHeight], PlayerData[targetid][pWeight]
    );

    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Citizen ID Card", str, "Close", "");
    return 1;
}

CMD:time(playerid, params[])
{
    CheckLogged(playerid);

    if(!IsPlayerInAnyVehicle(playerid))
        ApplyAnimation(playerid, "COP_AMBIENT", "Coplook_watch", 4.1, false, false, false, false, 0, SYNC_ALL);

    new hour, minute, second;
    gettime(hour, minute, second);

    new str[144];
    format(str, sizeof(str), "* %s mengangkat pergelangan tangannya dan melihat jam.", ReturnRPName(playerid));
    ProxDetector(15.0, playerid, str, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

    format(str, sizeof(str), "[TIME] Server time saat ini: %02d:%02d:%02d WIB", hour, minute, second);
    SendClientMessage(playerid, COLOR_YELLOW, str);
    return 1;
}

CMD:stopanim(playerid, params[])
{
    CheckLogged(playerid);

    if(IsPlayerInAnyVehicle(playerid))
        return SendClientMessage(playerid, COLOR_RED, "[ERROR] Tidak bisa stop anim saat berada di dalam vehicle.");

    ClearAnimations(playerid, SYNC_ALL);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    return 1;
}
alias:stopanim("sa");

CMD:report(playerid, params[])
{
    CheckLogged(playerid);

    if(isnull(params))
        return SendClientMessage(playerid, COLOR_GREY, "Usage: /report [keluhan atau laporan]");

    new count = 0, str[160];
    format(str, sizeof(str), "[REPORT] %s [%d]: %s", ReturnRPName(playerid), playerid, params);

    foreach(new i : Player)
    {
        if(PlayerData[i][pLogged] && UCPData[i][uAdmin] > ADMIN_NONE)
        {
            SendClientMessage(i, COLOR_RED, str);
            count++;
        }
    }

    if(count == 0)
        return SendClientMessage(playerid, COLOR_GREY, "[REPORT] Belum ada staff yang sedang online saat ini.");

    SendClientMessage(playerid, COLOR_GREEN, "[REPORT] Report kamu sudah terkirim ke staff yang online.");
    return 1;
}

CMD:admins(playerid, params[])
{
    CheckLogged(playerid);

    new count = 0, str[512], line[128];
    strcat(str, ""EMBED_YELLOW"ID & Name\t"EMBED_YELLOW"Rank\t"EMBED_YELLOW"Duty Status\n");

    foreach(new i : Player)
    {
        if(PlayerData[i][pLogged] && UCPData[i][uAdmin] > ADMIN_NONE)
        {
            format(line, sizeof(line), ""EMBED_WHITE"[%d] %s\t"EMBED_YELLOW"Admin Lv.%d\t%s\n",
                i,
                PlayerData[i][pName],
                UCPData[i][uAdmin],
                PlayerData[i][pAdminDuty] ? (""EMBED_GREEN"ON DUTY") : (""EMBED_GREY"OFF DUTY")
            );
            strcat(str, line);
            count++;
        }
    }

    if(count == 0)
        return SendClientMessage(playerid, COLOR_GREY, "Tidak ada staff yang sedang online saat ini.");

    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Online Staff List", str, "Close", "");
    return 1;
}

CMD:help(playerid, params[])
{
    CheckLogged(playerid);

    new str[900];
    strcat(str, ""EMBED_YELLOW"Command\t"EMBED_YELLOW"Description\n");
    strcat(str, ""EMBED_WHITE"/me [action]\t"EMBED_GREY"Menjelaskan aksi fisik character\n");
    strcat(str, ""EMBED_WHITE"/do [situation]\t"EMBED_GREY"Menjelaskan kondisi sekitar (RP)\n");
    strcat(str, ""EMBED_WHITE"/s [text]\t"EMBED_GREY"Berteriak dengan radius luas\n");
    strcat(str, ""EMBED_WHITE"/low [text]\t"EMBED_GREY"Berbisik dengan radius dekat\n");
    strcat(str, ""EMBED_WHITE"/b [text]\t"EMBED_GREY"Local OOC chat\n");
    strcat(str, ""EMBED_WHITE"/pm [id] [text]\t"EMBED_GREY"Private message OOC ke player\n");
    strcat(str, ""EMBED_WHITE"/stats\t"EMBED_GREY"Melihat detail statistik character\n");
    strcat(str, ""EMBED_WHITE"/id [id]\t"EMBED_GREY"Melihat kartu identitas player\n");
    strcat(str, ""EMBED_WHITE"/time\t"EMBED_GREY"Mengecek jam server saat ini\n");
    strcat(str, ""EMBED_WHITE"/stopanim (/sa)\t"EMBED_GREY"Menghentikan gerakan animasi\n");
    strcat(str, ""EMBED_WHITE"/balance\t"EMBED_GREY"Melihat saldo bank dan uang tunai\n");
    strcat(str, ""EMBED_WHITE"/deposit [jumlah]\t"EMBED_GREY"Menyetor uang tunai ke bank\n");
    strcat(str, ""EMBED_WHITE"/withdraw [jumlah]\t"EMBED_GREY"Menarik uang dari bank\n");
    strcat(str, ""EMBED_WHITE"/pay [id] [jumlah]\t"EMBED_GREY"Memberikan uang tunai ke player\n");
    strcat(str, ""EMBED_WHITE"/showid [id]\t"EMBED_GREY"Menunjukkan ID Card ke player\n");
    strcat(str, ""EMBED_WHITE"/frisk [id]\t"EMBED_GREY"Menggeledah barang bawaan player\n");
    strcat(str, ""EMBED_WHITE"/report [text]\t"EMBED_GREY"Mengirim laporan ke staff online");

    ShowPlayerDialog(playerid, DIALOG_UNUSED, DIALOG_STYLE_TABLIST_HEADERS, "Basic Commands Help", str, "Close", "");
    return 1;
}
