//--- Database Server ---
#define MYSQL_HOST      "127.0.0.1"
#define MYSQL_USER      "root"
#define MYSQL_PASS      ""
#define MYSQL_DB        "homestate_rp"

//--- UCP & Other ---
#define MAX_UCP_CHARACTERS 3

//--- Configuration Server ---
#define SERVER_NAME         "Homestate Roleplay | #opensource"
#define SERVER_VERSION      "v0.1.0"

//--- Colour for Chat & Other ---
#define COLOR_WHITE         0xFFFFFFFF
#define COLOR_GREY          0xAFAFAFFF
#define COLOR_RED           0xFF4747FF
#define COLOR_GREEN         0x33AA33FF
#define COLOR_YELLOW        0xFFFF00FF
#define COLOR_PURPLE        0xC2A2DAFF
#define COLOR_ADMIN         0xFF6347FF
#define COLOR_OOC           0xBFC0C2FF

#define EMBED_WHITE         "{FFFFFF}"
#define EMBED_RED           "{FF4747}"
#define EMBED_GREEN         "{33AA33}"
#define EMBED_YELLOW        "{FFFF00}"
#define EMBED_GREY          "{AFAFAF}"

//--- Level for Administrator ---
#define ADMIN_NONE          0
#define ADMIN_VOLUNTEER     1
#define ADMIN_JUNIOR        2
#define ADMIN_SENIOR        3
#define ADMIN_LEAD          4
#define ADMIN_FOUNDER       5

//--- Dialog IDs ---
enum
{
    DIALOG_UNUSED = 0,
    
    DIALOG_UCP_VERIFY_KEY,
    DIALOG_UCP_CREATE_PASS,
    DIALOG_UCP_LOGIN,
    
    DIALOG_CHAR_SELECT,
    DIALOG_CHAR_CREATE_NAME,
    DIALOG_CHAR_CREATE_BIRTH,
    DIALOG_CHAR_CREATE_HEIGHT,
    DIALOG_CHAR_CREATE_WEIGHT,
    DIALOG_CHAR_CREATE_GENDER
};

//--- Macros ---
#define CheckAdmin(%0,%1) \
    if(UCPData[%0][uAdmin] < %1) return SendClientMessage(%0, COLOR_RED, "[ERROR]: Anda tidak memiliki akses untuk menggunakan perintah ini.")

#define CheckLogged(%0) \
    if(!PlayerData[%0][pLogged]) return SendClientMessage(%0, COLOR_RED, "[ERROR]: Anda harus login terlebih dahulu.")
