new UCP_CharNames[MAX_PLAYERS][MAX_UCP_CHARACTERS][MAX_PLAYER_NAME];

Account_ResetData(playerid)
{
    UCPData[playerid][uID] = 0;
    UCPData[playerid][uName][0] = '\0';
    UCPData[playerid][uDiscordID][0] = '\0';
    UCPData[playerid][uPassword][0] = '\0';
    UCPData[playerid][uVerifyCode][0] = '\0';
    UCPData[playerid][uVerified] = false;
    UCPData[playerid][uLogged] = false;
    UCPData[playerid][uAdmin] = 0;
    UCPData[playerid][uCharCount] = 0;

    for(new i = 0; i < MAX_UCP_CHARACTERS; i++)
    {
        UCPData[playerid][uCharIDs][i] = 0;
        UCP_CharNames[playerid][i][0] = '\0';
    }

    PlayerData[playerid][pID] = 0;
    PlayerData[playerid][pName][0] = '\0';
    PlayerData[playerid][pLogged] = false;
    PlayerData[playerid][pBirthDate][0] = '\0';
    PlayerData[playerid][pHeight] = 170;
    PlayerData[playerid][pWeight] = 65;
    PlayerData[playerid][pGender] = 1;
    PlayerData[playerid][pLevel] = 1;
    PlayerData[playerid][pPlayMinutes] = 0;
    PlayerData[playerid][pMoney] = 0;
    PlayerData[playerid][pBank] = 0;
    PlayerData[playerid][pSkin] = 299;
    PlayerData[playerid][pHealth] = 100.0;
    PlayerData[playerid][pArmor] = 0.0;
    PlayerData[playerid][pPosX] = 1642.45;
    PlayerData[playerid][pPosY] = -2333.54;
    PlayerData[playerid][pPosZ] = 13.54;
    PlayerData[playerid][pPosA] = 0.0;
    PlayerData[playerid][pInterior] = 0;
    PlayerData[playerid][pVirtualWorld] = 0;
    PlayerData[playerid][pAdminDuty] = false;
    PlayerData[playerid][pInjured] = false;
    PlayerData[playerid][pInjuredTime] = 0;
    return 1;
}


Account_CheckUCP(playerid)
{
    GetPlayerName(playerid, UCPData[playerid][uName], MAX_PLAYER_NAME);

    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM ucp_accounts WHERE ucp_name = '%e' LIMIT 1", UCPData[playerid][uName]);
    mysql_tquery(g_SQL, query, "OnUCPChecked", "i", playerid);
    return 1;
}

forward OnUCPChecked(playerid);
public OnUCPChecked(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    if(cache_num_rows() == 0)
    {
        SendClientMessage(playerid, COLOR_RED, "[UCP] Nama UCP tidak terdaftar! Silakan register terlebih dahulu melalui Bot Discord kami.");
        SetTimerEx("KickPlayerDelayed", 500, false, "i", playerid);
        return 1;
    }

    new verified;
    cache_get_value_name_int(0, "id", UCPData[playerid][uID]);
    cache_get_value_name(0, "discord_id", UCPData[playerid][uDiscordID], 25);
    cache_get_value_name(0, "password", UCPData[playerid][uPassword], 65);
    cache_get_value_name(0, "verify_code", UCPData[playerid][uVerifyCode], 10);
    cache_get_value_name_int(0, "is_verified", verified);
    cache_get_value_name_int(0, "admin", UCPData[playerid][uAdmin]);

    UCPData[playerid][uVerified] = (verified == 1);

    if(!UCPData[playerid][uVerified])
    {
        ShowPlayerDialog(playerid, DIALOG_UCP_VERIFY_KEY, DIALOG_STYLE_INPUT,
            "UCP Verification",
            ""EMBED_WHITE"Akun UCP kamu belum diaktivasi.\nSilakan masukkan "EMBED_YELLOW"Key Unik "EMBED_WHITE"yang dikirimkan oleh Bot Discord:",
            "Verify", "Quit"
        );
    }
    else
    {
        new str[220];
        format(str, sizeof(str), ""EMBED_WHITE"Welcome back, "EMBED_YELLOW"%s"EMBED_WHITE"!\nSilakan masukkan password UCP kamu untuk login:", UCPData[playerid][uName]);
        ShowPlayerDialog(playerid, DIALOG_UCP_LOGIN, DIALOG_STYLE_PASSWORD, "UCP Login", str, "Login", "Quit");
    }
    return 1;
}

