-- ============================================================
-- KOLOM TIPE AMUNISI UNTUK SEMUA WEAPON CHEST
-- ============================================================
-- Tujuan: menyimpan TIPE amunisi (Samp Logic Ammo) bersama
-- senjata di weapon chest, supaya tipe tidak hilang / balik ke
-- STANDARD saat senjata disimpan lalu diambil lagi.
--
-- Nilai `AmmoType` harus sama dengan define di
-- core/gun/gun_functions.inc:
--   0 = AMMO_TYPE_STANDARD  (Standard)
--   1 = AMMO_TYPE_SURPLUS   (SUR+)
--   2 = AMMO_TYPE_JHP       (JHP)
--   3 = AMMO_TYPE_MM        (MM)
--
-- Tabel yang dipakai gamemode saat ini:
--   `vehicle_holster` (Veh_DBID,     WeaponID, WeaponAmmo) -> bagasi kendaraan
--                     core/cmds/cmds_hooks.inc (insert ~668, withdraw ~739)
--                     load: core/vehicles/vehicles_functions.inc ~1056
--   `badside_holster` (Badside_DBID, WeaponID, WeaponAmmo) -> family desk
--                     core/family/family_functions.inc (insert ~1381, load ~505)
--   `house_holster`   (House_DBID,   WeaponID, WeaponAmmo) -> rumah
--                     core/dynamic/dynamic_house/house_functions.inc (insert ~944, load ~478)
--   `jdm_holster`     (JDM_DBID,     WeaponID, WeaponAmmo) -> weapon chest JDM
--                     core/JDM/jdm_function.inc (insert ~1086, load ~514)
--
-- Catatan soal "gudang":
--   Gudang (`gudang_brankas`) menyimpan item inventory
--   (kolom: Owner, Item, Model, Quantity) -- bukan senjata/GunData.
--   Tidak ada kolom WeaponID/WeaponAmmo di sana, jadi tidak bisa
--   diberi AmmoType tanpa mengubah sistem gudang lebih dulu.
--
-- Jalankan skrip ini SATU KALI. Aman diulang: kolom yang sudah
-- ada akan dilewati (tidak error "Duplicate column name").
--
-- Gamemode juga punya auto-migrasi (Holster_EnsureAmmoTypeColumns
-- di core/gun/gun_functions.inc, dipanggil dari OnGameModeInit),
-- jadi kolom ini sebenarnya akan dibuat otomatis saat server start.
-- ============================================================

DROP PROCEDURE IF EXISTS `sp_holster_add_ammotype`;

DELIMITER $$

CREATE PROCEDURE `sp_holster_add_ammotype`()
BEGIN
    -- vehicle_holster = bagasi kendaraan
    IF EXISTS (SELECT 1 FROM `information_schema`.`TABLES`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'vehicle_holster') THEN
        IF NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'vehicle_holster'
                 AND `COLUMN_NAME` = 'AmmoType') THEN
            ALTER TABLE `vehicle_holster`
                ADD COLUMN `AmmoType` TINYINT UNSIGNED NOT NULL DEFAULT 0
                COMMENT '0=Standard 1=SUR+ 2=JHP 3=MM' AFTER `WeaponAmmo`;
        END IF;
    END IF;

    -- badside_holster = weapon chest family
    IF EXISTS (SELECT 1 FROM `information_schema`.`TABLES`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'badside_holster') THEN
        IF NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'badside_holster'
                 AND `COLUMN_NAME` = 'AmmoType') THEN
            ALTER TABLE `badside_holster`
                ADD COLUMN `AmmoType` TINYINT UNSIGNED NOT NULL DEFAULT 0
                COMMENT '0=Standard 1=SUR+ 2=JHP 3=MM' AFTER `WeaponAmmo`;
        END IF;
    END IF;

    -- house_holster = weapon chest rumah
    IF EXISTS (SELECT 1 FROM `information_schema`.`TABLES`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'house_holster') THEN
        IF NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'house_holster'
                 AND `COLUMN_NAME` = 'AmmoType') THEN
            ALTER TABLE `house_holster`
                ADD COLUMN `AmmoType` TINYINT UNSIGNED NOT NULL DEFAULT 0
                COMMENT '0=Standard 1=SUR+ 2=JHP 3=MM' AFTER `WeaponAmmo`;
        END IF;
    END IF;

    -- jdm_holster = weapon chest JDM
    IF EXISTS (SELECT 1 FROM `information_schema`.`TABLES`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'jdm_holster') THEN
        IF NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
               WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'jdm_holster'
                 AND `COLUMN_NAME` = 'AmmoType') THEN
            ALTER TABLE `jdm_holster`
                ADD COLUMN `AmmoType` TINYINT UNSIGNED NOT NULL DEFAULT 0
                COMMENT '0=Standard 1=SUR+ 2=JHP 3=MM' AFTER `WeaponAmmo`;
        END IF;
    END IF;
END$$

DELIMITER ;

CALL `sp_holster_add_ammotype`();
DROP PROCEDURE `sp_holster_add_ammotype`;

-- Cek hasil (opsional):
-- SELECT TABLE_NAME, COLUMN_NAME, COLUMN_TYPE, COLUMN_DEFAULT
-- FROM information_schema.COLUMNS
-- WHERE TABLE_SCHEMA = DATABASE()
--   AND TABLE_NAME IN ('vehicle_holster','badside_holster','house_holster','jdm_holster')
--   AND COLUMN_NAME = 'AmmoType';
