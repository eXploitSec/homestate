enum E_UCP_DATA
{
    uID,
    uName[MAX_PLAYER_NAME],
    uDiscordID[25],
    uPassword[65],
    uVerifyCode[10],
    bool:uVerified,
    bool:uLogged,
    uAdmin,
    uCharIDs[MAX_UCP_CHARACTERS],
    uCharCount
};

enum E_PLAYER_DATA
{
    pID,
    pName[MAX_PLAYER_NAME],
    bool:pLogged,
    
    pBirthDate[16],
    pHeight,
    pWeight,
    pGender,
    
    pLevel,
    pPlayMinutes,
    pMoney,
    pBank,
    pSkin,
    Float:pHealth,
    Float:pArmor,
    
    Float:pPosX,
    Float:pPosY,
    Float:pPosZ,
    Float:pPosA,
    pInterior,
    pVirtualWorld,
    
    bool:pInjured,
    pInjuredTime,
    
    bool:pAdminDuty
};

new UCPData[MAX_PLAYERS][E_UCP_DATA];
new PlayerData[MAX_PLAYERS][E_PLAYER_DATA];


new UCPData[MAX_PLAYERS][E_UCP_DATA];
new PlayerData[MAX_PLAYERS][E_PLAYER_DATA];