forward OnUCPPasswordHashed(playerid);
public OnUCPPasswordHashed(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    new hash[65];
    bcrypt_get_hash(hash, sizeof(hash));
    format(UCPData[playerid][uPassword], 65, "%s", hash);
    UCPData[playerid][uVerified] = true;
    UCPData[playerid][uLogged] = true;

    new query[256];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE ucp_accounts SET password = '%e', is_verified = 1 WHERE id = %d", hash, UCPData[playerid][uID]);
    mysql_tquery(g_SQL, query);

    SendClientMessage(playerid, COLOR_GREEN, "[UCP] Akun UCP berhasil diverifikasi dan password telah disimpan!");
    Account_LoadCharacters(playerid);
    return 1;
}

forward OnUCPPasswordVerified(playerid, bool:success);
public OnUCPPasswordVerified(playerid, bool:success)
{
    if(!IsPlayerConnected(playerid)) return 0;

    if(!success)
    {
        ShowPlayerDialog(playerid, DIALOG_UCP_LOGIN, DIALOG_STYLE_PASSWORD,
            "UCP Login - Failed",
            ""EMBED_RED"Password yang kamu masukkan salah!\n"EMBED_WHITE"Silakan masukkan kembali password UCP kamu:",
            "Login", "Quit"
        );
        return 1;
    }

    UCPData[playerid][uLogged] = true;
    SendClientMessage(playerid, COLOR_GREEN, "[UCP] Berhasil login ke akun UCP.");
    Account_LoadCharacters(playerid);
    return 1;
}

Account_LoadCharacters(playerid)
{
    if(!IsPlayerConnected(playerid) || UCPData[playerid][uID] == 0) return 0;

    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "SELECT id, char_name FROM characters WHERE ucp_id = %d LIMIT %d", UCPData[playerid][uID], MAX_UCP_CHARACTERS);
    mysql_tquery(g_SQL, query, "OnCharactersLoaded", "i", playerid);
    return 1;
}

forward OnCharactersLoaded(playerid);
public OnCharactersLoaded(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    new rows = cache_num_rows();
    UCPData[playerid][uCharCount] = rows;

    new dialogStr[512], line[64];
    dialogStr[0] = '\0';
    for(new i = 0; i < MAX_UCP_CHARACTERS; i++)
    {
        if(i < rows)
        {
            cache_get_value_name_int(i, "id", UCPData[playerid][uCharIDs][i]);
            cache_get_value_name(i, "char_name", UCP_CharNames[playerid][i], MAX_PLAYER_NAME);
            format(line, sizeof(line), "%s\n", UCP_CharNames[playerid][i]);
        }
        else
        {
            UCPData[playerid][uCharIDs][i] = 0;
            UCP_CharNames[playerid][i][0] = '\0';
            format(line, sizeof(line), ""EMBED_GREEN"[+] Create New Character\n");
        }
        strcat(dialogStr, line);
    }

    ShowPlayerDialog(playerid, DIALOG_CHAR_SELECT, DIALOG_STYLE_LIST, "Character Selection", dialogStr, "Select", "Quit");
    return 1;
}

