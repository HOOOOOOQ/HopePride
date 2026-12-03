const { MessageFlags, ButtonInteraction, EmbedBuilder, StringSelectMenuBuilder, ActionRowBuilder } = require('discord.js');
const ExtendedClient = require('../../class/Client');
const g_SQL = require('../../query');
const { log } = require('../../functions');

const JOB_NAMES = [
    'Pengangguran', 'Petani', 'Penambang', 'Tukang Ayam', 'Tukang Minyak',
    'Supir Angkot', 'Nelayan', 'Hauling', 'Porter', 'Supir Mixer',
    'Tukang Kayu', 'Pelaut', 'Peternak', 'Penjahit', 'Tukang Sawit'
];

const FACTION_NAMES = [
    'Warga', 'Kepolisian', 'Paramedis', 'Pring Sewu Beach Club', 'Pemerintah',
    'Bennys Automotive', 'Uber', 'Pinky Tiger Club', 'Pewarta', 'DriftKing Workshop',
    'Jaya Abadi', 'Sri Mersing Resto'
];

const FAMILY_RANKS = ['N/A', 'Prospek', 'Junior', 'Senior', 'Penasihat', 'Wakil', 'Ketua'];
const VIP_LEVELS = ['Bukan VIP', 'Regular VIP (1)', 'Class VIP (2)', 'Super VIP (3)'];

const q = (sql, args = []) => new Promise((resolve, reject) => {
    g_SQL.query(sql, args, (err, rows) => err ? reject(err) : resolve(rows));
});

const editError = (interaction, text) => {
    const embed = new EmbedBuilder()
        .setAuthor({ name: 'PROFIL KARAKTER | MOONLIGHT ROLEPLAY' })
        .setDescription(`:x: **ERROR**\n${text}`)
        .setColor('Red')
        .setTimestamp();

    return interaction.editReply({ embeds: [embed] });
};

const fetchCharacters = (ucp) => q(
    'SELECT c.Char_Name, c.Char_Level, c.Char_Money, c.Char_BankMoney, c.Char_DirtyMoney, ' +
    'c.Char_Job, c.Char_Faction, c.Char_FactionRank, c.Char_Family, c.Char_FamilyRank, ' +
    'c.Char_VIP, c.Char_VIPTime, c.Char_Warn, c.Char_LastLogin, c.Char_RegisterDate, ' +
    'f.Name AS FamilyName ' +
    'FROM player_characters c LEFT JOIN families f ON f.ID = c.Char_Family ' +
    'WHERE c.Char_UCP = ? ORDER BY c.Char_Level DESC, c.Char_Name ASC',
    [ucp]
);

const money = (value) => `$${Number(value || 0).toLocaleString('id-ID')}`;

const buildProfileEmbed = (interaction, char) => {
    const now = Math.floor(Date.now() / 1000);
    const vipActive = Number(char.Char_VIP) > 0 && Number(char.Char_VIPTime) > now;

    let faction = 'Tidak ada';
    if (Number(char.Char_Faction) > 0)
        faction = `${FACTION_NAMES[char.Char_Faction] || `Faction #${char.Char_Faction}`}${Number(char.Char_FactionRank) > 0 ? ` • Rank ${char.Char_FactionRank}` : ''}`;

    let family = 'Tidak ada';
    if (Number(char.Char_Family) > 0)
        family = `${char.FamilyName || `Family #${char.Char_Family}`} • ${FAMILY_RANKS[char.Char_FamilyRank] || 'N/A'}`;

    const embed = new EmbedBuilder()
        .setAuthor({ name: 'PROFIL KARAKTER | MOONLIGHT ROLEPLAY' })
        .setTitle(char.Char_Name)
        .setColor(vipActive ? 'Gold' : 'Grey')
        .setFooter({ text: interaction.guild?.name || 'Moonlight Roleplay' })
        .setTimestamp()
        .addFields(
            { name: 'Level', value: `**${char.Char_Level || 0}**`, inline: true },
            { name: 'Pekerjaan', value: JOB_NAMES[char.Char_Job] || `Job #${char.Char_Job}`, inline: true },
            { name: 'VIP', value: vipActive ? `${VIP_LEVELS[char.Char_VIP] || 'VIP'} • <t:${char.Char_VIPTime}:R>` : 'Bukan VIP', inline: true },
            { name: 'Uang Tunai', value: money(char.Char_Money), inline: true },
            { name: 'Bank', value: money(char.Char_BankMoney), inline: true },
            { name: 'Dirty Money', value: money(char.Char_DirtyMoney), inline: true },
            { name: 'Faction', value: faction, inline: true },
            { name: 'Family', value: family, inline: true },
            { name: 'Warning', value: `**${char.Char_Warn || 0}**`, inline: true },
            { name: 'Terakhir Login', value: char.Char_LastLogin ? `\`${char.Char_LastLogin}\`` : '-', inline: true },
            { name: 'Terdaftar', value: char.Char_RegisterDate ? `\`${char.Char_RegisterDate}\`` : '-', inline: true }
        );

    return embed;
};

module.exports = {
    customId: 'button-profile',
    buildProfileEmbed,
    fetchCharacters,
    editError,
    /**
     * 
     * @param {ExtendedClient} client 
     * @param {ButtonInteraction} interaction 
     */
    run: async (client, interaction) => {
        await interaction.deferReply({ flags: MessageFlags.Ephemeral });

        try {
            const rows = await q('SELECT `ucp` FROM `whitelists` WHERE `discordid` = ? LIMIT 1', [interaction.user.id]);

            if (!rows.length)
                return editError(interaction, 'Kamu belum pernah mendaftar akun UCP di Moonlight Roleplay. Silakan ambil tiket terlebih dahulu dengan tombol **Registrasi**.');

            const characters = await fetchCharacters(rows[0].ucp);

            if (!characters.length)
                return editError(interaction, 'Akun UCP kamu belum memiliki karakter. Silakan buat karakter terlebih dahulu di dalam server.');

            if (characters.length === 1)
                return interaction.editReply({ embeds: [buildProfileEmbed(interaction, characters[0])] });

            const menu = new StringSelectMenuBuilder()
                .setCustomId('select-profile')
                .setPlaceholder('Pilih karakter yang ingin dilihat profilnya')
                .addOptions(characters.slice(0, 25).map((char) => ({
                    label: char.Char_Name,
                    description: `Level ${char.Char_Level || 0} • ${JOB_NAMES[char.Char_Job] || `Job #${char.Char_Job}`}`,
                    value: char.Char_Name
                })));

            const embed = new EmbedBuilder()
                .setAuthor({ name: 'PROFIL KARAKTER | MOONLIGHT ROLEPLAY' })
                .setDescription(`:information_source: Akun UCP **${rows[0].ucp}** memiliki **${characters.length}** karakter.\nSilakan pilih karakter pada menu di bawah ini.`)
                .setColor('Grey')
                .setFooter({ text: interaction.guild?.name || 'Moonlight Roleplay' })
                .setTimestamp();

            return interaction.editReply({ embeds: [embed], components: [new ActionRowBuilder().addComponents(menu)] });
        } catch (error) {
            log(error, 'error');
            return editError(interaction, 'Terjadi kesalahan saat mengambil data karakter dari database.');
        }
    }
};
