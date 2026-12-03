-- ============================================================
-- Box Motor
-- ============================================================
-- 1) Kolom penanda box terpasang di tabel kendaraan.
--    Isi box memakai tabel `vehicle_bagasi` (Veh_DBID) dan
--    dibatasi maksimal 2 kg oleh gamemode.
-- 2) Tabel offset objek 3D box per model sepeda motor.
--
-- Gamemode juga membuat keduanya otomatis saat startup
-- (VehicleBox_EnsureColumn & VehicleBox_LoadOffsets), file ini
-- berguna untuk import manual / dokumentasi.
-- ============================================================

DROP PROCEDURE IF EXISTS `sp_player_vehicles_add_box`;

DELIMITER $$
CREATE PROCEDURE `sp_player_vehicles_add_box`()
BEGIN
    IF EXISTS (
        SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE()
          AND `TABLE_NAME` = 'player_vehicles'
          AND `COLUMN_NAME` = 'PVeh_Box'
    ) THEN
        SELECT 'Kolom PVeh_Box sudah ada.' AS `status`;
    ELSE
        ALTER TABLE `player_vehicles`
            ADD COLUMN `PVeh_Box` TINYINT(1) NOT NULL DEFAULT 0
            COMMENT '1 = box motor terpasang'
            AFTER `PVeh_TireLocked`;
        SELECT 'Kolom PVeh_Box berhasil ditambahkan.' AS `status`;
    END IF;
END$$
DELIMITER ;

CALL `sp_player_vehicles_add_box`();
DROP PROCEDURE `sp_player_vehicles_add_box`;

-- ------------------------------------------------------------
-- Kunci box (ditambahkan otomatis oleh gamemode)
-- ------------------------------------------------------------
DROP PROCEDURE IF EXISTS `sp_player_vehicles_add_boxlock`;

DELIMITER $$
CREATE PROCEDURE `sp_player_vehicles_add_boxlock`()
BEGIN
    IF EXISTS (
        SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE()
          AND `TABLE_NAME` = 'player_vehicles'
          AND `COLUMN_NAME` = 'PVeh_BoxLock'
    ) THEN
        SELECT 'Kolom PVeh_BoxLock sudah ada.' AS `status`;
    ELSE
        ALTER TABLE `player_vehicles`
            ADD COLUMN `PVeh_BoxLock` TINYINT(1) NOT NULL DEFAULT 0
            COMMENT '1 = box motor terkunci'
            AFTER `PVeh_Box`;
        SELECT 'Kolom PVeh_BoxLock berhasil ditambahkan.' AS `status`;
    END IF;
END$$
DELIMITER ;

CALL `sp_player_vehicles_add_boxlock`();
DROP PROCEDURE `sp_player_vehicles_add_boxlock`;

-- ------------------------------------------------------------
-- Offset objek box motor
-- ------------------------------------------------------------
-- Model   : model ID sepeda motor (0-611)
-- OffsetY : negatif = ke belakang motor
-- OffsetZ : tinggi box dari titik tengah motor
-- Jika sebuah model tidak punya baris di tabel ini, gamemode
-- memakai nilai default (0.0 / -0.78 / 0.60 / 0 / 0 / 0).
-- ------------------------------------------------------------

CREATE TABLE IF NOT EXISTS `vehicle_box_offsets` (
    `Model`     SMALLINT UNSIGNED NOT NULL COMMENT 'Model ID sepeda motor',
    `BoxModel`  SMALLINT UNSIGNED NOT NULL DEFAULT 2912 COMMENT 'Model objek box',
    `OffsetX`   FLOAT NOT NULL DEFAULT 0,
    `OffsetY`   FLOAT NOT NULL DEFAULT -0.78,
    `OffsetZ`   FLOAT NOT NULL DEFAULT 0.60,
    `RotX`      FLOAT NOT NULL DEFAULT 0,
    `RotY`      FLOAT NOT NULL DEFAULT 0,
    `RotZ`      FLOAT NOT NULL DEFAULT 0,
    PRIMARY KEY (`Model`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Contoh baris untuk motor yang sering dipakai (nilai default,
-- ubah OffsetX/Y/Z atau RotX/Y/Z bila box terlihat melayang/masuk bodi).
INSERT IGNORE INTO `vehicle_box_offsets` (`Model`, `BoxModel`, `OffsetX`, `OffsetY`, `OffsetZ`, `RotX`, `RotY`, `RotZ`) VALUES
    (448, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- Pizza Boy
    (461, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- PCJ-600
    (462, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- Faggio
    (463, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- Freeway
    (468, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- Sanchez
    (521, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- FCR-900
    (522, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- NRG-500
    (581, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0), -- BF-400
    (586, 2912, 0.0, -0.78, 0.60, 0.0, 0.0, 0.0); -- Wayfarer

-- Migrasi bila sebelumnya sempat memakai model box lama (1225).
UPDATE `vehicle_box_offsets` SET `BoxModel` = 2912 WHERE `BoxModel` = 1225;

-- Contoh menyesuaikan posisi box untuk satu model:
-- UPDATE `vehicle_box_offsets` SET `OffsetY` = -0.55, `OffsetZ` = 0.70 WHERE `Model` = 522;