Account_SelectCharacter(playerid, slot)
{
    if(slot < 0 || slot >= MAX_UCP_CHARACTERS) return 0;

    new charId = UCPData[playerid][uCharIDs][slot];
    if(charId == 0) return 0;

    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM characters WHERE id = %d AND ucp_id = %d LIMIT 1", charId, UCPData[playerid][uID]);
    mysql_tquery(g_SQL, query, "OnCharacterDataLoaded", "i", playerid);
    return 1;
}

forward OnCharacterDataLoaded(playerid);
public OnCharacterDataLoaded(playerid)
{
    if(!IsPlayerConnected(playerid) || cache_num_rows() == 0) return 0;

    cache_get_value_name_int(0, "id", PlayerData[playerid][pID]);
    cache_get_value_name(0, "char_name", PlayerData[playerid][pName], MAX_PLAYER_NAME);
    cache_get_value_name(0, "birth_date", PlayerData[playerid][pBirthDate], 16);
    cache_get_value_name_int(0, "height", PlayerData[playerid][pHeight]);
    cache_get_value_name_int(0, "weight", PlayerData[playerid][pWeight]);
    cache_get_value_name_int(0, "gender", PlayerData[playerid][pGender]);
    cache_get_value_name_int(0, "level", PlayerData[playerid][pLevel]);
    cache_get_value_name_int(0, "play_minutes", PlayerData[playerid][pPlayMinutes]);
    cache_get_value_name_int(0, "money", PlayerData[playerid][pMoney]);
    cache_get_value_name_int(0, "bank", PlayerData[playerid][pBank]);
    cache_get_value_name_int(0, "skin", PlayerData[playerid][pSkin]);
    cache_get_value_name_float(0, "health", PlayerData[playerid][pHealth]);

    new injured;
    cache_get_value_name_int(0, "injured", injured);
    cache_get_value_name_int(0, "injured_time", PlayerData[playerid][pInjuredTime]);
    PlayerData[playerid][pInjured] = (injured == 1);

    cache_get_value_name_float(0, "armor", PlayerData[playerid][pArmor]);
    cache_get_value_name_float(0, "pos_x", PlayerData[playerid][pPosX]);
    cache_get_value_name_float(0, "pos_y", PlayerData[playerid][pPosY]);
    cache_get_value_name_float(0, "pos_z", PlayerData[playerid][pPosZ]);
    cache_get_value_name_float(0, "pos_a", PlayerData[playerid][pPosA]);
    cache_get_value_name_int(0, "interior", PlayerData[playerid][pInterior]);
    cache_get_value_name_int(0, "virtual_world", PlayerData[playerid][pVirtualWorld]);

    SetPlayerName(playerid, PlayerData[playerid][pName]);
    SetPlayerScore(playerid, PlayerData[playerid][pLevel]);
    PlayerData[playerid][pLogged] = true;

    SetSpawnInfo(playerid, NO_TEAM, PlayerData[playerid][pSkin], PlayerData[playerid][pPosX], PlayerData[playerid][pPosY], PlayerData[playerid][pPosZ], PlayerData[playerid][pPosA], WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
    TogglePlayerSpectating(playerid, false);
    SpawnPlayer(playerid);
    return 1;
}

Account_SaveCharacter(playerid)
{
    if(!PlayerData[playerid][pLogged] || PlayerData[playerid][pID] == 0) return 0;

    GetPlayerPos(playerid, PlayerData[playerid][pPosX], PlayerData[playerid][pPosY], PlayerData[playerid][pPosZ]);
    GetPlayerFacingAngle(playerid, PlayerData[playerid][pPosA]);
    GetPlayerHealth(playerid, PlayerData[playerid][pHealth]);
    GetPlayerArmour(playerid, PlayerData[playerid][pArmor]);
    PlayerData[playerid][pInterior] = GetPlayerInterior(playerid);
    PlayerData[playerid][pVirtualWorld] = GetPlayerVirtualWorld(playerid);

    new query[600];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE characters SET level=%d, play_minutes=%d, money=%d, bank=%d, skin=%d, health=%.2f, armor=%.2f, pos_x=%.4f, pos_y=%.4f, pos_z=%.4f, pos_a=%.4f, interior=%d, virtual_world=%d, injured=%d, injured_time=%d WHERE id=%d AND ucp_id=%d",
        PlayerData[playerid][pLevel], PlayerData[playerid][pPlayMinutes], PlayerData[playerid][pMoney], PlayerData[playerid][pBank], PlayerData[playerid][pSkin],
        PlayerData[playerid][pHealth], PlayerData[playerid][pArmor], PlayerData[playerid][pPosX], PlayerData[playerid][pPosY], PlayerData[playerid][pPosZ],
        PlayerData[playerid][pPosA], PlayerData[playerid][pInterior], PlayerData[playerid][pVirtualWorld],
        (PlayerData[playerid][pInjured] ? 1 : 0), PlayerData[playerid][pInjuredTime], PlayerData[playerid][pID], UCPData[playerid][uID]
    );
    mysql_tquery(g_SQL, query);
    return 1;
}

