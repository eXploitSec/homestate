new MySQL:g_SQL;

Database_Connect()
{
    new MySQLOpt:option_id = mysql_init_options();
    mysql_set_option(option_id, AUTO_RECONNECT, true);

    g_SQL = mysql_connect(MYSQL_HOST, MYSQL_USER, MYSQL_PASS, MYSQL_DB, option_id);

    if(g_SQL == MYSQL_INVALID_HANDLE || mysql_errno(g_SQL) != 0)
    {
        print("[MYSQL ERROR] Gagal terhubung ke database! Periksa XAMPP/Laragon atau nama database.");
        return 0;
    }

    print("[MYSQL] Berhasil terhubung ke database '" MYSQL_DB "'!");
    Database_CreateTables();
    return 1;
}

Database_Disconnect()
{
    if(g_SQL != MYSQL_INVALID_HANDLE)
    {
        mysql_close(g_SQL);
        print("[MYSQL] Koneksi database ditutup.");
    }
    return 1;
}

//--- Create Database ---
Database_CreateTables()
{
    new query[1200];

    strcat(query, "CREATE TABLE IF NOT EXISTS `ucp_accounts` (");
    strcat(query, "`id` INT AUTO_INCREMENT PRIMARY KEY,");
    strcat(query, "`ucp_name` VARCHAR(24) NOT NULL UNIQUE,");
    strcat(query, "`discord_id` VARCHAR(25) NOT NULL UNIQUE,");
    strcat(query, "`password` VARCHAR(65) DEFAULT '',");
    strcat(query, "`verify_code` VARCHAR(10) NOT NULL,");
    strcat(query, "`is_verified` TINYINT(1) DEFAULT 0,");
    strcat(query, "`admin` INT DEFAULT 0,");
    strcat(query, "`reg_date` TIMESTAMP DEFAULT CURRENT_TIMESTAMP");
    strcat(query, ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;");
    mysql_tquery(g_SQL, query);

    query[0] = '\0';
    strcat(query, "CREATE TABLE IF NOT EXISTS `characters` (");
    strcat(query, "`id` INT AUTO_INCREMENT PRIMARY KEY,");
    strcat(query, "`ucp_id` INT NOT NULL,");
    strcat(query, "`char_name` VARCHAR(24) NOT NULL UNIQUE,");
    strcat(query, "`birth_date` VARCHAR(16) DEFAULT '01/01/2000',");
    strcat(query, "`height` INT DEFAULT 170,");
    strcat(query, "`weight` INT DEFAULT 65,");
    strcat(query, "`gender` TINYINT DEFAULT 1,");
    strcat(query, "`level` INT DEFAULT 1,");
    strcat(query, "`play_minutes` INT DEFAULT 0,");
    strcat(query, "`money` INT DEFAULT 500,");
    strcat(query, "`bank` INT DEFAULT 1000,");
    strcat(query, "`skin` INT DEFAULT 299,");
    strcat(query, "`health` FLOAT DEFAULT 100.0,");
    strcat(query, "`injured` TINYINT(1) DEFAULT 0,");
    strcat(query, "`injured_time` INT DEFAULT 0,");
    strcat(query, "`armor` FLOAT DEFAULT 0.0,");
    strcat(query, "`pos_x` FLOAT DEFAULT 1642.45,");
    strcat(query, "`pos_y` FLOAT DEFAULT -2333.54,");
    strcat(query, "`pos_z` FLOAT DEFAULT 13.54,");
    strcat(query, "`pos_a` FLOAT DEFAULT 0.0,");
    strcat(query, "`interior` INT DEFAULT 0,");
    strcat(query, "`virtual_world` INT DEFAULT 0,");
    strcat(query, "FOREIGN KEY (`ucp_id`) REFERENCES `ucp_accounts`(`id`) ON DELETE CASCADE");
    strcat(query, ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;");
    mysql_tquery(g_SQL, query);

    return 1;
}
