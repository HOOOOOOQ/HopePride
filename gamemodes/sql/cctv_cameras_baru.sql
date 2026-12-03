-- ============================================================
-- CCTV dinamis (versi baru) — Nexora Roleplay
-- ------------------------------------------------------------
-- PERHATIAN: file ini MENGHAPUS tabel `cctv_cameras` lama
-- (semua kamera yang pernah ditambahkan lewat /cctvmanage ikut hilang)
-- lalu membuat ulang tabel + mengisi 12 kamera bawaan LSPD.
-- Gunakan hanya jika ingin reset data CCTV dari nol.
-- ============================================================

DROP TABLE IF EXISTS `cctv_cameras`;

CREATE TABLE `cctv_cameras` (
  `ID` int(11) NOT NULL AUTO_INCREMENT,
  `Name` varchar(48) NOT NULL DEFAULT 'Camera',
  `PosX` float NOT NULL DEFAULT 0,
  `PosY` float NOT NULL DEFAULT 0,
  `PosZ` float NOT NULL DEFAULT 0,
  `LookX` float NOT NULL DEFAULT 0,
  `LookY` float NOT NULL DEFAULT 0,
  `LookZ` float NOT NULL DEFAULT 0,
  `Interior` int(11) NOT NULL DEFAULT 0,
  `World` int(11) NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Kamera bawaan LSPD HQ (interior 10, world 55)
INSERT INTO `cctv_cameras` (`ID`, `Name`, `PosX`, `PosY`, `PosZ`, `LookX`, `LookY`, `LookZ`, `Interior`, `World`) VALUES
(1,  'Lobby & Waiting Area',     1869.9292, 120.2705, 1338.9314, 1869.1766, 119.7769, 1338.9314, 10, 55),
(2,  'Reception & Front Desk',   1847.8584, 112.1861, 1337.9949, 1847.4385, 112.6147, 1337.9949, 10, 55),
(3,  'Officer Work Room',        1838.6208, 119.7753, 1338.6949, 1838.2014, 119.4042, 1338.6949, 10, 55),
(4,  'Chief of Police Room',     1829.5806, 93.0036,  1338.6949, 1829.9640, 93.1748,  1338.6949, 10, 55),
(5,  'Rooftop Area',             1829.6134, 110.3400, 1338.6949, 1829.7290, 110.2611, 1338.6949, 10, 55),
(6,  'Duty Locker Room',         1869.8247, 100.8624, 1338.0049, 1869.3828, 100.4565, 1338.0049, 10, 55),
(7,  'Briefing Room',            1840.3293, 73.2141,  1338.5549, 1840.4194, 73.3212,  1338.5549, 10, 55),
(8,  'Conference Room',          1869.3314, 87.3247,  1338.8350, 1869.1805, 87.0889,  1338.8350, 10, 55),
(9,  'Evidence Inspect Area',    1854.8046, 109.4657, 1337.7148, 1854.8009, 109.0457, 1337.7148, 10, 55),
(10, 'Arrest & Holding Area',    1854.7388, 71.6767,  1338.4149, 1854.7635, 70.9772,  1338.4149, 10, 55),
(11, 'Interrogation Room',       1861.7753, 71.4115,  1338.4149, 1861.9523, 71.1947,  1338.4149, 10, 55),
(12, 'Mugshot Photo Room',       1840.8959, 63.6053,  1338.1903, 1841.1233, 63.8009,  1338.1903, 10, 55);