stock IsValidRPName(const name[])
{
    new len = strlen(name);
    if(len < 5 || len > 20) return 0;

    new underscore = 0;
    for(new i = 0; i < len; i++)
    {
        if(name[i] == '_')
        {
            if(i == 0 || i == len - 1) return 0;
            underscore++;
        }
        else if(!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z')))
        {
            return 0;
        }
    }
    return (underscore == 1);
}

stock IsValidBirthDate(const date[])
{
    new d, m, y;
    if(sscanf(date, "p</>ddd", d, m, y)) return 0;
    if(d < 1 || d > 31) return 0;
    if(m < 1 || m > 12) return 0;
    if(y < 1950 || y > 2008) return 0;

    new maxDays = 31;
    if(m == 4 || m == 6 || m == 9 || m == 11) maxDays = 30;
    else if(m == 2)
        maxDays = ((y % 400 == 0) || (y % 4 == 0 && y % 100 != 0)) ? 29 : 28;
    return (d <= maxDays);
}

forward KickPlayerDelayed(playerid);
public KickPlayerDelayed(playerid)
{
    if(IsPlayerConnected(playerid)) Kick(playerid);
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(!IsPlayerConnected(playerid)) return 0;

    switch(dialogid)
    {
        case DIALOG_UCP_VERIFY_KEY:
        {
            if(!response) return Kick(playerid);

            if(isnull(inputtext) || strcmp(inputtext, UCPData[playerid][uVerifyCode], false) != 0)
            {
                ShowPlayerDialog(playerid, DIALOG_UCP_VERIFY_KEY, DIALOG_STYLE_INPUT,
                    "UCP Verification - Failed",
                    ""EMBED_RED"Key Unik tidak valid!\n"EMBED_WHITE"Periksa kembali pesan dari Bot Discord dan masukkan Key Unik kamu:",
                    "Verify", "Quit"
                );
                return 1;
            }

            ShowPlayerDialog(playerid, DIALOG_UCP_CREATE_PASS, DIALOG_STYLE_PASSWORD,
                "Create UCP Password",
                ""EMBED_GREEN"Key Unik terverifikasi!\n"EMBED_WHITE"Silakan buat password baru untuk akun UCP kamu (minimal 6 karakter):",
                "Save", "Quit"
            );
            return 1;
        }
        case DIALOG_UCP_CREATE_PASS:
        {
            if(!response) return Kick(playerid);

            if(strlen(inputtext) < 6 || strlen(inputtext) > 32)
            {
                ShowPlayerDialog(playerid, DIALOG_UCP_CREATE_PASS, DIALOG_STYLE_PASSWORD,
                    "Create UCP Password",
                    ""EMBED_RED"Panjang password harus antara 6 hingga 32 karakter!\n"EMBED_WHITE"Silakan buat password baru untuk akun UCP kamu:",
                    "Save", "Quit"
                );
                return 1;
            }

            bcrypt_hash(playerid, "OnUCPPasswordHashed", inputtext, BCRYPT_COST);
            return 1;
        }
        case DIALOG_UCP_LOGIN:
        {
            if(!response) return Kick(playerid);

            if(isnull(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_UCP_LOGIN, DIALOG_STYLE_PASSWORD,
                    "UCP Login",
                    ""EMBED_RED"Password tidak boleh kosong!\n"EMBED_WHITE"Masukkan password UCP kamu:",
                    "Login", "Quit"
                );
                return 1;
            }

            bcrypt_verify(playerid, "OnUCPPasswordVerified", inputtext, UCPData[playerid][uPassword]);
            return 1;
        }
        case DIALOG_CHAR_SELECT:
        {
            if(!response) return Kick(playerid);

            if(listitem < 0 || listitem >= MAX_UCP_CHARACTERS)
                return 1;

            if(UCPData[playerid][uCharIDs][listitem] != 0)
            {
                Account_SelectCharacter(playerid, listitem);
            }
            else
            {
                ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_NAME, DIALOG_STYLE_INPUT,
                    "Create Character (1/5) - Name",
                    ""EMBED_WHITE"Masukkan nama character baru kamu dengan format "EMBED_YELLOW"Firstname_Lastname"EMBED_WHITE"\nContoh: "EMBED_GREY"Budi_Santoso",
                    "Next", "Back"
                );
            }
            return 1;
        }
        case DIALOG_CHAR_CREATE_NAME:
        {
            if(!response) return Account_LoadCharacters(playerid);

            if(!IsValidRPName(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_NAME, DIALOG_STYLE_INPUT,
                    "Create Character (1/5) - Invalid Name",
                    ""EMBED_RED"Format nama tidak valid!\n"EMBED_WHITE"Gunakan format "EMBED_YELLOW"Firstname_Lastname"EMBED_WHITE" tanpa angka atau simbol lain (Contoh: Andi_Wijaya):",
                    "Next", "Back"
                );
                return 1;
            }

            format(PlayerData[playerid][pName], MAX_PLAYER_NAME, "%s", inputtext);

            new query[160];
            mysql_format(g_SQL, query, sizeof(query), "SELECT id FROM characters WHERE char_name = '%e' LIMIT 1", PlayerData[playerid][pName]);
            mysql_tquery(g_SQL, query, "OnCharacterNameChecked", "i", playerid);
            return 1;
        }
        case DIALOG_CHAR_CREATE_BIRTH:
        {
            if(!response) return Account_LoadCharacters(playerid);

            if(!IsValidBirthDate(inputtext))
            {
                ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_BIRTH, DIALOG_STYLE_INPUT,
                    "Create Character (2/5) - Invalid Date",
                    ""EMBED_RED"Format tanggal lahir tidak valid!\n"EMBED_WHITE"Masukkan tanggal lahir dengan format "EMBED_YELLOW"DD/MM/YYYY"EMBED_WHITE" (Tahun 1950 - 2008)\nContoh: "EMBED_GREY"17/08/1998",
                    "Next", "Back"
                );
                return 1;
            }

            format(PlayerData[playerid][pBirthDate], 16, "%s", inputtext);

            ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_HEIGHT, DIALOG_STYLE_INPUT,
                "Create Character (3/5) - Height",
                ""EMBED_WHITE"Masukkan tinggi badan character kamu dalam satuan "EMBED_YELLOW"cm"EMBED_WHITE" (140 - 210)\nContoh: "EMBED_GREY"175",
                "Next", "Back"
            );
            return 1;
        }
        case DIALOG_CHAR_CREATE_HEIGHT:
        {
            if(!response) return Account_LoadCharacters(playerid);

            new height = strval(inputtext);
            if(isnull(inputtext) || height < 140 || height > 210)
            {
                ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_HEIGHT, DIALOG_STYLE_INPUT,
                    "Create Character (3/5) - Invalid Height",
                    "{FF4747}Tinggi badan harus antara 140 hingga 210 cm!\n{FFFFFF}Masukkan tinggi badan character kamu (Contoh: 175):",
                    "Next", "Back"
                );
                return 1;
            }

            PlayerData[playerid][pHeight] = height;

            ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_WEIGHT, DIALOG_STYLE_INPUT,
                "Create Character (4/5) - Weight",
                "{FFFFFF}Masukkan berat badan character kamu dalam satuan {FFFF00}kg{FFFFFF} (40 - 150)\nContoh: {AFAFAF}68",
                "Next", "Back"
            );
            return 1;
        }
        case DIALOG_CHAR_CREATE_WEIGHT:
        {
            if(!response) return Account_LoadCharacters(playerid);

            new weight = strval(inputtext);
            if(isnull(inputtext) || weight < 40 || weight > 150)
            {
                ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_WEIGHT, DIALOG_STYLE_INPUT,
                    "Create Character (4/5) - Invalid Weight",
                    "{FF4747}Berat badan harus antara 40 hingga 150 kg!\n{FFFFFF}Masukkan berat badan character kamu (Contoh: 68):",
                    "Next", "Back"
                );
                return 1;
            }

            PlayerData[playerid][pWeight] = weight;

            ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_GENDER, DIALOG_STYLE_LIST,
                "Create Character (5/5) - Gender",
                "Male (Laki-laki)\nFemale (Perempuan)",
                "Create", "Cancel"
            );
            return 1;
        }
        case DIALOG_CHAR_CREATE_GENDER:
        {
            if(!response) return Account_LoadCharacters(playerid);
            if(listitem != 0 && listitem != 1)
                return 1;

            new gender = listitem + 1;
            new skin = (gender == 1) ? 299 : 192;

            new query[300];
            mysql_format(g_SQL, query, sizeof(query),
                "INSERT INTO characters (ucp_id, char_name, birth_date, height, weight, gender, skin) VALUES (%d, '%e', '%e', %d, %d, %d, %d)",
                UCPData[playerid][uID], PlayerData[playerid][pName], PlayerData[playerid][pBirthDate], PlayerData[playerid][pHeight], PlayerData[playerid][pWeight], gender, skin
            );
            mysql_tquery(g_SQL, query, "OnCharacterCreated", "i", playerid);
            return 1;
        }
    }
    return 0;
}

