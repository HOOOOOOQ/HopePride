/*
 * Circuit Override - ATM hacking minigame (textdraw version)
 *
 * File ini adalah umbrella: berisi define palette/konstanta dan state
 * global yang dipakai bersama oleh dua file di bawahnya.
 *
 *   core/systems/atm_hack/atm_hack_textdraw.inc  -> textdraw & render
 *   core/systems/atm_hack/atm_hack_script.inc    -> logika, timer, hook, cmd
 *
 * Command: /bobolatm  (alias /hackatm) - harus berada dekat ATM / bank point.
 */

#if defined _atm_hack_included
	#endinput
#endif
#define _atm_hack_included

#include <YSI_Coding\y_hooks>

#define AH_CELLS        16
#define AH_CELL_SIZE    38.0
#define AH_CELL_STEP    43.0
#define AH_BOARD_X      236.0
#define AH_BOARD_Y      180.0

#define AH_ATTEMPTS     3
#define AH_TIME         45
#define AH_REWARD_MIN   1500
#define AH_REWARD_MAX   4000
#define AH_COOLDOWN     300

/* palette (diambil dari index.html) */
#define AH_BG           0x111827FF
#define AH_HEAD         0x0D1421FF
#define AH_LINE         0x283449FF
#define AH_FOOTLINE     0x293448FF
#define AH_GAME         0x0B111CFF
#define AH_CARD         0x182234FF
#define AH_CELLBG       0x172338FF
#define AH_HUB          0x263752FF
#define AH_PIPE         0x8D9BB5FF
#define AH_PATH         0x43E5A7FF
#define AH_ACCENT       0x806AFFFF
#define AH_GREEN        0x55E6A9FF
#define AH_YELLOW       0xFFBB68FF
#define AH_RED          0xFF7388FF
#define AH_TEXT         0xEAF0FFFF
#define AH_MUTED        0x8290A8FF
#define AH_DIM          0x718099FF
#define AH_WHITE        0xFFFFFFFF

/* shared state */
new AHMask[AH_CELLS];
new AHRot[AH_CELLS];
new AHUser = INVALID_PLAYER_ID;
new AHAttempts;
new AHTime;
new AHCloseAt;
new AHCooldown[MAX_PLAYERS];
new bool:AHActive;
new bool:AHLocked;
new AHPieces;

new const AHPath[7] = {0, 1, 5, 6, 10, 11, 15};

forward AtmHack_Tick();

#include "core/systems/atm_hack/atm_hack_textdraw"
#include "core/systems/atm_hack/atm_hack_script"
