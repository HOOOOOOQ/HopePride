-- =====================================================================
--  Fitur Kanabis Indoor (Pot + Lampu UV + Lampu Grow + Bibit)
-- =====================================================================
--  Item baru (Pot Kanabis, Lampu UV, Lampu Grow, Bibit Kanabis, Daun Ganja)
--  TIDAK butuh tabel baru: semuanya memakai tabel `inventory` yang sudah ada.
--  Yang perlu dibuat hanya tabel data tanaman di bawah ini.
-- =====================================================================

CREATE TABLE IF NOT EXISTS `kanabis_plants` (
  `ID` int(11) NOT NULL AUTO_INCREMENT,
  `OwnerID` int(11) NOT NULL DEFAULT 0,
  `OwnerName` varchar(24) NOT NULL DEFAULT '',
  `PlaceType` tinyint(4) NOT NULL DEFAULT 0,       -- 1 = rumah, 2 = gudang
  `PlaceID` int(11) NOT NULL DEFAULT -1,
  `PosX` float NOT NULL DEFAULT 0,
  `PosY` float NOT NULL DEFAULT 0,
  `PosZ` float NOT NULL DEFAULT 0,
  `Interior` int(11) NOT NULL DEFAULT 0,
  `World` int(11) NOT NULL DEFAULT 0,
  `Stage` int(11) NOT NULL DEFAULT 0,              -- 0..3 (3 = siap panen)
  `WateredAt` int(11) NOT NULL DEFAULT 0,          -- unix time terakhir disiram
  `PlantedAt` int(11) NOT NULL DEFAULT 0,          -- unix time ditanam
  `Dead` tinyint(1) NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`),
  KEY `OwnerID` (`OwnerID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
