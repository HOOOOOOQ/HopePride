const { ButtonInteraction } = require('discord.js');
const ExtendedClient = require('../../class/Client');
const def = require('../../defines');
const { IntSucces, IntError }= require('../../functions');
const g_SQL = require('../../query');

module.exports = {
    customId: 'button-reffrole',
    /**
     * 
     * @param {ExtendedClient} client 
     * @param {ButtonInteraction} interaction 
     */
    run: async (client, interaction) => {
        const userid = interaction.user.id;

        g_SQL.query(`SELECT * FROM whitelists WHERE discordid = '${userid}'`, async (err, row) => {
            if (row[0]) {
                const rUCP = await interaction.guild.roles.cache.get(def.idrole.ucp);

                if (!interaction.member.permissions.has("ADMINISTRATOR")) {
                    interaction.member.roles.add(rUCP);
                    interaction.member.setNickname(`WARGA | ${row[0].ucp}`);
                }

                IntSucces(interaction, `**REFF ROLE | HopePride ROLEPLAY**\n:white_check_mark: **Berhasil!**\n\n> Akun Discord Anda berhasil kami verifikasi sebagai pemain di **HopePride Roleplay**.\n> Mohon untuk tidak keluar lagi dari Discord **HopePride Roleplay**.\n\n**#HopePrideRoleplay**`);
            } else {
                IntError(interaction, `**REFF ROLE | EXERCISE ROLEPLAY**\n:x: **ERROR!** \n\n> Anda belum pernah mendaftar/ambil tiket di **HopePride Roleplay**. Silakan ambil tiket terlebih dahulu.\n\n**#HopePrideRoleplay**`);
            }
        });
    }
};
