DROP PROCEDURE IF EXISTS `sp_characters_add_profile_fields`;

DELIMITER $$
CREATE PROCEDURE `sp_characters_add_profile_fields`()
BEGIN
    IF NOT EXISTS (
        SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE()
          AND `TABLE_NAME` = 'player_characters'
          AND `COLUMN_NAME` = 'Char_Hair'
    ) THEN
        ALTER TABLE `player_characters`
            ADD COLUMN `Char_Hair` VARCHAR(32) NOT NULL DEFAULT 'Bald'
            AFTER `Char_Skin`;
    END IF;

    IF NOT EXISTS (
        SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE()
          AND `TABLE_NAME` = 'player_characters'
          AND `COLUMN_NAME` = 'Char_Pants'
    ) THEN
        ALTER TABLE `player_characters`
            ADD COLUMN `Char_Pants` VARCHAR(32) NOT NULL DEFAULT 'Black'
            AFTER `Char_Hair`;
    END IF;

    IF NOT EXISTS (
        SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE()
          AND `TABLE_NAME` = 'player_characters'
          AND `COLUMN_NAME` = 'Char_Description'
    ) THEN
        ALTER TABLE `player_characters`
            ADD COLUMN `Char_Description` VARCHAR(128) NOT NULL DEFAULT ''
            AFTER `Char_Pants`;
    END IF;
END$$
DELIMITER ;

CALL `sp_characters_add_profile_fields`();
DROP PROCEDURE `sp_characters_add_profile_fields`;
