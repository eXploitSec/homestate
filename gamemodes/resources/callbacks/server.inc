public OnGameModeInit()
{
    //--- Core ---
    ShowNameTags(false);
    DisableInteriorEnterExits();
    EnableStuntBonusForAll(false);
    ManualVehicleEngineAndLights();
    
    SetGameModeText("%s", SERVER_VERSION);

    Database_Connect();
    return 1;
}

public OnGameModeExit()
{
    foreach(new i : Player)
    {
        Account_SaveCharacter(i);
    }

    Database_Disconnect();
    return 1;
}
