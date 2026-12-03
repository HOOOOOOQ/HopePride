const { StringSelectMenuInteraction } = require('discord.js');
const ExtendedClient = require('../../class/Client');
const g_SQL = require('../../query');
const { log } = require('../../functions');
const { buildProfileEmbed, fetchCharacters, editError } = require('../buttons/button-profile');

const q = (sql, args = []) => new Promise((resolve, reject) => {
    g_SQL.query(sql, args, (err, rows) => err ? reject(err) : resolve(rows));
});

module.exports = {
    customId: 'select-profile',
    /**
     * 
     * @param {ExtendedClient} client 
     * @param {StringSelectMenuInteraction} interaction 
     */
    run: async (client, interaction) => {
        await interaction.deferUpdate();

        try {
            const rows = await q('SELECT `ucp` FROM `whitelists` WHERE `discordid` = ? LIMIT 1', [interaction.user.id]);

            if (!rows.length)
                return editError(interaction, 'Kamu belum pernah mendaftar akun UCP di Moonlight Roleplay.');

            const characters = await fetchCharacters(rows[0].ucp);
            const char = characters.find((c) => c.Char_Name === interaction.values[0]);

            if (!char)
                return editError(interaction, 'Karakter tersebut tidak ditemukan pada akun UCP kamu.');

            return interaction.editReply({ embeds: [buildProfileEmbed(interaction, char)], components: [] });
        } catch (error) {
            log(error, 'error');
            return editError(interaction, 'Terjadi kesalahan saat mengambil data karakter dari database.');
        }
    }
};