forward OnCharacterNameChecked(playerid);
public OnCharacterNameChecked(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    if(cache_num_rows() > 0)
    {
        ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_NAME, DIALOG_STYLE_INPUT,
            "Create Character (1/5) - Name Taken",
            "{FF4747}Nama character tersebut sudah digunakan warga lain!\n{FFFFFF}Silakan masukkan nama character lain dengan format {FFFF00}Firstname_Lastname{FFFFFF}:",
            "Next", "Back"
        );
        return 1;
    }

    ShowPlayerDialog(playerid, DIALOG_CHAR_CREATE_BIRTH, DIALOG_STYLE_INPUT,
        "Create Character (2/5) - Date of Birth",
        "{FFFFFF}Masukkan tanggal lahir character kamu dengan format {FFFF00}DD/MM/YYYY{FFFFFF}\nContoh: {AFAFAF}17/08/1998",
        "Next", "Back"
    );
    return 1;
}

forward OnCharacterCreated(playerid);
public OnCharacterCreated(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    if(mysql_errno(g_SQL) != 0)
    {
        SendClientMessage(playerid, COLOR_RED, "[CHARACTER] Gagal membuat character. Silakan coba lagi.");
        Account_LoadCharacters(playerid);
        return 1;
    }

    SendClientMessage(playerid, COLOR_GREEN, "[CHARACTER] Character baru berhasil dibuat! Silakan pilih character kamu.");
    Account_LoadCharacters(playerid);
    return 1;
}
