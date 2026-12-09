stock ReturnRPName(playerid)
{
    new name[MAX_PLAYER_NAME];
    GetPlayerName(playerid, name, sizeof(name));
    
    for(new i = 0; name[i] != '\0'; i++)
    {
        if(name[i] == '_') name[i] = ' ';
    }
    return name;
}

stock ProxDetector(Float:radi, playerid, const string[], col1, col2, col3, col4, col5)
{
    new Float:posx, Float:posy, Float:posz;
    new Float:oldposx, Float:oldposy, Float:oldposz;
    new Float:tempposx, Float:tempposy, Float:tempposz;
    
    GetPlayerPos(playerid, oldposx, oldposy, oldposz);
    
    foreach(new i : Player)
    {
        if(!PlayerData[i][pLogged]) continue;
        if(GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(playerid)) continue;
        if(GetPlayerInterior(i) != GetPlayerInterior(playerid)) continue;

        GetPlayerPos(i, posx, posy, posz);
        tempposx = (oldposx - posx);
        tempposy = (oldposy - posy);
        tempposz = (oldposz - posz);

        if(((tempposx < radi/16) && (tempposx > -radi/16)) && ((tempposy < radi/16) && (tempposy > -radi/16)) && ((tempposz < radi/16) && (tempposz > -radi/16)))
            SendClientMessage(i, col1, string);
        else if(((tempposx < radi/8) && (tempposx > -radi/8)) && ((tempposy < radi/8) && (tempposy > -radi/8)) && ((tempposz < radi/8) && (tempposz > -radi/8)))
            SendClientMessage(i, col2, string);
        else if(((tempposx < radi/4) && (tempposx > -radi/4)) && ((tempposy < radi/4) && (tempposy > -radi/4)) && ((tempposz < radi/4) && (tempposz > -radi/4)))
            SendClientMessage(i, col3, string);
        else if(((tempposx < radi/2) && (tempposx > -radi/2)) && ((tempposy < radi/2) && (tempposy > -radi/2)) && ((tempposz < radi/2) && (tempposz > -radi/2)))
            SendClientMessage(i, col4, string);
        else if(((tempposx < radi) && (tempposx > -radi)) && ((tempposy < radi) && (tempposy > -radi)) && ((tempposz < radi) && (tempposz > -radi)))
            SendClientMessage(i, col5, string);
    }
    return 1;
}

stock FormatMoney(amount)
{
    new str[32];
    format(str, sizeof(str), "%d", amount);
    
    new len = strlen(str);
    new start = (amount < 0) ? 1 : 0;
    
    for(new i = len - 3; i > start; i -= 3)
    {
        strins(str, ",", i);
    }
    
    if(amount < 0)
    {
        strins(str, "$", 1);
    }
    else
    {
        strins(str, "$", 0);
    }
    return str;
}

stock GetClosestCommand(const cmdtext[], result[], len = sizeof(result))
{
    new CmdArray:arr = PC_GetCommandArray();
    new count = PC_GetArraySize(arr);
    new bestDist = 999, bestCmd[32], currentCmd[32];

    for(new i = 0; i < count; i++)
    {
        PC_GetCommandName(arr, i, currentCmd, sizeof(currentCmd));
        new dist = LevenshteinDistance(cmdtext, currentCmd);
        if(dist < bestDist)
        {
            bestDist = dist;
            format(bestCmd, sizeof(bestCmd), "%s", currentCmd);
        }
    }
    PC_FreeArray(arr);

    if(bestDist <= 2)
    {
        format(result, len, "%s", bestCmd);
        return 1;
    }
    return 0;
}

stock LevenshteinDistance(const s1[], const s2[])
{
    new len1 = strlen(s1), len2 = strlen(s2);
    if(len1 > 31 || len2 > 31) return 999;

    new matrix[32][32];
    for(new i = 0; i <= len1; i++) matrix[i][0] = i;
    for(new j = 0; j <= len2; j++) matrix[0][j] = j;

    for(new i = 1; i <= len1; i++)
    {
        for(new j = 1; j <= len2; j++)
        {
            new cost = (tolower(s1[i - 1]) == tolower(s2[j - 1])) ? 0 : 1;
            new del = matrix[i - 1][j] + 1;
            new ins = matrix[i][j - 1] + 1;
            new sub = matrix[i - 1][j - 1] + cost;

            new minVal = del;
            if(ins < minVal) minVal = ins;
            if(sub < minVal) minVal = sub;
            matrix[i][j] = minVal;
        }
    }
    return matrix[len1][len2];
}

public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
    if(!PlayerData[playerid][pLogged])
    {
        SendClientMessage(playerid, COLOR_RED, "[ERROR] You must log in to your character before using any commands.");
        return 0;
    }
    return 1;
}
