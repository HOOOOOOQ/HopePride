-- ============================================================
-- Billiard Dinamis
-- ============================================================
-- Tabel sumber posisi meja billiard. Gamemode membuat tabel ini
-- otomatis saat startup (BilliardDynamic_Load di main.pwn), file
-- ini berguna untuk import manual / dokumentasi.
--
-- Kolom posz adalah tinggi lantai (alas meja). Gamemode membuat
-- objek meja (model 2964) di posz - 1.0 dan menempatkan bola
-- pada posz - 0.045, mengikuti konvensi source DynamicBilliard.
--
-- Tambah meja lewat command in-game (admin level 7):
--   /apool create    -> buat meja 1.5 m di depan pemain
--   /apool remove    -> hapus meja terdekat (maks 4 m)
--   /apool goto      -> teleport ke meja terdekat
--   /apool list      -> daftar semua meja
-- ============================================================

CREATE TABLE IF NOT EXISTS `billiard_tables` (
    `id`       INT(11) NOT NULL AUTO_INCREMENT,
    `posx`     FLOAT   NOT NULL DEFAULT 0,
    `posy`     FLOAT   NOT NULL DEFAULT 0,
    `posz`     FLOAT   NOT NULL DEFAULT 0 COMMENT 'tinggi lantai (alas meja)',
    `interior` INT(11) NOT NULL DEFAULT 0,
    `world`    INT(11) NOT NULL DEFAULT 0,
    PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
