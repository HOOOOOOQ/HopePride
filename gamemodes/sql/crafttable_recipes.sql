-- =====================================================================
--  Dynamic Craft Table (Resep + Bahan)
-- =====================================================================
--  `crafttable_recipes`  : data resep per table (hasil weapon / item)
--  `crafttable_materials`: bahan-bahan milik sebuah resep (Recipe_ID)
--
--  Relasi: crafttable_materials.Recipe_ID -> crafttable_recipes.ID
--  Satu resep bisa punya banyak baris bahan (maks 8 di gamemode).
--  `Item` harus sama persis dengan nama item di g_aInventoryItems.
-- =====================================================================

CREATE TABLE IF NOT EXISTS `crafttable_recipes` (
  `ID` int(11) NOT NULL AUTO_INCREMENT,
  `Table_ID` int(11) NOT NULL DEFAULT -1,             -- Craft Table ID (/addcrafttable)
  `Name` varchar(32) NOT NULL DEFAULT '',
  `Result_Type` tinyint(4) NOT NULL DEFAULT 0,        -- 0 = weapon, 1 = item
  `Weapon_ID` int(11) NOT NULL DEFAULT 0,             -- 1..46 jika weapon
  `Ammo_Type` tinyint(4) NOT NULL DEFAULT 0,          -- 0 = standar, 1 = surplus
  `Ammo` int(11) NOT NULL DEFAULT 0,
  `Item_Name` varchar(32) NOT NULL DEFAULT '',        -- nama item reward
  `Item_Model` int(11) NOT NULL DEFAULT 0,            -- model item reward
  `Item_Amount` int(11) NOT NULL DEFAULT 1,           -- jumlah item reward
  `Dirty_Money` int(11) NOT NULL DEFAULT 0,           -- biaya dirty money
  PRIMARY KEY (`ID`),
  KEY `Table_ID` (`Table_ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `crafttable_materials` (
  `ID` int(11) NOT NULL AUTO_INCREMENT,
  `Recipe_ID` int(11) NOT NULL DEFAULT 0,             -- -> crafttable_recipes.ID
  `Item` varchar(32) NOT NULL DEFAULT '',             -- nama item bahan
  `Amount` int(11) NOT NULL DEFAULT 1,                -- jumlah yang dibutuhkan
  PRIMARY KEY (`ID`),
  KEY `Recipe_ID` (`Recipe_ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
