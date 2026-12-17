/*
 * Spud Arena - Invict Game Studio
 * Flipper Zero external app (.fap). Build: ufbt launch
 *
 * The Flipper Zero version of the SNES homebrew Spud Arena: A Harvest of Horror.
 * You are a potato with a pea gun. Survive twenty waves of monsters, harvest
 * their souls and spend them on upgrades between the waves.
 *
 * D-pad: walk (the pea gun aims and fires by itself)
 * Before wave 1 you pick your first weapon: the pea gun, carrots, onion rings,
 * popcorn or beet bombs. The others can turn up in the shop later.
 * Souls you pick up are also XP (the line under the status bar fills up). Every
 * level gives +1 max HP and, after the wave, one free upgrade out of three.
 * OK or Back: pause, with your weapons and upgrades (Up/Down: next page)
 * Back on the title screen, or hold Back: quit
 * Shop: the D-pad chooses a card, Reroll or Next wave; OK buys or confirms.
 *       OK on a card you can't pay yet holds it for the next shop.
 * The shop sells the five weapons (the ones you don't have yet, or a level up).
 * They all fire by themselves. Items come in tiers: tier 1 items are cheap
 * (2 to 4 souls) and give one small plus, and the first shops always have one.
 * From wave 4 tier 2 joins: six items that each change more than one thing,
 * some for the better and some for the worse.
 * Rare items change a rule (souls count 1.5 times, a blast every 8 seconds,
 * garlic, a lucky clover, a second life, salt): one of each at most, only from
 * level 5 on, and the higher your level, the more often the shop has one.
 * Every potato pays for its trick: the card shows the price before you choose.
 * In the arena each potato looks like its face on the card. The last boss
 * mutates at half health: twice as fast, and twice the damage.
 * A touch costs 1 to 8 health depending on the monster and the wave; Armor
 * takes 1 off for every level, but never more than half of the hit.
 */
#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>
#include <storage/storage.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define SCREEN_W 128
#define SCREEN_H 64
#define TOP 10 /* the arena starts under the status line */
#define FPS 30
#define LAST_WAVE 20
#define MAX_ENEMIES 22
#define MAX_PEAS 40
#define MAX_SEEDS 16
#define MAX_SOULS 40
#define MAX_SPAWNS 8
#define MAX_PUFFS 8
#define MAX_BOOMS 4
/* the numbers the balance hangs on: each one can be set from outside, for the tuning runs on a PC */
#ifndef START_HP
#define START_HP 20 /* the health you start with */
#endif
#ifndef DMG_STEP
#define DMG_STEP 6 /* a ghoul's touch costs 1 more every so many waves (the others follow) */
#endif
#ifndef HEART_ODDS
#define HEART_ODDS 5 /* while a boss is out, one monster in this many leaves a heart behind */
#endif
#ifndef HEART_HEAL
#define HEART_HEAL 5 /* the health a heart gives back */
#endif
#ifndef LEECH_KILLS
#define LEECH_KILLS 3 /* the leech heals 1 for every so many kills */
#endif
#ifndef SPAWN_BASE
#define SPAWN_BASE 54 /* frames between two groups of monsters in wave 0; 1.5 less every wave, 22 at least */
#endif
#ifndef ONION_HIT
#define ONION_HIT 5 /* what an onion ring does at least; 2 more for every level */
#endif
#ifndef COUCH_TICK
#define COUCH_TICK 0 /* sitting, the couch potato's weapons cool down one frame extra on every COUCH_TICK+1 frames: 0 = twice as fast */
#endif
#ifndef ONION_BLOCK
#define ONION_BLOCK 1 /* onion rings stop the monsters' seeds */
#endif
#ifndef GARLIC_HIT
#define GARLIC_HIT 1 /* the garlic's smell does this, plus 1 for every GARLIC_DIV waves, once every GARLIC_TICK frames */
#endif
#ifndef GARLIC_DIV
#define GARLIC_DIV 4
#endif
#ifndef GARLIC_TICK
#define GARLIC_TICK 60
#endif
#ifndef COUCH_ARMOR
#define COUCH_ARMOR 1 /* the armor the couch potato has while it sits */
#endif
#ifndef HEALTH_UP
#define HEALTH_UP 5 /* max health for a level of Health */
#endif
#ifndef BOSS_DMG_10
#define BOSS_DMG_10 4 /* what a touch of the boss costs, wave 10 and wave 20 */
#endif
#ifndef BOSS_DMG_20
#define BOSS_DMG_20 8
#endif
#ifndef SPEED_GROW
#define SPEED_GROW 0.03f /* monsters get this much faster every wave */
#endif
#ifndef RARE_FROM
#define RARE_FROM 5 /* rare items only turn up from this level on */
#endif
#ifndef RARE_BASE
#define RARE_BASE 3 /* chance in 100 that a shop card is a rare item at that level; RARE_STEP more for every level after it */
#endif
#ifndef RARE_STEP
#define RARE_STEP 2
#endif
#ifndef TWINS_DMG
#define TWINS_DMG 1 /* what the twins pay for their tater tot: this much Damage and TWINS_HP max health */
#endif
#ifndef TWINS_HP
#define TWINS_HP 4
#endif
#ifndef SPUD_SOFT
#define SPUD_SOFT 1 /* the spud bruises easily: every hit costs this much more */
#endif
#ifndef LEECH_HP
#define LEECH_HP 4 /* max health the leech gives up */
#endif
#ifndef HOT_HP
#define HOT_HP 5 /* max health the hot potato gives up */
#endif
#ifndef TANK_HP
#define TANK_HP 4 /* max health the tank gets */
#endif
#ifndef SCHOLAR_COST
#define SCHOLAR_COST 150 /* what the scholar pays in the shop, in percent */
#endif
#ifndef RARE_MAX
#define RARE_MAX 15
#endif
#ifndef HP_LIN
#define HP_LIN 0.15f /* how the monsters' health grows with the waves: 1 + HP_LIN * w + HP_QUAD * w * w */
#endif
#ifndef HP_QUAD
#define HP_QUAD 0.09f
#endif
#ifndef BOSS_GROUP
#define BOSS_GROUP 1 /* this many more monsters in every group while the boss is out */
#endif
/* the Pumpkin King: his health times the normal 150, and how fast monsters come while he's out (percent of a normal wave's wait) */
#ifndef BOSS_HP_10
#define BOSS_HP_10 5.0f
#endif
/* the shop's item tiers: tier 2 (the six items with a price to them) joins from this wave on, and up to wave
   COMMON_SURE the first card is always a tier 1 item, as long as there is one you don't have */
#ifndef TIER2_FROM
#define TIER2_FROM 4
#endif
#ifndef COMMON_SURE
#define COMMON_SURE 3
#endif
#ifndef BOSS_HP_20
#define BOSS_HP_20 150.0f
#endif
/* the Pumpkin King mutates when his health is down to MUT_AT percent: he stands still for MUT_PAUSE frames while he
   changes, then walks MUT_SPEED times as fast and everything he does hurts MUT_DMG times as much (MUT_AT 0 = never) */
#ifndef MUT_AT
#define MUT_AT 50
#endif
#ifndef MUT_SPEED
#define MUT_SPEED 2.0f
#endif
#ifndef MUT_DMG
#define MUT_DMG 2
#endif
#ifndef MUT_PAUSE
#define MUT_PAUSE 30
#endif
#ifndef BOSS_SPAWN_PCT
#define BOSS_SPAWN_PCT 100
#endif
/* the eight potatoes you can play: each one plays by a rule of its own */
typedef enum { ChSpud, ChHot, ChCouch, ChTank, ChTwins, ChScholar, ChMerchant, ChLeech, CH_COUNT } CharKind;
static const char* const CH_NAME[CH_COUNT] = {"SPUD", "HOT POTATO", "COUCH POTATO", "TANK", "TWINS", "SCHOLAR", "MERCHANT", "LEECH"};
/* two lines on what makes it special, and one on what it pays for that */
static const char* const CH_TEXT[CH_COUNT][3] = {
    {"MASHED? SPROUTS BACK ONCE", "WITH HALF HP AND A BIG BLAST", "BUT EVERY HIT HURTS 1 MORE"},
    {"LEAVES A TRAIL OF FIRE", "THAT BURNS MONSTERS. +1 SPEED", "BUT -5 MAX HP"},
    {"STAND STILL: YOUR WEAPONS", "FIRE TWICE AS FAST, +1 ARMOR", "BUT -1 SPEED"},
    {"THORNS: MONSTERS THAT TOUCH", "YOU GET HURT AND THROWN BACK", "+4 MAX HP BUT -1 SPEED"},
    {"A TATER TOT FOLLOWS YOU", "AND SHOOTS PEAS TOO", "BUT -1 DAMAGE AND -4 MAX HP"},
    {"SOULS GIVE DOUBLE XP: TWICE", "AS MANY FREE UPGRADES", "BUT THE SHOP COSTS 50% MORE"},
    {"SHOP 15% OFF, 1ST REROLL FREE", "INTEREST ON SOULS YOU KEEP", "BUT SOULS GIVE HALF XP"},
    {"EVERY 3RD KILL HEALS 1 HP", "BELOW HALF HP: +1 DAMAGE", "BUT NO WAVE REFILL, -4 MAX HP"},
};
#define GARLIC_R 26.0f /* how near a monster has to be for the garlic to get at it */
#ifndef COUCH_STILL
#define COUCH_STILL 10 /* frames without walking before the couch potato counts as sitting */
#endif
#define MAX_EMBERS 12
#define BEST_PATH APP_DATA_PATH("best.bin")

/* ---------- sprites: X is a dark pixel, o a light pixel, . is left alone ---------- */
static const char* const SPR_POTATO[] = {"..XXX..", ".XXXXX.", "XoXXoXX", "XXXXXXX", "XXoooXX", ".XXXXX.", "..X.X.."};
static const char* const SPR_GHOUL[] = {"..XXX..", ".X...X.", "X.X.X.X", "X.....X", "X.XXX.X", "X.....X", "X.X.X.X"};
static const char* const SPR_GHOUL2[] = {"..XXX..", ".X...X.", "X.X.X.X", "X.....X", "X.XXX.X", "X.....X", ".X.X.X."};
static const char* const SPR_BAT[] = {"X.....X", "XX...XX", "XXXXXXX", "..XoX..", "..X.X.."};
static const char* const SPR_BAT2[] = {"...X...", "..XoX..", "XXXXXXX", "XX...XX", "X.....X"};
static const char* const SPR_EYE[] = {".XXXXX.", "X.....X", "X.XXX.X", "X.XoX.X", "X.XXX.X", "X.....X", ".XXXXX."};
static const char* const SPR_EYE2[] = {".XXXXX.", "X.....X", "X.....X", "X.XXX.X", "X.....X", "X.....X", ".XXXXX."};
static const char* const SPR_BRUTE[] = {".XXXXXXX.", "XX.....XX", "X.XX.XX.X", "X.XX.XX.X", "X.......X",
                                        "X.X.X.X.X", "X..X.X..X", "XX.....XX", ".XXXXXXX."};
static const char* const SPR_BOSS[] = {"......XX.......", ".......X.......", "..XXXXXXXXXXX..", ".XX...X.X...XX.",
                                       "XX.XX.....XX.XX", "X..XXX...XXX..X", "X.............X", "X......X......X",
                                       "X.X.........X.X", "X.XX.X.X.X.XX.X", "X..XXXXXXXXX..X", ".XX.........XX.",
                                       "..XXXXXXXXXXX.."};
/* the Pumpkin King after his mutation: thorns, a cracked crown, bigger eyes and two rows of teeth */
static const char* const SPR_BOSS2[] = {"X..X..XX...X..X", ".X..X..X..X..X.", "..XXXXXXXXXXX..", ".XX...X.X...XX.",
                                        "XXXX.......XXXX", "X.XXXX...XXXX.X", "X...XX...XX...X", "X......X......X",
                                        "X.X.X.X.X.X.X.X", "X.............X", "X.X.X.X.X.X.X.X", ".XX.........XX.",
                                        "..XXXXXXXXXXX.."};
static const char* const SPR_SEED[] = {"XXX", "X.X", "XXX"};
static const char* const SPR_SEED2[] = {"XXX", "XXX", "XXX"}; /* a seed of the mutated king: it hurts more */
static const char* const SPR_RING[] = {".XXX.", "X...X", "X...X", "X...X", ".XXX."};
static const char* const SPR_BEET[] = {".X..", ".XX.", "XXXX", ".XX."};
static const char* const SPR_SOUL[] = {".X.", "XX.", "XXX", ".X."};
static const char* const SPR_MARK[] = {"X...X", ".X.X.", "..X..", ".X.X.", "X...X"};
static const char* const SPR_HEART[] = {".X.X.", "XXXXX", "XXXXX", ".XXX.", "..X.."};
static const char* const SPR_LOCK[] = {".XXX.", "X...X", "X...X", "XXXXX", "XX.XX", "XXXXX"};

/* the upgrade icons in the shop, 9 by 9 */
static const char* const ICONS[][9] = {
    {"....X....", "...XXX...", "..XXXXX..", "...XXX...", "X..XXX..X", ".X.XXX.X.", "...XXX...", "...XXX...", "....X...."}, /* damage */
    {"X...X....", ".X...X...", "..X...X..", "...X...X.", "....X...X", "...X...X.", "..X...X..", ".X...X...", "X...X...."}, /* rate */
    {"...XXX...", ".XX...XX.", ".X.....X.", "X...X...X", "X..XXX..X", "X...X...X", ".X.....X.", ".XX...XX.", "...XXX..."}, /* range */
    {".........", "XX.......", "XX....XX.", "......XX.", "XX.......", "XX....XX.", "......XX.", "XX.......", "XX......."}, /* multi */
    {"....X....", "....XX...", "....XXX..", "XXXXXXXX.", "XXXXXXXXX", "XXXXXXXX.", "....XXX..", "....XX...", "....X...."}, /* pierce */
    {"....XXX..", "...XXX...", "..XXX....", ".XXXXXX..", "....XXX..", "...XXX...", "..XX.....", ".XX......", "X........"}, /* speed */
    {".XX...XX.", "XXXX.XXXX", "XXXXXXXXX", "XXXXXXXXX", "XXXXXXXXX", ".XXXXXXX.", "..XXXXX..", "...XXX...", "....X...."}, /* health */
    {".XX...XX.", "X..X.X..X", "X...X...X", "X..XXX..X", "X.XXXXX.X", ".X.XXX.X.", "..X.X.X..", "...X.X...", "....X...."}, /* regen */
    {"XXXXXXXXX", "X.......X", "X.XXXXX.X", "X.XXXXX.X", "X.XXXXX.X", ".X.XXX.X.", ".X.XXX.X.", "..X...X..", "...XXX..."}, /* armor */
    {"XXX...XXX", "XXX...XXX", "X.X...X.X", "X.X...X.X", "X.X...X.X", "X..X.X..X", ".X..X..X.", "..X...X..", "...XXX..."}, /* magnet */
    {"....X....", "...XXX...", "....X....", "..X.X.X..", "...XXX...", "..X.X.X..", "...XXX...", "....X....", "....X...."}, /* harvest */
    {"....XX...", "...X.....", "..XXXXX..", ".XXXXXXX.", ".XX.XXXX.", ".XXXXXXX.", ".XXXXXXX.", "..XXXXX..", "........."}, /* pea gun */
    {".......X.", "......X.X", ".....XXX.", "....XXX..", "...XXX...", "..XXX....", ".XXX.....", ".XX......", "X........"}, /* carrot */
    {"...XXX...", ".XX...XX.", ".X.XXX.X.", "X.X...X.X", "X.X...X.X", "X.X...X.X", ".X.XXX.X.", ".XX...XX.", "...XXX..."}, /* onion rings */
    {"...X.X...", "..XXXXX..", ".XX.X.XX.", "..XXXXX..", ".XX.X.XX.", "..XXXXX..", ".XX.X.XX.", "..XXXXX..", "...X.X..."}, /* corn */
    {"....X....", "...X.....", "...X.....", "..XXXX...", ".XXXXXX..", "XXXXXXXX.", "XXXXXXXX.", ".XXXXXX..", "..XXXX..."}, /* beet bomb */
    {"XXXXXXXXX", "X.X.X.X.X", "XXXXXXXXX", "....X....", "....X....", "....X....", "....X....", "...XXX...", "...XXX..."}, /* masher */
    {"X.X.X.X..", "X.X.X.X..", "X.X.X.X..", "XXXXXXXX.", "X......X.", "X......X.", ".X....X..", ".X....X..", "..XXXX..."}, /* fryer */
    {"X........", ".X.......", "..X......", "...XXXXX.", "...X...XX", "...XXXXX.", "....X....", "....X....", "....X...."}, /* peeler */
    {"....X....", "...XXX...", "X.XXXXX.X", ".XXXXXXX.", "..XXXXX..", ".XXXXXXX.", "X.XXXXX.X", "...XXX...", "....X...."}, /* spudnik */
    {"..XXXXX..", "XXXXXXXXX", "X.......X", "X.X.X.X.X", "X.X.X.X.X", "X.X.X.X.X", "X.......X", ".XXXXXXX.", "........."}, /* compost */
    {"....X....", "...XXX...", "..XXXXX..", ".XXXXXXX.", "XXXXXXXXX", "X.......X", ".XXXXXXX.", ".........", "........."}, /* pot lid */
    {".X.......", "XXX.XXX..", ".X.XXXXX.", "..XXXXXXX", "..XX.XXXX", "..XXXXXXX", "...XXXXX.", "....XXX..", "........."}, /* golden spud */
    {"..X.X.X..", "...X.X...", "....X....", ".XXXXXXX.", "XXXXXXXXX", "X.......X", "X.......X", "X.......X", ".XXXXXXX."}, /* pressure cooker */
    {"....X....", "....X....", "...XXX...", "..X.X.X..", ".X..X..X.", "X...X...X", "X...X...X", ".X..X..X.", "..XXXXX.."}, /* garlic */
    {".XX...XX.", "XXXX.XXXX", ".XXXXXXX.", "...XXX...", ".XXXXXXX.", "XXXX.XXXX", ".XX.X.XX.", "....X....", "...X....."}, /* clover */
    {"..XX.....", ".XXXX.XX.", "..XXXXXXX", "....X.XX.", "....X....", "....X....", "..XXXXX..", ".XXXXXXX.", "..XXXXX.."}, /* sprout */
    {"...XXX...", "..X.X.X..", "..XXXXX..", "..X...X..", "..X.X.X..", "..X.XXX..", "..X...X..", "..X...X..", "..XXXXX.."}, /* salt shaker */
    {".X.X.X.X.", ".X.X.X.X.", ".X.X.X.X.", "XXXXXXXXX", "X.......X", ".X.....X.", ".X.....X.", "..X...X..", "..XXXXX.."}, /* chips */
    {"..XXXX...", "..X..X...", "..X..X...", "..X..X...", "..X..XX..", "..X....X.", "..X.....X", "...X....X", "....XXXX."}, /* socks */
    {"..XXXXX..", ".X.X.X.X.", "X.X.X.X.X", "XX.X.X.XX", "X.X.X.X.X", ".X.X.X.X.", "..XXXXX..", ".......X.", "......X.."}, /* twine */
    {"......XX.", ".....X...", ".XXXXXXX.", ".X..X..X.", ".X..X..X.", ".X..X..X.", "..X.X.X..", "..X...X..", "..XXXXX.."}, /* straw */
    {"..XXXXX..", "..X...X..", ".XXXXXXX.", "X.......X", "X...X...X", "X..X.X..X", "X...X...X", "X.......X", ".XXXXXXX."}, /* jar */
    {"......XX.", ".....X..X", "....X.X.X", "...X.X.X.", "..X.X.X..", ".X.X.X...", "X.X.X....", "X..X.....", ".XX......"}, /* plaster */
};
static const char* const SPR_STAR[] = {"..X..", "XXXXX", ".XXX.", "XX.XX", "X...X"};

/* the eight characters' faces, 9 by 9 */
static const char* const CH_ICON[CH_COUNT][9] = {
    {".........", "..XXXXX..", ".XXXXXXX.", "XX.XXX.XX", "XXXXXXXXX", "XXX...XXX", ".XXXXXXX.", "..XXXXX..", "..X...X.."}, /* spud */
    {"..X...X..", ".X..X..X.", "..XXXXX..", ".XXXXXXX.", "XX.XXX.XX", "XXXXXXXXX", "XXX...XXX", ".XXXXXXX.", "..XXXXX.."}, /* hot potato */
    {"...XXX...", "..XXXXX..", "..X.X.X..", "..XXXXX..", "X.XXXXX.X", "XXXXXXXXX", "XXXXXXXXX", "X.......X", "X.......X"}, /* couch potato */
    {"XXXXXXXXX", "X.XXXXX.X", "XXXXXXXXX", "XX.XXX.XX", "XXXXXXXXX", "XXX...XXX", "XXXXXXXXX", ".XXXXXXX.", ".XX...XX."}, /* tank */
    {".........", ".XXX.....", "XXXXX....", "X.X.X....", "XXXXX.XXX", "XXXXX.X.X", ".XXX..XXX", ".X.X...X.", "........."}, /* twins */
    {".........", "..XXXXX..", ".XXXXXXX.", "X...X...X", "X.X.X.X.X", "X...X...X", "XXXXXXXXX", ".XXXXXXX.", "..X...X.."}, /* scholar */
    {"...XXX...", "..XXXXX..", "XXXXXXXXX", ".X.XXX.X.", ".XXXXXXX.", ".XX...XX.", ".XXXXXXX.", "..XXXXX..", "..X...X.."}, /* merchant */
    {".........", "..XXXXX..", ".XXXXXXX.", "XX.XXX.XX", "XXXXXXXXX", "XX.X.X.XX", "XXX.X.XXX", ".XXXXXXX.", "..X...X.."}, /* leech */
};
static const char* const SPR_TOT[] = {".XXX.", "XoXoX", "XXXXX", ".XXX.", ".X.X."};

/* the eight potatoes in the arena, 7 wide: two rows above the head (flames, a hat), then the 7 rows of the body.
   Each looks like its face on the character screen: the hot potato burns, the couch potato sits in its chair, the
   tank is square with battlements, the twin has the tot's wide eyes, the scholar wears glasses, the merchant a top
   hat and the leech shows its teeth. The last row is the feet; CH_STEP is the other step. */
static const char* const CH_SPR[CH_COUNT][9] = {
    {".......", ".......", "..XXX..", ".XXXXX.", "XoXXoXX", "XXXXXXX", "XXoooXX", ".XXXXX.", "..X.X.."}, /* spud */
    {"..X....", ".XX.X..", "..XXX..", ".XXXXX.", "XoXXoXX", "XXXXXXX", "XXoooXX", ".XXXXX.", "..X.X.."}, /* hot potato */
    {".......", ".......", "..XXX..", ".XoXoX.", "X.XXX.X", "XXXXXXX", "XXXXXXX", "XXXXXXX", "X.....X"}, /* couch potato */
    {".......", "X..X..X", "XXXXXXX", "XoXXoXX", "XXXXXXX", "XXoooXX", "XXXXXXX", "XXXXXXX", "XX...XX"}, /* tank */
    {".......", ".......", "..XXX..", ".XXXXX.", "XoXXXoX", "XXXXXXX", "XXXoXXX", ".XXXXX.", "..X.X.."}, /* twins */
    {".......", ".......", "..XXX..", "XXXXXXX", "XooXooX", "XooXooX", "XXXXXXX", ".XoooX.", "..X.X.."}, /* scholar */
    {"..XXX..", "..XXX..", "XXXXXXX", ".XXXXX.", "XoXXoXX", "XXXXXXX", "XXoooXX", ".XXXXX.", "..X.X.."}, /* merchant */
    {".......", ".......", "..XXX..", ".XXXXX.", "XoXXoXX", "XXXXXXX", "XoXoXoX", ".XXXXX.", "..X.X.."}, /* leech */
};
static const char* const CH_STEP[CH_COUNT] = {".X...X.", ".X...X.", ".X...X.", ".XX.XX.", ".X...X.", ".X...X.", ".X...X.", ".X...X."};
static const char* const HOT_FLICKER[2] = {"....X..", "..X.XX."}; /* the hot potato's flame leans the other way */

/* ---------- the 3x5 pixel font: 15 cells per glyph, row by row ---------- */
static const char* glyph(char ch) {
    switch(ch) {
    case 'A': return ".X.X.XXXXX.XX.X";
    case 'B': return "XX.X.XXX.X.XXX.";
    case 'C': return ".XXX..X..X...XX";
    case 'D': return "XX.X.XX.XX.XXX.";
    case 'E': return "XXXX..XX.X..XXX";
    case 'F': return "XXXX..XX.X..X..";
    case 'G': return ".XXX..X.XX.X.XX";
    case 'H': return "X.XX.XXXXX.XX.X";
    case 'I': return "XXX.X..X..X.XXX";
    case 'J': return "..X..X..XX.X.X.";
    case 'K': return "X.XX.XXX.X.XX.X";
    case 'L': return "X..X..X..X..XXX";
    case 'M': return "X.XXXXXXXX.XX.X";
    case 'N': return "XX.X.XX.XX.XX.X";
    case 'O': return ".X.X.XX.XX.X.X.";
    case 'P': return "XX.X.XXX.X..X..";
    case 'Q': return ".X.X.XX.XX.X.XX";
    case 'R': return "XX.X.XXX.X.XX.X";
    case 'S': return ".XXX...X...XXX.";
    case 'T': return "XXX.X..X..X..X.";
    case 'U': return "X.XX.XX.XX.XXXX";
    case 'V': return "X.XX.XX.XX.X.X.";
    case 'W': return "X.XX.XXXXXXXX.X";
    case 'X': return "X.XX.X.X.X.XX.X";
    case 'Y': return "X.XX.X.X..X..X.";
    case 'Z': return "XXX..X.X.X..XXX";
    case '0': return "XXXX.XX.XX.XXXX";
    case '1': return ".X.XX..X..X.XXX";
    case '2': return "XX...X.X.X..XXX";
    case '3': return "XX...X.X...XXX.";
    case '4': return "X.XX.XXXX..X..X";
    case '5': return "XXXX..XX...XXX.";
    case '6': return ".XXX..XXXX.XXXX";
    case '7': return "XXX..X.X..X..X.";
    case '8': return "XXXX.XXXXX.XXXX";
    case '9': return "XXXX.XXXX..XXX.";
    case ':': return "....X.....X....";
    case '?': return "XXX..X.X.....X.";
    case ',': return "..........X.X..";
    case '!': return ".X..X..X.....X.";
    case '+': return "....X.XXX.X....";
    case '-': return "......XXX......";
    case '.': return ".............X.";
    case '/': return "..X..X.X.X..X..";
    case '%': return "X.X..X.X.X..X.X";
    case '^': return ".X.X.X.........";
    case 'v': return ".........X.X.X.";
    case '=': return "...XXX...XXX...";
    case '<': return "..X.X.X...X...X";
    case '>': return "X...X...X.X.X..";
    default: return NULL;
    }
}

typedef enum { StTitle, StChar, StPick, StLevel, StPlay, StPause, StShop, StOver, StWin } State;
typedef enum { EvTick, EvInput } EvType;
typedef struct {
    EvType type;
    InputEvent input;
} AppEvent;

typedef enum { EnGhoul, EnBat, EnEye, EnBrute, EnBoss } EnemyKind;
/* then five weapons (level 0 means you don't have it yet), six tier 2 items you can buy once, six rare items and
   six cheap tier 1 items */
typedef enum { UpDamage, UpRate, UpRange, UpMulti, UpPierce, UpSpeed, UpHealth, UpRegen, UpArmor, UpMagnet, UpHarvest, WpPea, WpCarrot, WpOnion, WpCorn, WpBeet,
               ItMasher, ItFryer, ItPeeler, ItSpudnik, ItCompost, ItPotLid,
               RaGold, RaCooker, RaGarlic, RaClover, RaSprout, RaSalt,
               CoChips, CoSocks, CoTwine, CoStraw, CoJar, CoPlaster, UP_COUNT } UpKind;
#define FIRST_ITEM ItMasher
/* rare items: one of each at most, each changes a rule, and the higher your level the more often the shop has one */
#define FIRST_RARE RaGold
#define RARES 6
/* common items, the lowest tier: cheap, one small plus each, and what the first shops sell. The six items with a
   price to them are tier 2 and join from wave TIER2_FROM; the rare ones are the top tier */
#define FIRST_COMMON CoChips
#define COMMONS 6
#define IS_COMMON(u) ((u) >= FIRST_COMMON)
#define IS_RARE(u) ((u) >= FIRST_RARE && (u) < FIRST_COMMON)
#define IS_ITEM(u) ((u) >= FIRST_ITEM && (u) < FIRST_RARE)
/* tier 1 and tier 2 items change stats by the ITEM_FX table: which row is theirs */
#define HAS_FX(u) (IS_ITEM(u) || IS_COMMON(u))
#define FX_ROW(u) (IS_COMMON(u) ? 6 + (u) - FIRST_COMMON : (u) - FIRST_ITEM)
#define FIRST_WEAPON WpPea
#define WEAPONS 5
#define IS_WEAPON(u) ((u) >= FIRST_WEAPON && (u) < FIRST_ITEM)

static const char* const UP_NAME[UP_COUNT] = {"DAMAGE", "RATE", "RANGE", "MULTI", "PIERCE", "SPEED", "HEALTH", "REGEN", "ARMOR", "MAGNET", "HARVEST", "PEA GUN", "CARROT", "ONION", "CORN", "BEET",
                                              "MASHER", "FRYER", "PEELER", "SPUDNIK", "COMPOST", "POT LID",
                                              "GOLD SPUD", "COOKER", "GARLIC", "CLOVER", "SPROUT", "SALT",
                                              "CHIPS", "SOCKS", "TWINE", "STRAW", "JAR", "PLASTER"};
static const char* const UP_DESC[UP_COUNT] = {"+1 DAMAGE FOR ALL WEAPONS", "SHOOT FASTER", "ALL WEAPONS REACH FARTHER", "ONE MORE PEA PER SHOT",
                                              "PEAS GO THROUGH ONE MORE", "WALK FASTER", "+5 MAX HP", "HEAL OVER TIME",
                                              "-1 DAMAGE FROM EVERY HIT", "PULL SOULS FROM FARTHER", "MORE SOULS AFTER EVERY WAVE",
                                              "SHOOTS PEAS AT THE NEAREST", "THROWS CARROTS THAT PIERCE ALL",
                                              "RINGS CIRCLE YOU AND STOP SEEDS", "POPCORN BURSTS ALL AROUND", "LOBS BEET BOMBS THAT BLAST",
                                              "", "", "", "", "", "", /* an item lists what it changes instead */
                                              "RARE: SOULS COUNT 1.5 TIMES", "RARE: A BIG BLAST EVERY 8 SEC", "RARE: MONSTERS NEAR YOU WILT",
                                              "RARE: 1 IN 4 HITS MISSES YOU", "RARE: MASHED? SPROUT BACK ONCE", "RARE: 1 IN 4 SHOTS HITS 3X",
                                              "", "", "", "", "", ""}; /* tier 1 items list what they change too */
static const uint8_t UP_COST[UP_COUNT] = {7, 6, 4, 12, 9, 4, 5, 7, 8, 4, 8, 9, 10, 9, 9, 12, 9, 9, 9, 8, 8, 8, 14, 14, 10, 12, 12, 14, 2, 2, 2, 2, 3, 4};
/* what each item changes: an upgrade and how many levels up or down; for Health it's max health
   itself, for Harvest the souls per wave */
typedef struct {
    int8_t stat, amount;
} Effect;
static const Effect ITEM_FX[12][3] = {
    {{UpDamage, 2}, {UpRate, -1}, {-1, 0}},                 /* masher */
    {{UpRate, 2}, {UpArmor, -1}, {-1, 0}},                  /* fryer */
    {{UpPierce, 2}, {UpRange, 1}, {UpSpeed, -1}},           /* peeler */
    {{UpSpeed, 2}, {UpRate, 1}, {UpHealth, -5}},            /* spudnik */
    {{UpHarvest, 6}, {UpSpeed, -1}, {-1, 0}},               /* compost */
    {{UpArmor, 2}, {UpSpeed, -1}, {UpRate, -1}},            /* pot lid */
    {{UpHealth, 3}, {-1, 0}, {-1, 0}},                      /* chips */
    {{UpSpeed, 1}, {-1, 0}, {-1, 0}},                       /* socks */
    {{UpMagnet, 1}, {-1, 0}, {-1, 0}},                      /* twine */
    {{UpRange, 1}, {-1, 0}, {-1, 0}},                       /* straw */
    {{UpHarvest, 2}, {-1, 0}, {-1, 0}},                     /* jar */
    {{UpRegen, 1}, {-1, 0}, {-1, 0}},                       /* plaster */
};
static const uint8_t UP_MAX[UP_COUNT] = {6, 5, 4, 3, 3, 4, 5, 4, 3, 3, 5, 3, 3, 3, 3, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

typedef struct {
    float x, y, vx, vy;
    int hp, maxhp, cool, hit, orb, w, h; /* orb: time until an onion ring can hurt it again */
    int chcool; /* time until your character's fire or thorns can hurt it again */
    int gcool;  /* time until the garlic can hurt it again */
    int mt;     /* the Pumpkin King: frames of his mutation left, he stands still while it runs */
    EnemyKind kind;
    bool alive;
    bool mut; /* the Pumpkin King has mutated */
} Enemy;

typedef struct {
    float x, y, vx, vy, life;
    int pierce, last; /* last: the monster this shot went through, so it doesn't hit it twice */
    int dmg, kind;    /* kind: ShPea, ShCarrot, ShCorn or ShBomb */
    float tx, ty;     /* where a beet bomb comes down */
    bool alive;
} Shot;
enum { ShPea, ShCarrot, ShCorn, ShBomb };

typedef struct {
    int x, y, r, t;
} Boom;

typedef struct {
    float x, y;
    int value;
    bool alive;
} Soul;

typedef struct {
    int x, y, t;
    EnemyKind kind;
    bool alive;
} Spawn;

typedef struct {
    int x, y, t;
} Puff;

typedef struct {
    FuriMutex* mutex;
    State st, back_to;
    uint32_t tick;
    /* the potato */
    float px, py, fx, fy; /* position and the way it faces */
    int hp, maxhp, inv, gun_cool, regen_t, soul_snd;
    bool up, down, left, right;
    /* the run */
    int wave, wave_t, spawn_t, souls, harvested, kills, best_wave, best_kills, msg_t, shake;
    int page; /* which page of the pause screen's list */
    bool boss_wave, boss_out, new_best;
    char msg[24];
    uint8_t lvl[UP_COUNT];
    /* the shop */
    uint8_t offer[3];
    bool sold[3], held[3]; /* held: kept for the next shop and through rerolls */
    int sel, rerolls, shop_lock; /* sel: 0-2 the cards, 3 Reroll, 4 Next wave */
    int pick; /* the weapon chosen before wave 1 */
    int ch, leech; /* the character you play, and kills since the leech last healed */
    int xp_carry;  /* the merchant's half XP: the half soul left over */
    uint8_t sprouted; /* how many times you sprouted back (Spud once, the Sprout once more) */
    int cook_t;       /* the pressure cooker's clock */
    int gold_carry;   /* the golden spud's half soul, kept for the next one */
    int still;     /* frames since you last walked (the couch potato sits down) */
    float tx, ty;  /* the twins' tater tot */
    int tot_cool, ember_t;
    struct {
        int x, y, t;
    } em[MAX_EMBERS]; /* the hot potato's trail of fire */
    int xp, plevel, lv_ups; /* XP towards the next level, your level, free upgrades still to choose */
    uint8_t lv_offer[3];
    int harvest, last_harvest;   /* souls you get after every wave, and how many you got after the last one */
    int8_t bonus[UP_COUNT];      /* what the items add to (or take from) the upgrades */
    Enemy en[MAX_ENEMIES];
    Shot peas[MAX_PEAS];
    Shot seeds[MAX_SEEDS];
    Soul so[MAX_SOULS];
    Spawn sp[MAX_SPAWNS];
    Puff pf[MAX_PUFFS];
    Boom bm[MAX_BOOMS];
    int wcool[4]; /* cooldowns of the four extra weapons */
} Game;

/* ---------- sound ---------- */
static const NotificationSequence seq_start = {
    &message_note_c5, &message_delay_50, &message_note_g5, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_hurt = {
    &message_vibro_on, &message_note_c3, &message_delay_50, &message_note_a2, &message_delay_50,
    &message_sound_off, &message_vibro_off, NULL};
static const NotificationSequence seq_move = {&message_note_c6, &message_delay_10, &message_sound_off, NULL};
static const NotificationSequence seq_hold = {&message_note_e5, &message_delay_25, &message_note_a5, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_unhold = {&message_note_a5, &message_delay_25, &message_note_e5, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_pause = {&message_note_e5, &message_delay_50, &message_note_c5, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_resume = {&message_note_c5, &message_delay_50, &message_note_e5, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_reroll = {
    &message_note_g5, &message_delay_25, &message_note_c6, &message_delay_25, &message_note_e6, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_weapon = {
    &message_note_c6, &message_delay_50, &message_note_e6, &message_delay_50, &message_note_g6, &message_delay_50,
    &message_note_c7, &message_delay_100, &message_sound_off, NULL};
static const NotificationSequence seq_soul = {&message_note_a6, &message_delay_10, &message_sound_off, NULL};
static const NotificationSequence seq_count = {&message_note_c5, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_bossdown = {
    &message_note_g4, &message_delay_50, &message_note_c5, &message_delay_50, &message_note_e5, &message_delay_50,
    &message_note_g5, &message_delay_50, &message_note_c6, &message_delay_250, &message_sound_off, NULL};
static const NotificationSequence seq_clear = {
    &message_note_c6, &message_delay_50, &message_note_e6, &message_delay_50, &message_note_g6,
    &message_delay_50, &message_note_c7, &message_delay_100, &message_sound_off, NULL};
static const NotificationSequence seq_buy = {&message_note_g6, &message_delay_25, &message_note_d7, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_nope = {&message_note_c4, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_boss = {
    &message_note_c4, &message_delay_100, &message_note_b3, &message_delay_100, &message_note_c4,
    &message_delay_100, &message_note_g3, &message_delay_250, &message_sound_off, NULL};
static const NotificationSequence seq_over = {
    &message_note_g4, &message_delay_100, &message_note_e4, &message_delay_100, &message_note_c4,
    &message_delay_250, &message_sound_off, NULL};
static const NotificationSequence seq_win = {
    &message_note_c6, &message_delay_100, &message_note_g6, &message_delay_100, &message_note_e6,
    &message_delay_100, &message_note_c7, &message_delay_250, &message_sound_off, NULL};

/* ---------- helpers ---------- */
static float rndf(float a, float b) {
    return a + (float)(rand() % 1000) / 1000.0f * (b - a);
}

static int rndi(int n) {
    return n > 0 ? rand() % n : 0;
}

static float clampf(float v, float a, float b) {
    return v < a ? a : (v > b ? b : v);
}

static int sprite_w(const char* const* s) {
    return (int)strlen(s[0]);
}

static void say(Game* g, const char* m) {
    strncpy(g->msg, m, sizeof(g->msg) - 1);
    g->msg[sizeof(g->msg) - 1] = 0;
    g->msg_t = 50;
}

/* ---------- numbers that follow from the upgrades ---------- */
/* an upgrade's level with what the items add or take away; can go below zero */
static int eff(const Game* g, int k) {
    int v = g->lvl[k] + g->bonus[k];
    if(k == UpDamage && g->ch == ChLeech && g->hp * 2 < g->maxhp) v += 1;
    if(k == UpArmor && g->ch == ChCouch && g->still >= COUCH_STILL) v += COUCH_ARMOR;
    return v;
}
/* the couch potato has sat down: everything fires twice as fast, and the cushions take a point off every hit */
static bool couch_boost(const Game* g) {
    return g->ch == ChCouch && g->still >= COUCH_STILL;
}
static int at_least(int v, int lo) {
    return v < lo ? lo : v;
}
/* XP needed for the next level */
static int xp_need(const Game* g) {
    return 12 + 12 * g->plevel;
}
/* souls into your pocket, without the XP */
static void bank_souls(Game* g, int v) {
    if(g->lvl[RaGold]) { /* the golden spud: half again as many souls (the XP stays the same) */
        g->gold_carry += v;
        v += g->gold_carry / 2;
        g->gold_carry %= 2;
    }
    g->souls += v;
    g->harvested += v;
}
/* souls you picked up yourself: into your pocket, and XP for them. Every level: +1 max HP and a free upgrade after the wave */
static void gain_souls(Game* g, int v) {
    bank_souls(g, v);
    if(g->ch == ChScholar)
        g->xp += 2 * v;
    else if(g->ch == ChMerchant) {
        g->xp += (v + g->xp_carry) / 2;
        g->xp_carry = (v + g->xp_carry) % 2;
    } else
        g->xp += v;
    while(g->xp >= xp_need(g)) {
        g->xp -= xp_need(g);
        g->plevel++;
        g->lv_ups++;
        g->maxhp++;
        g->hp++;
    }
}
static int pea_damage(const Game* g) {
    return at_least(3 + (g->lvl[WpPea] > 1 ? g->lvl[WpPea] - 1 : 0) + eff(g, UpDamage), 1);
}
static int fire_delay(const Game* g) {
    return at_least(16 - 2 * eff(g, UpRate), 4);
}
static float gun_range(const Game* g) {
    return (float)at_least(46 + 12 * eff(g, UpRange), 24);
}
static float walk_speed(const Game* g) {
    float v = 0.95f + 0.12f * eff(g, UpSpeed);
    return v < 0.5f ? 0.5f : v;
}
static float magnet(const Game* g) {
    return (float)at_least(12 + 10 * eff(g, UpMagnet), 6);
}
static int up_cost(const Game* g, int k) {
    int c = UP_COST[k] * (2 + g->lvl[k]) * (4 + g->wave) / 8;
    return g->ch == ChMerchant ? c * 17 / 20 : g->ch == ChScholar ? c * SCHOLAR_COST / 100 : c;
}
static int reroll_cost(const Game* g) {
    if(g->ch == ChMerchant && g->rerolls == 0) return 0;
    return 2 + g->rerolls + g->wave / 4;
}
static int wave_frames(int wave) {
    int s = 18 + wave;
    if(s > 36) s = 36;
    return s * FPS;
}

/* ---------- best run ---------- */
static void best_load(Game* g) {
    int v[2] = {0, 0};
    Storage* s = furi_record_open(RECORD_STORAGE);
    File* f = storage_file_alloc(s);
    if(storage_file_open(f, BEST_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        if(storage_file_read(f, v, sizeof(v)) != sizeof(v)) v[0] = v[1] = 0;
    }
    storage_file_close(f);
    storage_file_free(f);
    furi_record_close(RECORD_STORAGE);
    g->best_wave = v[0];
    g->best_kills = v[1];
}

static void best_save(Game* g) {
    int v[2] = {g->best_wave, g->best_kills};
    Storage* s = furi_record_open(RECORD_STORAGE);
    File* f = storage_file_alloc(s);
    if(storage_file_open(f, BEST_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) storage_file_write(f, v, sizeof(v));
    storage_file_close(f);
    storage_file_free(f);
    furi_record_close(RECORD_STORAGE);
}

/* ---------- the run ---------- */
static void clear_field(Game* g) {
    memset(g->en, 0, sizeof(g->en));
    memset(g->peas, 0, sizeof(g->peas));
    memset(g->seeds, 0, sizeof(g->seeds));
    memset(g->so, 0, sizeof(g->so));
    memset(g->sp, 0, sizeof(g->sp));
    memset(g->pf, 0, sizeof(g->pf));
    memset(g->bm, 0, sizeof(g->bm));
    memset(g->wcool, 0, sizeof(g->wcool));
    memset(g->em, 0, sizeof(g->em));
}

static void start_wave(Game* g) {
    clear_field(g);
    g->wave++;
    g->wave_t = wave_frames(g->wave);
    g->spawn_t = 20;
    g->boss_wave = (g->wave == 10 || g->wave == LAST_WAVE);
    g->boss_out = false;
    if(g->ch != ChLeech || g->wave == 1) g->hp = g->maxhp; /* every wave starts with full health, except for the leech */
    g->inv = 30;
    g->px = 60;
    g->py = 34;
    g->tx = g->px - 9;
    g->ty = g->py + 1;
    g->tot_cool = 20;
    g->still = 0;
    g->ember_t = 0;
    g->cook_t = 0;
    char m[24];
    if(g->boss_wave)
        snprintf(m, sizeof(m), "WAVE %d: BOSS!", g->wave);
    else
        snprintf(m, sizeof(m), "WAVE %d", g->wave);
    say(g, m);
}

static void game_reset(Game* g) {
    g->wave = 0;
    g->souls = 0;
    g->harvested = 0;
    g->kills = 0;
    g->harvest = 0;
    memset(g->bonus, 0, sizeof(g->bonus));
    g->last_harvest = 0;
    g->maxhp = START_HP;
    g->soul_snd = 0;
    g->gun_cool = 10;
    g->regen_t = 0;
    g->fx = 1;
    g->fy = 0;
    g->shake = 0;
    g->new_best = false;
    memset(g->lvl, 0, sizeof(g->lvl));
    memset(g->held, 0, sizeof(g->held));
    g->xp = 0;
    g->xp_carry = 0;
    g->sprouted = 0;
    g->gold_carry = 0;
    g->leech = 0;
    g->plevel = 0;
    g->lv_ups = 0;
    start_wave(g);
}

static void puff(Game* g, int x, int y) {
    for(int i = 0; i < MAX_PUFFS; i++)
        if(g->pf[i].t <= 0) {
            g->pf[i].x = x;
            g->pf[i].y = y;
            g->pf[i].t = 8;
            return;
        }
}

static void drop_soul(Game* g, float x, float y, int value) {
    for(int i = 0; i < MAX_SOULS; i++)
        if(!g->so[i].alive) {
            g->so[i].alive = true;
            g->so[i].x = x;
            g->so[i].y = y;
            g->so[i].value = value;
            return;
        }
    if(value > 0) gain_souls(g, value); /* no room on the floor: straight into the pocket */
}

static void enemy_init(Game* g, Enemy* e, EnemyKind k, float x, float y) {
    static const int base_hp[] = {4, 3, 6, 14, 150};
    memset(e, 0, sizeof(Enemy));
    e->alive = true;
    e->kind = k;
    e->x = x;
    e->y = y;
    /* monsters get tougher every wave, and faster toward the end */
    float w1 = (float)(g->wave - 1), scale = 1.0f + HP_LIN * w1 + HP_QUAD * w1 * w1;
    if(k == EnBoss) scale = (g->wave >= LAST_WAVE) ? BOSS_HP_20 : BOSS_HP_10;
    e->maxhp = e->hp = (int)(base_hp[k] * scale + 0.5f);
    e->cool = 60 + rndi(60);
    const char* const* s = k == EnGhoul ? SPR_GHOUL : k == EnBat ? SPR_BAT : k == EnEye ? SPR_EYE : k == EnBrute ? SPR_BRUTE : SPR_BOSS;
    e->w = sprite_w(s);
    e->h = k == EnBat ? 5 : k == EnBrute ? 9 : k == EnBoss ? 13 : 7;
}

static Enemy* free_enemy(Game* g) {
    for(int i = 0; i < MAX_ENEMIES; i++)
        if(!g->en[i].alive) return &g->en[i];
    return NULL;
}

static EnemyKind pick_kind(const Game* g) {
    int w = g->wave, r = rndi(100);
    if(w >= 9 && r < 12) return EnBrute;
    if(w >= 5 && r < 30) return EnEye;
    if(w >= 3 && r < 55) return EnBat;
    return EnGhoul;
}

/* a blinking cross shows where a monster is about to come up, never right on top of you */
static void add_spawn(Game* g, EnemyKind k) {
    for(int i = 0; i < MAX_SPAWNS; i++)
        if(!g->sp[i].alive) {
            for(int t = 0; t < 30; t++) {
                int x = 2 + rndi(SCREEN_W - 16), y = TOP + 2 + rndi(SCREEN_H - TOP - 14);
                float dx = x - g->px, dy = y - g->py;
                if(dx * dx + dy * dy > 30 * 30) {
                    g->sp[i].alive = true;
                    g->sp[i].x = x;
                    g->sp[i].y = y;
                    g->sp[i].t = 36;
                    g->sp[i].kind = k;
                    return;
                }
            }
            return;
        }
}

/* standing on a spot where a monster is about to come up? Then it comes up a bit farther away */
static void keep_away(const Game* g, Spawn* s) {
    float cx = g->px + 3, cy = g->py + 3, dx = s->x + 3 - cx, dy = s->y + 3 - cy, d = sqrtf(dx * dx + dy * dy);
    if(d >= 18) return;
    if(d < 0.5f) {
        dx = -g->fx; /* right on top of it: behind you */
        dy = -g->fy;
        d = sqrtf(dx * dx + dy * dy);
        if(d < 0.01f) {
            dx = 1;
            d = 1;
        }
    }
    for(int side = 0; side < 2; side++) {
        float k = (side ? -24.0f : 24.0f) / d;
        int x = (int)(cx + dx * k) - 3, y = (int)(cy + dy * k) - 3;
        if(x < 2) x = 2;
        if(x > SCREEN_W - 14) x = SCREEN_W - 14;
        if(y < TOP + 2) y = TOP + 2;
        if(y > SCREEN_H - 12) y = SCREEN_H - 12;
        float ex = x + 3 - cx, ey = y + 3 - cy;
        if(ex * ex + ey * ey >= 18 * 18 || side == 1) {
            s->x = x;
            s->y = y;
            return;
        }
    }
}

/* mult: how many times the normal seed damage this one does (the mutated king's seeds hurt more) */
static void fire_seed(Game* g, float x, float y, float dx, float dy, float speed, int mult) {
    float d = sqrtf(dx * dx + dy * dy);
    if(d < 0.01f) return;
    for(int i = 0; i < MAX_SEEDS; i++)
        if(!g->seeds[i].alive) {
            Shot* s = &g->seeds[i];
            s->alive = true;
            s->x = x;
            s->y = y;
            s->vx = dx / d * speed;
            s->vy = dy / d * speed;
            s->life = 200;
            s->dmg = mult;
            return;
        }
}

/* what a touch costs you: every kind hits in its own way, and harder as the waves go on */
static int touch_damage(const Game* g, EnemyKind k) {
    switch(k) {
    case EnGhoul:
        return 2 + g->wave / DMG_STEP;
    case EnBat:
    case EnEye:
        return 1 + g->wave / (DMG_STEP + 2);
    case EnBrute:
        return 4 + g->wave / (DMG_STEP - 1);
    default:
        return g->wave >= LAST_WAVE ? BOSS_DMG_20 : BOSS_DMG_10;
    }
}
static int seed_damage(const Game* g) {
    return 2 + g->wave / (DMG_STEP + 1);
}

static void hurt(Game* g, int dmg, NotificationApp* n) {
    if(g->inv > 0) return;
    if(g->lvl[RaClover] && rndi(4) == 0) { /* the clover: one hit in four misses */
        g->inv = 30;
        say(g, "LUCKY!");
        return;
    }
    /* armor takes 1 off every hit for each level, but never more than half of the hit */
    int a = eff(g, UpArmor), least = (dmg + 1) / 2;
    dmg -= a;
    if(a > 0 && dmg < least) dmg = least;
    if(dmg < 1) dmg = 1;
    g->hp -= dmg;
    g->inv = 40;
    g->shake = 6;
    if(n) notification_message(n, &seq_hurt);
}

/* an upgrade that does nothing for the weapons you have: Multi is for peas, Pierce for peas and popcorn */
static bool useless(const Game* g, int k) {
    if(k == UpMulti) return g->lvl[WpPea] == 0;
    if(k == UpPierce) return g->lvl[WpPea] == 0 && g->lvl[WpCorn] == 0;
    return false;
}

/* is upgrade k already on another card (one that's held, or one rolled before card i)? */
static bool on_other_card(const Game* g, int i, int k) {
    for(int j = 0; j < 3; j++)
        if(j != i && (g->held[j] || j < i) && g->offer[j] == k) return true;
    return false;
}

static int rare_chance(const Game* g) {
    if(g->plevel < RARE_FROM) return 0;
    int c = RARE_BASE + RARE_STEP * (g->plevel - RARE_FROM);
    return c > RARE_MAX ? RARE_MAX : c;
}

/* the item on a card: the first waves only have the cheap tier 1 ones, later the six of tier 2 join in */
static int roll_item(const Game* g) {
    if(g->wave < TIER2_FROM) return FIRST_COMMON + rndi(COMMONS);
    int r = rndi(COMMONS + 6);
    return r < COMMONS ? FIRST_COMMON + r : FIRST_ITEM + r - COMMONS;
}

static void roll_offers(Game* g) {
    for(int i = 0; i < 3; i++) {
        if(g->held[i]) {
            g->sold[i] = false;
            continue;
        }
        int k = 0;
        /* the first shops always have something cheap: a tier 1 item on the first card */
        bool sure = (i == 0 && g->wave <= COMMON_SURE);
        for(int t = 0; t < 50; t++) {
            if(sure && t < 25) {
                k = FIRST_COMMON + rndi(COMMONS);
                if(!on_other_card(g, i, k) && g->lvl[k] < UP_MAX[k]) break;
                continue;
            }
            /* mostly upgrades, now and then a weapon, less often an item */
            int r = rndi(100);
            k = r < 18 ? roll_item(g) : r < 38 ? FIRST_WEAPON + rndi(WEAPONS) : rndi(FIRST_WEAPON);
            /* a rare item instead: the higher your level, the more often */
            if(rndi(100) < rare_chance(g)) k = FIRST_RARE + rndi(RARES);
            if(useless(g, k)) continue;
            if(!on_other_card(g, i, k) && g->lvl[k] < UP_MAX[k]) break;
        }
        g->offer[i] = (uint8_t)k;
        g->sold[i] = on_other_card(g, i, k) || g->lvl[k] >= UP_MAX[k]; /* nothing left to offer here */
    }
}

static void open_shop(Game* g) {
    g->st = StShop;
    g->sel = 0;
    g->rerolls = 0;
    g->shop_lock = 20; /* keys still held from the wave can't buy or start anything */
    roll_offers(g);
}

/* a level up: three different upgrades to choose one from, for free */
static void open_level(Game* g) {
    g->st = StLevel;
    g->sel = 1;
    g->shop_lock = 20;
    for(int i = 0; i < 3; i++) {
        int k = 0;
        for(int t = 0; t < 60; t++) {
            k = rndi(FIRST_WEAPON);
            if(useless(g, k)) continue;
            bool dup = false;
            for(int j = 0; j < i; j++)
                if(g->lv_offer[j] == k) dup = true;
            if(!dup && g->lvl[k] < UP_MAX[k]) break;
        }
        g->lv_offer[i] = (uint8_t)k;
    }
}

static void end_wave(Game* g, NotificationApp* n) {
    /* the souls still on the floor are harvested too, but only the ones you picked up yourself gave XP
       (after a boss they all do: there was no time to pick them up) */
    int left = 0;
    for(int i = 0; i < MAX_SOULS; i++)
        if(g->so[i].alive && g->so[i].value > 0) left += g->so[i].value;
    if(g->boss_wave)
        gain_souls(g, left);
    else
        bank_souls(g, left);
    clear_field(g);
    /* Harvest: souls for every wave you survive, and the harvest grows a little each time */
    g->last_harvest = g->harvest;
    if(g->ch == ChMerchant) {
        /* interest: a soul for every ten in your pocket, five at most */
        int interest = g->souls / 10 > 5 ? 5 : g->souls / 10;
        g->souls += interest;
        g->harvested += interest;
        g->last_harvest += interest;
    }
    g->souls += g->harvest;
    g->harvested += g->harvest;
    if(g->harvest > 0) g->harvest += g->harvest / 10 > 1 ? g->harvest / 10 : 1;
    if(g->wave >= LAST_WAVE) {
        g->st = StWin;
        g->tick = 0;
        if(g->wave > g->best_wave || (g->wave == g->best_wave && g->kills > g->best_kills)) {
            g->best_wave = g->wave;
            g->best_kills = g->kills;
            g->new_best = true;
            best_save(g);
        }
        if(n) notification_message(n, &seq_win);
        return;
    }
    if(n) notification_message(n, &seq_clear);
    if(g->lv_ups > 0)
        open_level(g);
    else
        open_shop(g);
}

static void game_over(Game* g, NotificationApp* n) {
    g->st = StOver;
    g->tick = 0;
    if(g->wave > g->best_wave || (g->wave == g->best_wave && g->kills > g->best_kills)) {
        g->best_wave = g->wave;
        g->best_kills = g->kills;
        g->new_best = true;
        best_save(g);
    }
    if(n) notification_message(n, &seq_over);
}

static void kill_enemy(Game* g, Enemy* e) {
    static const int worth[] = {1, 1, 2, 3, 30};
    e->alive = false;
    g->kills++;
    if(g->ch == ChLeech && ++g->leech >= LEECH_KILLS) {
        g->leech = 0;
        if(g->hp < g->maxhp) g->hp++;
    }
    puff(g, (int)(e->x + e->w / 2), (int)(e->y + e->h / 2));
    if(e->kind == EnBoss) {
        for(int i = 0; i < 10; i++) drop_soul(g, e->x + rndf(0, 14), e->y + rndf(0, 12), 3);
    } else {
        drop_soul(g, e->x + e->w / 2 - 1, e->y + e->h / 2 - 1, worth[e->kind]);
        /* a boss fight is long: now and then one of his monsters leaves a heart (a soul worth -1) */
        if(g->boss_wave && g->boss_out && rndi(HEART_ODDS) == 0) drop_soul(g, e->x + e->w / 2 - 2 + rndf(-4, 4), e->y + e->h / 2 - 2 + rndf(-4, 4), -1);
    }
}

static Shot* new_shot(Game* g, int kind, float x, float y, float vx, float vy, float life, int dmg, int pierce) {
    for(int i = 0; i < MAX_PEAS; i++)
        if(!g->peas[i].alive) {
            Shot* s = &g->peas[i];
            memset(s, 0, sizeof(Shot));
            s->alive = true;
            s->kind = kind;
            s->x = x;
            s->y = y;
            s->vx = vx;
            s->vy = vy;
            s->life = life;
            s->dmg = (g->lvl[RaSalt] && rndi(4) == 0) ? dmg * 3 : dmg;
            s->pierce = pierce;
            s->last = -1;
            return s;
        }
    return NULL;
}

/* the nearest monster within reach, or NULL */
static Enemy* nearest(Game* g, float cx, float cy, float reach) {
    float best = reach * reach;
    Enemy* tgt = NULL;
    for(int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* e = &g->en[i];
        if(!e->alive) continue;
        float dx = e->x + e->w / 2.0f - cx, dy = e->y + e->h / 2.0f - cy, d = dx * dx + dy * dy;
        if(d < best) {
            best = d;
            tgt = e;
        }
    }
    return tgt;
}

/* a weapon's wait between shots: shorter with every level, and with the Rate upgrade */
static int weapon_delay(const Game* g, int base, int per_level, int w) {
    int d = (base - per_level * (g->lvl[w] - 1)) * fire_delay(g) / 16;
    return d < 8 ? 8 : d;
}

/* the direction of the 16 rays of a blast or a popcorn burst, times 100 */
static const int8_t RAY[16][2] = {{100, 0}, {92, 38}, {71, 71}, {38, 92}, {0, 100}, {-38, 92}, {-71, 71}, {-92, 38},
                                  {-100, 0}, {-92, -38}, {-71, -71}, {-38, -92}, {0, -100}, {38, -92}, {71, -71}, {92, -38}};

static void weapons(Game* g) {
    float cx = g->px + 3, cy = g->py + 3;
    int bonus = eff(g, UpDamage);
    for(int w = 0; w < 4; w++) {
        if(g->wcool[w] > 0) g->wcool[w]--;
        if(couch_boost(g) && (g->tick & COUCH_TICK) == COUCH_TICK && g->wcool[w] > 0) g->wcool[w]--;
    }
    /* carrots: slow, and they go through every monster on the way */
    if(g->lvl[WpCarrot] > 0 && g->wcool[0] == 0) {
        Enemy* t = nearest(g, cx, cy, gun_range(g) + 20);
        if(t) {
            float dx = t->x + t->w / 2.0f - cx, dy = t->y + t->h / 2.0f - cy, d = sqrtf(dx * dx + dy * dy);
            if(d < 0.01f) d = 0.01f;
            new_shot(g, ShCarrot, cx - 1, cy - 1, dx / d * 1.8f, dy / d * 1.8f, 70, at_least(4 + 2 * g->lvl[WpCarrot] + bonus, 1), 99);
            g->wcool[0] = weapon_delay(g, 66, 12, WpCarrot);
        }
    }
    /* popcorn: kernels in all directions, not far */
    int reach = at_least(eff(g, UpRange), 0);
    if(g->lvl[WpCorn] > 0 && g->wcool[2] == 0 && nearest(g, cx, cy, 34 + 5 * reach)) {
        for(int k = 0; k < 16; k++)
            new_shot(g, ShCorn, cx - 1, cy - 1, RAY[k][0] * 0.022f, RAY[k][1] * 0.022f, 14 + 2 * reach, at_least(2 + 2 * g->lvl[WpCorn] + bonus, 1),
                     at_least(eff(g, UpPierce), 0));
        g->wcool[2] = weapon_delay(g, 56, 8, WpCorn);
    }
    /* beet bombs: lobbed onto a monster, then a blast that hurts all around */
    if(g->lvl[WpBeet] > 0 && g->wcool[3] == 0) {
        Enemy* t = nearest(g, cx, cy, gun_range(g) + 30);
        if(t) {
            float tx = t->x + t->w / 2.0f, ty = t->y + t->h / 2.0f;
            Shot* s = new_shot(g, ShBomb, cx - 1, cy - 1, (tx - cx) / 20.0f, (ty - cy) / 20.0f, 20, at_least(5 + 3 * g->lvl[WpBeet] + bonus, 1), 0);
            if(s) {
                s->tx = tx;
                s->ty = ty;
            }
            g->wcool[3] = weapon_delay(g, 76, 14, WpBeet);
        }
    }
}

/* where onion ring k is now */
static int onion_rings(const Game* g) {
    return g->lvl[WpOnion] > 0 ? g->lvl[WpOnion] + 1 : 0; /* two rings to start with, one more for every level */
}
static void onion_pos(const Game* g, int k, int* x, int* y) {
    int n = onion_rings(g);
    float a = g->tick * 0.12f + k * 6.2832f / n, r = 12.0f + 2.0f * at_least(eff(g, UpRange), 0);
    *x = (int)(g->px + 3 + cosf(a) * r);
    *y = (int)(g->py + 3 + sinf(a) * r * 0.83f);
}

/* onion rings hurt every monster they touch, each monster once every half second */
static void onions(Game* g) {
    int n = onion_rings(g);
    for(int i = 0; i < MAX_ENEMIES; i++)
        if(g->en[i].orb > 0) g->en[i].orb--;
    for(int k = 0; k < n; k++) {
        int ox, oy;
        onion_pos(g, k, &ox, &oy);
        for(int i = 0; i < MAX_ENEMIES; i++) {
            Enemy* e = &g->en[i];
            if(!e->alive || e->orb > 0) continue;
            if(ox + 3 > e->x && ox - 2 < e->x + e->w && oy + 3 > e->y && oy - 2 < e->y + e->h) {
                e->hp -= at_least(ONION_HIT + 2 * g->lvl[WpOnion] + eff(g, UpDamage), 1);
                e->hit = 3;
                e->orb = couch_boost(g) ? 10 : 15;
                if(e->hp <= 0) kill_enemy(g, e);
            }
        }
    }
}

static void blast(Game* g, int x, int y, int r, int dmg) {
    for(int i = 0; i < MAX_BOOMS; i++)
        if(g->bm[i].t <= 0) {
            g->bm[i].x = x;
            g->bm[i].y = y;
            g->bm[i].r = r;
            g->bm[i].t = 8;
            break;
        }
    for(int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* e = &g->en[i];
        if(!e->alive) continue;
        float dx = e->x + e->w / 2.0f - x, dy = e->y + e->h / 2.0f - y, rr = r + e->w / 2.0f;
        if(dx * dx + dy * dy <= rr * rr) {
            e->hp -= dmg;
            e->hit = 3;
            if(e->hp <= 0) kill_enemy(g, e);
        }
    }
}

/* the pea gun aims at the nearest monster in range and fires by itself */
static void shoot(Game* g) {
    if(g->lvl[WpPea] == 0) return; /* you started with another weapon and haven't bought the pea gun */
    if(g->gun_cool > 0) {
        g->gun_cool--;
        if(couch_boost(g) && (g->tick & COUCH_TICK) == COUCH_TICK && g->gun_cool > 0) g->gun_cool--;
        return;
    }
    float cx = g->px + 3, cy = g->py + 3, r = gun_range(g), best = r * r;
    Enemy* tgt = NULL;
    for(int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* e = &g->en[i];
        if(!e->alive) continue;
        float dx = e->x + e->w / 2.0f - cx, dy = e->y + e->h / 2.0f - cy, d = dx * dx + dy * dy;
        if(d < best) {
            best = d;
            tgt = e;
        }
    }
    if(!tgt) return;
    float dx = tgt->x + tgt->w / 2.0f - cx, dy = tgt->y + tgt->h / 2.0f - cy, d = sqrtf(dx * dx + dy * dy);
    if(d < 0.01f) d = 0.01f;
    float a = atan2f(dy, dx);
    int n = 1 + at_least(eff(g, UpMulti), 0);
    for(int k = 0; k < n; k++) {
        float aa = a + (k - (n - 1) / 2.0f) * 0.22f;
        new_shot(g, ShPea, cx - 1, cy - 1, cosf(aa) * 2.6f, sinf(aa) * 2.6f, r / 2.6f + 2, pea_damage(g), at_least(eff(g, UpPierce), 0));
    }
    g->fx = dx / d;
    g->fy = dy / d;
    g->gun_cool = fire_delay(g);
}

/* the twins' tater tot trails behind you and shoots peas of its own, a bit slower than you */
static void tot(Game* g) {
    float dx = g->px + 1 - g->tx, dy = g->py + 1 - g->ty, d = sqrtf(dx * dx + dy * dy);
    if(d > 9) {
        float step = d - 9 > 1.6f ? 1.6f : d - 9;
        g->tx += dx / d * step;
        g->ty += dy / d * step;
    }
    if(g->tot_cool > 0) {
        g->tot_cool--;
        return;
    }
    float cx = g->tx + 2, cy = g->ty + 2, r = gun_range(g);
    Enemy* t = nearest(g, cx, cy, r);
    if(!t) return;
    float ex = t->x + t->w / 2.0f - cx, ey = t->y + t->h / 2.0f - cy, ed = sqrtf(ex * ex + ey * ey);
    if(ed < 0.01f) ed = 0.01f;
    new_shot(g, ShPea, cx - 1, cy - 1, ex / ed * 2.6f, ey / ed * 2.6f, r / 2.6f + 2, pea_damage(g), at_least(eff(g, UpPierce), 0));
    g->tot_cool = fire_delay(g) * 5 / 4;
}

/* the hot potato drops fire while it walks; a monster standing in it burns every 12 frames */
static void embers(Game* g, bool walked) {
    if(walked && ++g->ember_t >= 6) {
        g->ember_t = 0;
        int k = 0;
        for(int i = 0; i < MAX_EMBERS; i++)
            if(g->em[i].t < g->em[k].t) k = i; /* a free one, or else the oldest */
        g->em[k].x = (int)g->px + 3;
        g->em[k].y = (int)g->py + 5;
        g->em[k].t = 60;
    }
    int dmg = at_least(2 + g->wave / 3 + eff(g, UpDamage) / 2, 1);
    for(int i = 0; i < MAX_EMBERS; i++) {
        if(g->em[i].t <= 0) continue;
        g->em[i].t--;
        for(int j = 0; j < MAX_ENEMIES; j++) {
            Enemy* e = &g->en[j];
            if(!e->alive || e->chcool > 0) continue;
            if(g->em[i].x + 2 > e->x && g->em[i].x - 1 < e->x + e->w && g->em[i].y + 2 > e->y && g->em[i].y - 2 < e->y + e->h) {
                e->hp -= dmg;
                e->hit = 3;
                e->chcool = 12;
                if(e->hp <= 0) kill_enemy(g, e);
            }
        }
    }
}

static void move_enemy(Game* g, Enemy* e, NotificationApp* n) {
    float cx = e->x + e->w / 2.0f, cy = e->y + e->h / 2.0f;
    float dx = g->px + 3 - cx, dy = g->py + 3 - cy, d = sqrtf(dx * dx + dy * dy);
    if(d < 0.01f) d = 0.01f;
    float ux = dx / d, uy = dy / d;
    float sp = 1.0f + SPEED_GROW * (g->wave - 1);
    if(g->lvl[RaGarlic] && d < GARLIC_R) {
        /* the garlic's smell: monsters near you wilt, and drag their feet a little */
        sp *= e->kind == EnBoss ? 0.85f : 0.7f;
        if(e->gcool > 0)
            e->gcool--;
        else {
            e->hp -= GARLIC_HIT + g->wave / GARLIC_DIV + at_least(eff(g, UpDamage), 0) / 2;
            e->hit = 3;
            e->gcool = GARLIC_TICK;
            if(e->hp <= 0) {
                kill_enemy(g, e);
                return;
            }
        }
    }
    switch(e->kind) {
    case EnGhoul:
        e->x += ux * 0.36f * sp;
        e->y += uy * 0.36f * sp;
        break;
    case EnBat: {
        float wob = sinf((g->tick + (int)(e->x * 7)) * 0.2f);
        e->x += ux * 0.58f * sp - uy * wob * 0.5f;
        e->y += uy * 0.58f * sp + ux * wob * 0.5f;
        break;
    }
    case EnEye:
        /* keeps its distance and spits seeds */
        if(d > 38) {
            e->x += ux * 0.3f * sp;
            e->y += uy * 0.3f * sp;
        } else if(d < 28) {
            e->x -= ux * 0.25f * sp;
            e->y -= uy * 0.25f * sp;
        }
        if(--e->cool <= 0) {
            fire_seed(g, cx - 1, cy - 1, dx, dy, 0.9f, 1);
            e->cool = 120;
        }
        break;
    case EnBrute:
        e->x += ux * 0.26f * sp;
        e->y += uy * 0.26f * sp;
        break;
    case EnBoss: {
        /* the Pumpkin King mutates at half health: twice as fast, and everything he does hurts twice as much */
        if(g->wave >= LAST_WAVE && !e->mut && MUT_AT > 0 && e->hp * 100 <= e->maxhp * MUT_AT) {
            e->mut = true;
            e->mt = MUT_PAUSE;
            say(g, "MUTATION!");
            notification_message(n, &seq_boss);
        }
        if(e->mt > 0) {
            e->mt--; /* he stands still while he changes */
            break;
        }
        float ms = e->mut ? MUT_SPEED : 1.0f;
        e->x += ux * 0.22f * sp * ms;
        e->y += uy * 0.22f * sp * ms;
        if(--e->cool <= 0) {
            /* a ring of seeds, and now and then a few ghouls */
            int ring = g->wave >= LAST_WAVE ? 10 : 6;
            for(int k = 0; k < ring; k++) {
                float a = k * 6.2832f / ring + g->tick * 0.05f;
                fire_seed(g, cx - 1, cy - 1, cosf(a), sinf(a), 0.8f, e->mut ? MUT_DMG : 1);
            }
            if(rndi(2) == 0) {
                add_spawn(g, EnGhoul);
                add_spawn(g, EnGhoul);
            }
            e->cool = g->wave >= LAST_WAVE ? 80 : 110;
        }
        break;
    }
    }
    e->x = clampf(e->x, 0, SCREEN_W - e->w);
    e->y = clampf(e->y, TOP, SCREEN_H - e->h);
    if(e->hit > 0) e->hit--;
    if(e->chcool > 0) e->chcool--;
    /* touching the potato hurts */
    if(g->px + 1 < e->x + e->w && g->px + 6 > e->x && g->py + 1 < e->y + e->h && g->py + 6 > e->y) {
        hurt(g, touch_damage(g, e->kind) * (e->mut ? MUT_DMG : 1), n);
        if(g->ch == ChTank && e->chcool == 0) {
            /* the tank's thorns: the monster is hurt too, and thrown back unless it's the boss */
            e->hp -= 2 + g->wave / 4 + at_least(eff(g, UpArmor), 0);
            e->hit = 3;
            e->chcool = 30;
            if(e->kind != EnBoss) {
                e->x = clampf(e->x - ux * 10, 0, SCREEN_W - e->w);
                e->y = clampf(e->y - uy * 10, TOP, SCREEN_H - e->h);
            }
            if(e->hp <= 0) kill_enemy(g, e);
        }
    }
}

/* monsters push each other apart a little, so they don't melt into one */
static void separate(Game* g) {
    for(int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* a = &g->en[i];
        if(!a->alive) continue;
        for(int j = i + 1; j < MAX_ENEMIES; j++) {
            Enemy* b = &g->en[j];
            if(!b->alive) continue;
            float dx = (b->x + b->w / 2.0f) - (a->x + a->w / 2.0f), dy = (b->y + b->h / 2.0f) - (a->y + a->h / 2.0f);
            float minx = (a->w + b->w) / 2.0f, miny = (a->h + b->h) / 2.0f;
            if(fabsf(dx) < minx && fabsf(dy) < miny) {
                float push = 0.25f;
                float sx = dx >= 0 ? push : -push, sy = dy >= 0 ? push : -push;
                if(a->kind != EnBoss) {
                    a->x -= sx;
                    a->y -= sy;
                }
                if(b->kind != EnBoss) {
                    b->x += sx;
                    b->y += sy;
                }
            }
        }
    }
}

static void game_update(Game* g, NotificationApp* n) {
    g->tick++;
    if(g->msg_t > 0) g->msg_t--;
    for(int i = 0; i < MAX_PUFFS; i++)
        if(g->pf[i].t > 0) g->pf[i].t--;
    if((g->st == StShop || g->st == StLevel) && g->shop_lock > 0) g->shop_lock--;
    if(g->st != StPlay) return;
    if(g->shake > 0) g->shake--;
    if(g->soul_snd > 0) g->soul_snd--;

    /* walking */
    float mx = (g->right ? 1.0f : 0.0f) - (g->left ? 1.0f : 0.0f), my = (g->down ? 1.0f : 0.0f) - (g->up ? 1.0f : 0.0f);
    if(mx != 0 && my != 0) {
        mx *= 0.7071f;
        my *= 0.7071f;
    }
    float sp = walk_speed(g);
    g->px = clampf(g->px + mx * sp, 0, SCREEN_W - 7);
    g->py = clampf(g->py + my * sp, TOP, SCREEN_H - 7);
    bool walked = (mx != 0 || my != 0);
    if(walked)
        g->still = 0;
    else if(g->still < 1000)
        g->still++;
    if(g->inv > 0) g->inv--;
    if(g->lvl[RaCooker] && ++g->cook_t >= 8 * FPS) { /* the pressure cooker blows off steam */
        g->cook_t = 0;
        g->shake = 4;
        blast(g, (int)g->px + 3, (int)g->py + 3, 26, 6 + 2 * g->wave + 2 * at_least(eff(g, UpDamage), 0));
    }
    if(eff(g, UpRegen) > 0 && g->hp < g->maxhp && ++g->regen_t >= at_least(9 - 2 * eff(g, UpRegen), 2) * FPS) {
        g->regen_t = 0;
        g->hp++;
    }

    /* the wave clock and new monsters */
    if(g->boss_wave && !g->boss_out && g->wave_t < wave_frames(g->wave) - 2 * FPS) {
        Enemy* e = free_enemy(g);
        if(e) {
            enemy_init(g, e, EnBoss, SCREEN_W / 2 - 7, TOP);
            if(g->py < TOP + 24) e->y = SCREEN_H - 13;
            g->boss_out = true;
            say(g, "THE PUMPKIN KING");
            notification_message(n, &seq_boss);
        }
    }
    if(!g->boss_wave && (g->wave_t == 3 * FPS + 1 || g->wave_t == 2 * FPS + 1 || g->wave_t == FPS + 1))
        notification_message(n, &seq_count);
    if(!g->boss_wave && --g->wave_t <= 0) {
        end_wave(g, n);
        return;
    }
    if(g->boss_wave && g->wave_t > 0) g->wave_t--;
    /* monsters keep coming; in a boss wave, once the boss is out, even more of them */
    if((!g->boss_wave || g->boss_out) && --g->spawn_t <= 0) {
        int every = SPAWN_BASE - g->wave * 3 / 2;
        if(every < 22) every = 22;
        if(g->boss_wave) every = every * BOSS_SPAWN_PCT / 100;
        g->spawn_t = every;
        int group = 1 + g->wave / 6 + (g->boss_wave ? BOSS_GROUP : 0);
        for(int k = 0; k < group; k++) add_spawn(g, pick_kind(g));
    }
    for(int i = 0; i < MAX_SPAWNS; i++) {
        Spawn* s = &g->sp[i];
        if(!s->alive) continue;
        keep_away(g, s);
        if(--s->t <= 0) {
            s->alive = false;
            Enemy* e = free_enemy(g);
            if(e) enemy_init(g, e, s->kind, s->x, s->y);
        }
    }

    shoot(g);
    weapons(g);
    onions(g);
    if(g->ch == ChTwins) tot(g);
    if(g->ch == ChHot) embers(g, walked);
    for(int i = 0; i < MAX_BOOMS; i++)
        if(g->bm[i].t > 0) g->bm[i].t--;

    /* peas, carrots, popcorn and beet bombs */
    for(int i = 0; i < MAX_PEAS; i++) {
        Shot* s = &g->peas[i];
        if(!s->alive) continue;
        s->x += s->vx;
        s->y += s->vy;
        s->life -= 1;
        if(s->kind == ShBomb) {
            /* a beet bomb only lands where it was thrown */
            if(s->life <= 0) {
                s->alive = false;
                blast(g, (int)s->tx, (int)s->ty, 9 + 2 * g->lvl[WpBeet], s->dmg);
            }
            continue;
        }
        if(s->life <= 0 || s->x < -2 || s->y < TOP - 2 || s->x > SCREEN_W || s->y > SCREEN_H) {
            s->alive = false;
            continue;
        }
        int sz = s->kind == ShCarrot ? 3 : 2;
        for(int j = 0; j < MAX_ENEMIES; j++) {
            Enemy* e = &g->en[j];
            if(!e->alive || j == s->last) continue;
            if(s->x + sz > e->x && s->x < e->x + e->w && s->y + sz > e->y && s->y < e->y + e->h) {
                e->hp -= s->dmg;
                e->hit = 3;
                if(e->hp <= 0) kill_enemy(g, e);
                if(s->pierce-- <= 0) {
                    s->alive = false;
                    break;
                }
                /* a piercing pea moves on past this monster */
                s->last = j;
            }
        }
    }

    /* monsters */
    bool boss_alive = false;
    for(int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* e = &g->en[i];
        if(!e->alive) continue;
        move_enemy(g, e, n);
        if(e->alive && e->kind == EnBoss) boss_alive = true;
    }
    separate(g);

    /* seeds */
    for(int i = 0; i < MAX_SEEDS; i++) {
        Shot* s = &g->seeds[i];
        if(!s->alive) continue;
        s->x += s->vx;
        s->y += s->vy;
        if(--s->life <= 0 || s->x < -3 || s->y < TOP - 3 || s->x > SCREEN_W || s->y > SCREEN_H) {
            s->alive = false;
            continue;
        }
        if(ONION_BLOCK) /* an onion ring in the way stops it */
            for(int k = 0; k < onion_rings(g) && s->alive; k++) {
                int ox, oy;
                onion_pos(g, k, &ox, &oy);
                if(s->x + 2 > ox - 2 && s->x < ox + 3 && s->y + 2 > oy - 2 && s->y < oy + 3) {
                    s->alive = false;
                    puff(g, (int)s->x + 1, (int)s->y + 1);
                }
            }
        if(!s->alive) continue;
        if(s->x + 2 > g->px + 1 && s->x < g->px + 6 && s->y + 2 > g->py + 1 && s->y < g->py + 6) {
            s->alive = false;
            hurt(g, seed_damage(g) * s->dmg, n);
        }
    }

    /* souls fly to you once you're close */
    float mr = magnet(g);
    for(int i = 0; i < MAX_SOULS; i++) {
        Soul* s = &g->so[i];
        if(!s->alive) continue;
        float dx = g->px + 2 - s->x, dy = g->py + 2 - s->y, d = sqrtf(dx * dx + dy * dy);
        if(d < 4) {
            s->alive = false;
            if(s->value > 0)
                gain_souls(g, s->value);
            else { /* a heart */
                g->hp += HEART_HEAL;
                if(g->hp > g->maxhp) g->hp = g->maxhp;
            }
            if(g->soul_snd == 0) {
                notification_message(n, &seq_soul);
                g->soul_snd = 6;
            }
        } else if(d < mr) {
            s->x += dx / d * 1.6f;
            s->y += dy / d * 1.6f;
        }
    }

    if(g->hp <= 0 && g->sprouted < (g->ch == ChSpud ? 1 : 0) + g->lvl[RaSprout]) {
        /* Spud sprouts back once (and anyone with the Sprout once more), with a blast that clears the monsters around */
        g->sprouted++;
        g->hp = at_least(g->maxhp / 2, 1);
        g->inv = 60;
        g->shake = 10;
        blast(g, (int)g->px + 3, (int)g->py + 3, 30, 10 + 2 * g->wave);
        say(g, "SPROUTED BACK!");
        if(n) notification_message(n, &seq_weapon);
    }
    if(g->hp <= 0) {
        g->hp = 0;
        game_over(g, n);
        return;
    }
    if(g->boss_wave && g->boss_out && !boss_alive) {
        for(int i = 0; i < MAX_ENEMIES; i++)
            if(g->en[i].alive) kill_enemy(g, &g->en[i]);
        if(g->wave < LAST_WAVE) notification_message(n, &seq_bossdown);
        end_wave(g, n);
    }
}

/* the character's strengths and weaknesses, when the run starts */
static void apply_char(Game* g) {
    switch(g->ch) {
    case ChSpud:
        g->bonus[UpArmor] -= SPUD_SOFT;
        break;
    case ChHot:
        g->bonus[UpSpeed] += 1;
        g->maxhp -= HOT_HP;
        break;
    case ChTank:
        g->maxhp += TANK_HP;
        g->bonus[UpSpeed] -= 1;
        break;
    case ChCouch:
        g->bonus[UpSpeed] -= 1;
        break;
    case ChTwins:
        g->bonus[UpDamage] -= TWINS_DMG;
        g->maxhp -= TWINS_HP;
        break;
    case ChLeech:
        g->maxhp -= LEECH_HP;
        break;
    default: /* the others change the rules instead of the numbers */
        break;
    }
    g->hp = g->maxhp;
}

/* what buying or getting an upgrade, weapon or item does */
static void apply_up(Game* g, int u) {
    g->lvl[u]++;
    if(u == UpHealth) g->maxhp += HEALTH_UP;
    if(u == UpHarvest) g->harvest += 4;
    if(HAS_FX(u))
        for(int f = 0; f < 3; f++) {
            const Effect* fx = &ITEM_FX[FX_ROW(u)][f];
            if(fx->stat < 0) break;
            if(fx->stat == UpHealth) {
                g->maxhp = at_least(g->maxhp + fx->amount, 3);
                if(g->hp > g->maxhp) g->hp = g->maxhp;
            } else if(fx->stat == UpHarvest)
                g->harvest = at_least(g->harvest + fx->amount, 0);
            else
                g->bonus[fx->stat] += fx->amount;
        }
}

/* a level up: Left/Right choose one of the three cards, OK takes it */
static void level_key(Game* g, InputKey k, NotificationApp* n) {
    if(g->shop_lock > 0) return;
    if(k == InputKeyLeft || k == InputKeyRight) {
        g->sel = (g->sel + (k == InputKeyRight ? 1 : 2)) % 3;
        if(n) notification_message(n, &seq_move);
        return;
    }
    if(k != InputKeyOk) return;
    apply_up(g, g->lv_offer[g->sel]);
    g->lv_ups--;
    if(n) notification_message(n, &seq_buy);
    if(g->lv_ups > 0)
        open_level(g);
    else
        open_shop(g);
}

/* the shop: three cards on top, Reroll and Next wave below; OK buys or confirms */
static void shop_key(Game* g, InputKey k, NotificationApp* n) {
    if(g->shop_lock > 0) return;
    int was = g->sel;
    if(g->sel < 3) {
        if(k == InputKeyLeft) g->sel = (g->sel + 2) % 3;
        if(k == InputKeyRight) g->sel = (g->sel + 1) % 3;
        if(k == InputKeyDown) g->sel = g->sel == 0 ? 3 : 4;
    } else {
        if(k == InputKeyLeft || k == InputKeyRight) g->sel = g->sel == 3 ? 4 : 3;
        if(k == InputKeyUp) g->sel = g->sel == 3 ? 0 : 2;
    }
    if(g->sel != was) {
        if(n) notification_message(n, &seq_move);
        return;
    }
    if(k != InputKeyOk) return;
    if(g->sel < 3) {
        int u = g->offer[g->sel], c = up_cost(g, u);
        if(g->sold[g->sel]) {
            if(n) notification_message(n, &seq_nope);
            return;
        }
        if(g->souls < c) {
            /* not enough souls: hold the card for the next shop, or let it go again */
            g->held[g->sel] = !g->held[g->sel];
            if(n) notification_message(n, g->held[g->sel] ? &seq_hold : &seq_unhold);
            return;
        }
        g->souls -= c;
        apply_up(g, u);
        g->sold[g->sel] = true;
        g->held[g->sel] = false;
        if(n) {
            if(IS_WEAPON(u))
                notification_message(n, &seq_weapon);
            else
                notification_message(n, &seq_buy);
        }
    } else if(g->sel == 3) {
        int c = reroll_cost(g);
        if(g->souls < c) {
            if(n) notification_message(n, &seq_nope);
            return;
        }
        g->souls -= c;
        g->rerolls++;
        roll_offers(g);
        if(n) notification_message(n, &seq_reroll);
    } else {
        g->st = StPlay;
        start_wave(g);
        if(n) notification_message(n, &seq_start);
    }
}

/* ---------- drawing ---------- */
static void spr(Canvas* c, const char* const* s, int rows, int x, int y, bool flip, bool invert) {
    for(int j = 0; j < rows; j++) {
        const char* r = s[j];
        int n = (int)strlen(r);
        for(int i = 0; i < n; i++) {
            char ch = flip ? r[n - 1 - i] : r[i];
            if(ch == '.') continue;
            bool dark = (ch == 'X') != invert;
            if(invert && ch == 'o') dark = true;
            canvas_set_color(c, dark ? ColorBlack : ColorWhite);
            canvas_draw_dot(c, x + i, y + j);
        }
    }
    canvas_set_color(c, ColorBlack);
}

/* a sprite drawn in light pixels on a dark background, or as usual */
static void spr_color(Canvas* c, const char* const* s, int rows, int x, int y, bool light) {
    canvas_set_color(c, light ? ColorWhite : ColorBlack);
    for(int j = 0; j < rows; j++)
        for(int i = 0; s[j][i]; i++)
            if(s[j][i] == 'X') canvas_draw_dot(c, x + i, y + j);
    canvas_set_color(c, ColorBlack);
}

/* a sprite drawn as a solid shape: the inside filled in, for a monster that was just hit */
static void spr_solid(Canvas* c, const char* const* s, int rows, int x, int y) {
    for(int j = 0; j < rows; j++) {
        const char* r = s[j];
        int n = (int)strlen(r), a = -1, b = -1;
        for(int i = 0; i < n; i++)
            if(r[i] != '.') {
                if(a < 0) a = i;
                b = i;
            }
        if(a >= 0) canvas_draw_box(c, x + a, y + j, b - a + 1, 1);
    }
}

static int text_w(const char* t, int s) {
    int n = (int)strlen(t);
    return n ? n * 4 * s - s : 0;
}

static void text(Canvas* c, const char* t, int x, int y, int s) {
    for(; *t; t++) {
        const char* gl = glyph(*t);
        if(gl)
            for(int k = 0; k < 15; k++)
                if(gl[k] == 'X') {
                    if(s == 1)
                        canvas_draw_dot(c, x + (k % 3), y + k / 3);
                    else
                        canvas_draw_box(c, x + (k % 3) * s, y + (k / 3) * s, s, s);
                }
        x += 4 * s;
    }
}

static void text_c(Canvas* c, const char* t, int y, int s) {
    text(c, t, (SCREEN_W - text_w(t, s)) / 2, y, s);
}

/* text with a light rim, so it reads on top of the arena */
static void text_rim(Canvas* c, const char* t, int y) {
    int w = text_w(t, 1), x = (SCREEN_W - w) / 2;
    canvas_set_color(c, ColorWhite);
    canvas_draw_box(c, x - 2, y - 2, w + 4, 9);
    canvas_set_color(c, ColorBlack);
    canvas_draw_frame(c, x - 2, y - 2, w + 4, 9);
    text(c, t, x, y, 1);
}

static void draw_hud(Canvas* c, Game* g) {
    char b[16];
    snprintf(b, sizeof(b), "W%d", g->wave);
    text(c, b, 0, 1, 1);
    /* health */
    spr(c, SPR_HEART, 5, 13, 1, false, false);
    canvas_draw_frame(c, 19, 1, 26, 5);
    int fill = g->maxhp > 0 ? g->hp * 24 / g->maxhp : 0;
    if(fill > 0) canvas_draw_box(c, 20, 2, fill, 3);
    snprintf(b, sizeof(b), "%d", g->hp);
    text(c, b, 47, 1, 1);
    /* the wave clock */
    if(g->boss_wave)
        snprintf(b, sizeof(b), "BOSS");
    else
        snprintf(b, sizeof(b), "%d", (g->wave_t + FPS - 1) / FPS);
    text(c, b, 74 - text_w(b, 1) / 2, 1, 1);
    /* souls */
    snprintf(b, sizeof(b), "%d", g->souls);
    int w = text_w(b, 1);
    text(c, b, SCREEN_W - w, 1, 1);
    spr(c, SPR_SOUL, 4, SCREEN_W - w - 5, 2, false, false);
    /* XP: the dotted line under the status bar fills up solid towards the next level */
    int xpw = g->xp * SCREEN_W / xp_need(g);
    if(xpw > 0) canvas_draw_line(c, 0, 8, xpw - 1, 8);
    for(int x = xpw; x < SCREEN_W; x += 2) canvas_draw_dot(c, x, 8);
}

static const char* const* enemy_sprite(const Game* g, const Enemy* e, int* rows) {
    bool alt = ((g->tick >> 3) & 1) != 0;
    switch(e->kind) {
    case EnGhoul: *rows = 7; return alt ? SPR_GHOUL2 : SPR_GHOUL;
    case EnBat: *rows = 5; return ((g->tick >> 2) & 1) ? SPR_BAT2 : SPR_BAT;
    case EnEye: *rows = 7; return (e->cool < 15 && ((g->tick >> 1) & 1)) ? SPR_EYE2 : SPR_EYE;
    case EnBrute: *rows = 9; return SPR_BRUTE;
    default: *rows = 13; return (e->mut && (e->mt == 0 || ((g->tick >> 2) & 1))) ? SPR_BOSS2 : SPR_BOSS;
    }
}

static void draw_arena(Canvas* c, Game* g) {
    int ox = g->shake > 0 ? (int)((g->tick & 1) ? 1 : -1) : 0;
    /* spawn markers */
    for(int i = 0; i < MAX_SPAWNS; i++)
        if(g->sp[i].alive && ((g->sp[i].t >> 2) & 1)) spr(c, SPR_MARK, 5, g->sp[i].x + ox, g->sp[i].y, false, false);
    /* souls */
    for(int i = 0; i < MAX_SOULS; i++)
        if(g->so[i].alive && ((g->tick + i) % 16 < 13)) {
            if(g->so[i].value > 0)
                spr(c, SPR_SOUL, 4, (int)g->so[i].x + ox, (int)g->so[i].y, false, false);
            else
                spr(c, SPR_HEART, 5, (int)g->so[i].x + ox - 1, (int)g->so[i].y - 1, false, false);
        }
    /* monsters */
    for(int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* e = &g->en[i];
        if(!e->alive) continue;
        int rows, x = (int)e->x + ox, y = (int)e->y;
        const char* const* s = enemy_sprite(g, e, &rows);
        if(e->hit > 0 || (e->mt > 0 && ((g->tick >> 1) & 1))) /* hit, or flickering while he mutates */
            spr_solid(c, s, rows, x, y);
        else {
            /* a light inside, so the outline monsters stay readable on top of things */
            canvas_set_color(c, ColorWhite);
            canvas_draw_box(c, x + 1, y + 1, e->w - 2, rows - 2);
            canvas_set_color(c, ColorBlack);
            spr(c, s, rows, x, y, g->px < e->x, false);
        }
        if(e->kind == EnBoss) {
            /* the boss's health bar over the top of the arena */
            canvas_draw_frame(c, 34, TOP, 60, 4);
            canvas_draw_box(c, 35, TOP + 1, e->hp * 58 / e->maxhp, 2);
            if(g->wave >= LAST_WAVE && !e->mut && MUT_AT > 0) {
                /* a notch where the Pumpkin King mutates */
                canvas_set_color(c, ColorWhite);
                canvas_draw_box(c, 35 + 58 * MUT_AT / 100, TOP + 1, 1, 2);
                canvas_set_color(c, ColorBlack);
            }
        }
    }
    /* seeds and peas */
    for(int i = 0; i < MAX_SEEDS; i++)
        if(g->seeds[i].alive) spr(c, g->seeds[i].dmg > 1 ? SPR_SEED2 : SPR_SEED, 3, (int)g->seeds[i].x + ox, (int)g->seeds[i].y, false, false);
    for(int i = 0; i < MAX_PEAS; i++) {
        Shot* s = &g->peas[i];
        if(!s->alive) continue;
        int x = (int)s->x + ox, y = (int)s->y;
        if(s->kind == ShPea)
            canvas_draw_box(c, x, y, 2, 2);
        else if(s->kind == ShCorn)
            canvas_draw_dot(c, x + 1, y + 1);
        else if(s->kind == ShCarrot) {
            /* a carrot along the way it flies: the point in front, leaves at the back */
            canvas_draw_box(c, x, y, 2, 2);
            for(int k = 1; k <= 3; k++)
                canvas_draw_box(c, x - (int)(s->vx * k * 0.8f), y - (int)(s->vy * k * 0.8f), 2, 2);
            canvas_draw_dot(c, x + 1 + (int)(s->vx * 1.2f), y + 1 + (int)(s->vy * 1.2f));
            int bx = x + 1 - (int)(s->vx * 3.4f), by = y + 1 - (int)(s->vy * 3.4f);
            canvas_draw_dot(c, bx - 1, by - 1);
            canvas_draw_dot(c, bx + 1, by - 1);
            canvas_draw_dot(c, bx, by - 2);
        } else {
            /* a beet bomb on its way up and down again */
            int h = (int)(s->life * (20 - s->life) / 12.0f);
            spr(c, SPR_BEET, 4, x - 1, y - h, false, false);
        }
    }
    /* onion rings */
    for(int k = 0; k < onion_rings(g); k++) {
        int x, y;
        onion_pos(g, k, &x, &y);
        spr(c, SPR_RING, 5, x - 2 + ox, y - 2, false, false);
    }
    /* the garlic's smell: a few dots that drift round you, as far as it reaches */
    if(g->lvl[RaGarlic])
        for(int k = 0; k < 8; k++) {
            float a = k * 0.7854f + g->tick * 0.03f;
            int gy = (int)(g->py + 3 + sinf(a) * GARLIC_R);
            if(gy > TOP) canvas_draw_dot(c, (int)(g->px + 3 + cosf(a) * GARLIC_R) + ox, gy); /* not through the status line */
        }
    /* blasts of beet bombs */
    for(int i = 0; i < MAX_BOOMS; i++) {
        Boom* b = &g->bm[i];
        if(b->t <= 0) continue;
        int r = b->r * (9 - b->t) / 8;
        for(int k = 0; k < 16; k++) canvas_draw_dot(c, b->x + r * RAY[k][0] / 100 + ox, b->y + r * RAY[k][1] / 100);
    }
    /* puffs where monsters fell */
    for(int i = 0; i < MAX_PUFFS; i++) {
        Puff* p = &g->pf[i];
        if(p->t <= 0) continue;
        int r = 9 - p->t;
        canvas_draw_dot(c, p->x - r + ox, p->y);
        canvas_draw_dot(c, p->x + r + ox, p->y);
        canvas_draw_dot(c, p->x + ox, p->y - r);
        canvas_draw_dot(c, p->x + ox, p->y + r);
        if(r > 2) {
            canvas_draw_dot(c, p->x - r + 2 + ox, p->y - r + 2);
            canvas_draw_dot(c, p->x + r - 2 + ox, p->y + r - 2);
            canvas_draw_dot(c, p->x - r + 2 + ox, p->y + r - 2);
            canvas_draw_dot(c, p->x + r - 2 + ox, p->y - r + 2);
        }
    }
    /* the hot potato's trail of fire */
    if(g->ch == ChHot)
        for(int i = 0; i < MAX_EMBERS; i++) {
            if(g->em[i].t <= 0) continue;
            int x = g->em[i].x + ox, y = g->em[i].y, fl = ((g->tick + i * 3) >> 2) & 1;
            canvas_draw_dot(c, x, y);
            if(g->em[i].t > 10) {
                canvas_draw_dot(c, x - 1, y);
                canvas_draw_dot(c, x + 1, y);
                canvas_draw_dot(c, x, y - 1);
                canvas_draw_dot(c, x + (fl ? 1 : -1), y - 1);
                canvas_draw_dot(c, x + (fl ? 1 : 0), y - 2);
            }
        }
    /* the twins' tater tot */
    if(g->ch == ChTwins) {
        int x = (int)g->tx + ox, y = (int)g->ty;
        canvas_set_color(c, ColorWhite);
        canvas_draw_box(c, x - 1, y - 1, 7, 7);
        canvas_set_color(c, ColorBlack);
        spr(c, SPR_TOT, 5, x, y, g->fx < 0, false);
    }
    /* the potato blinks while it can't be hurt */
    if(g->inv == 0 || ((g->tick >> 1) & 1)) {
        bool walking = g->up || g->down || g->left || g->right, alt = ((g->tick >> 2) & 1) != 0;
        /* every potato has its own look: two rows above the head, the body, and feet that step */
        const char* s[9];
        for(int i = 0; i < 9; i++) s[i] = CH_SPR[g->ch][i];
        if(g->ch == ChHot && alt) {
            s[0] = HOT_FLICKER[0];
            s[1] = HOT_FLICKER[1];
        }
        if(walking && alt) s[8] = CH_STEP[g->ch];
        int x = (int)g->px + ox, y = (int)g->py;
        canvas_set_color(c, ColorWhite);
        canvas_draw_box(c, x - 1, y - 1, 9, 9);
        canvas_set_color(c, ColorBlack);
        spr(c, s, 9, x, y - 2, g->fx < 0, false);
        /* the pea gun points where it shoots */
        canvas_draw_dot(c, x + 3 + (int)(g->fx * 5), y + 3 + (int)(g->fy * 5));
        canvas_draw_dot(c, x + 3 + (int)(g->fx * 4), y + 3 + (int)(g->fy * 4));
        /* the couch potato has sat down: there's its couch */
        if(couch_boost(g)) {
            canvas_draw_line(c, x - 2, y + 8, x + 8, y + 8);
            canvas_draw_line(c, x - 2, y + 5, x - 2, y + 8);
            canvas_draw_line(c, x + 8, y + 5, x + 8, y + 8);
        }
    }
}

static void draw_title(Canvas* c, Game* g) {
    text_c(c, "SPUD", 2, 3);
    text_c(c, "ARENA", 20, 2);
    text_c(c, "A HARVEST OF HORROR", 33, 1);
    /* the potato chased by a ghoul */
    int t = (int)(g->tick % 200);
    int x = t < 100 ? 10 + t : 210 - t;
    spr(c, SPR_POTATO, 7, x, 42, t >= 100, false);
    spr(c, SPR_GHOUL, 7, t < 100 ? x - 14 : x + 14, 42, t < 100, false);
    char b[24];
    if(g->best_wave > 0) {
        snprintf(b, sizeof(b), "BEST: WAVE %d", g->best_wave);
        text_c(c, b, 52, 1);
    }
    if((g->tick >> 4) & 1) text_c(c, "OK = START", 58, 1);
}

/* a level up: three free upgrades, you take one */
static void draw_level(Canvas* c, Game* g) {
    char b[32];
    snprintf(b, sizeof(b), "LEVEL UP! LV %d  +1 HP", g->plevel - g->lv_ups + 1);
    text(c, b, 0, 1, 1);
    if(g->lv_ups > 1) {
        snprintf(b, sizeof(b), "%d LEFT", g->lv_ups);
        text(c, b, SCREEN_W - text_w(b, 1), 1, 1);
    }
    for(int x = 0; x < SCREEN_W; x += 2) canvas_draw_dot(c, x, 8);
    for(int i = 0; i < 3; i++) {
        int x = 1 + i * 43, y = 11, u = g->lv_offer[i];
        bool on = (i == g->sel) && g->shop_lock == 0;
        canvas_draw_frame(c, x, y, 40, 35);
        if(on) {
            canvas_draw_frame(c, x + 1, y + 1, 38, 33);
            if((g->tick >> 3) & 1) {
                canvas_draw_dot(c, x + 19, y - 2);
                canvas_draw_box(c, x + 18, y - 3, 3, 1);
            }
        }
        spr(c, ICONS[u], 9, x + 16, y + 3, false, false);
        text(c, UP_NAME[u], x + (40 - text_w(UP_NAME[u], 1)) / 2, y + 14, 1);
        snprintf(b, sizeof(b), "LV%d", g->lvl[u] + 1);
        text(c, b, x + (40 - text_w(b, 1)) / 2, y + 21, 1);
        text(c, "FREE", x + (40 - text_w("FREE", 1)) / 2, y + 27, 1);
    }
    text_c(c, UP_DESC[g->lv_offer[g->sel]], 47, 1);
    canvas_draw_box(c, 1, 54, 126, 10);
    canvas_set_color(c, ColorWhite);
    text_c(c, "OK = TAKE IT", 56, 1);
    canvas_set_color(c, ColorBlack);
}

/* the character screen: eight potatoes in a row, and what the chosen one does */
static void draw_char(Canvas* c, Game* g) {
    text_c(c, "PICK YOUR POTATO", 1, 1);
    for(int x = 0; x < SCREEN_W; x += 2) canvas_draw_dot(c, x, 8);
    for(int i = 0; i < CH_COUNT; i++) {
        int x = i * 16, y = 12;
        canvas_draw_frame(c, x, y, 15, 15);
        if(i == g->ch) {
            canvas_draw_frame(c, x + 1, y + 1, 13, 13);
            if((g->tick >> 3) & 1) {
                canvas_draw_dot(c, x + 7, y - 2);
                canvas_draw_box(c, x + 6, y - 3, 3, 1);
            }
        }
        spr(c, CH_ICON[i], 9, x + 3, y + 3, false, false);
    }
    text_c(c, CH_NAME[g->ch], 29, 1);
    text_c(c, CH_TEXT[g->ch][0], 36, 1);
    text_c(c, CH_TEXT[g->ch][1], 42, 1);
    text_c(c, CH_TEXT[g->ch][2], 49, 1);
    if((g->tick >> 4) & 1) text_c(c, "OK = NEXT", 58, 1);
}

/* before wave 1: pick the weapon you start with */
static void draw_pick(Canvas* c, Game* g) {
    text_c(c, "PICK YOUR WEAPON", 1, 1);
    for(int x = 0; x < SCREEN_W; x += 2) canvas_draw_dot(c, x, 8);
    for(int i = 0; i < WEAPONS; i++) {
        int x = 2 + i * 25, y = 12;
        canvas_draw_frame(c, x, y, 23, 15);
        if(i == g->pick) {
            canvas_draw_frame(c, x + 1, y + 1, 21, 13);
            if((g->tick >> 3) & 1) {
                canvas_draw_dot(c, x + 11, y - 2);
                canvas_draw_box(c, x + 10, y - 3, 3, 1);
            }
        }
        spr(c, ICONS[FIRST_WEAPON + i], 9, x + 7, y + 3, false, false);
    }
    text_c(c, UP_NAME[FIRST_WEAPON + g->pick], 32, 1);
    text_c(c, UP_DESC[FIRST_WEAPON + g->pick], 40, 1);
    text_c(c, "THE OTHERS CAN COME LATER", 48, 1);
    if((g->tick >> 4) & 1) text_c(c, "OK = START WAVE 1", 58, 1);
}

static void box_panel(Canvas* c, int x, int y, int w, int h) {
    canvas_set_color(c, ColorWhite);
    canvas_draw_box(c, x, y, w, h);
    canvas_set_color(c, ColorBlack);
    canvas_draw_frame(c, x, y, w, h);
    canvas_draw_frame(c, x + 2, y + 2, w - 4, h - 4);
}

/* what a card does, as one line: an upgrade's own text, or an item's list of changes */
static void card_text(int u, char* b, size_t size) {
    if(u < FIRST_ITEM || IS_RARE(u)) {
        snprintf(b, size, "%s", UP_DESC[u]);
        return;
    }
    b[0] = 0;
    for(int f = 0; f < 3; f++) {
        const Effect* fx = &ITEM_FX[FX_ROW(u)][f];
        if(fx->stat < 0) break;
        size_t len = strlen(b);
        snprintf(b + len, size - len, "%s%s%d %s", len ? " " : "", fx->amount > 0 ? "+" : "-", abs(fx->amount),
                 fx->stat == UpHealth ? "HP" : UP_NAME[fx->stat]);
    }
}

static void draw_shop(Canvas* c, Game* g) {
    char b[32];
    if(g->last_harvest > 0)
        snprintf(b, sizeof(b), "W%d DONE  %s +%d", g->wave, g->ch == ChMerchant ? "INCOME" : "HARVEST", g->last_harvest);
    else
        snprintf(b, sizeof(b), "WAVE %d DONE", g->wave);
    text(c, b, 0, 1, 1);
    snprintf(b, sizeof(b), "%d", g->souls);
    int w = text_w(b, 1);
    text(c, b, SCREEN_W - w, 1, 1);
    spr(c, SPR_SOUL, 4, SCREEN_W - w - 5, 2, false, false);
    for(int x = 0; x < SCREEN_W; x += 2) canvas_draw_dot(c, x, 8);
    for(int i = 0; i < 3; i++) {
        int x = 1 + i * 43, y = 11, u = g->offer[i];
        bool on = (i == g->sel), locked = g->shop_lock > 0;
        canvas_draw_frame(c, x, y, 40, 35);
        if(on && !locked) {
            canvas_draw_frame(c, x + 1, y + 1, 38, 33);
            if((g->tick >> 3) & 1) {
                canvas_draw_dot(c, x + 19, y - 2);
                canvas_draw_box(c, x + 18, y - 3, 3, 1);
            }
        }
        spr(c, ICONS[u], 9, x + 16, y + 3, false, false);
        if(g->held[i]) spr(c, SPR_LOCK, 6, x + 3, y + 3, false, false);
        if(IS_RARE(u) && (g->sold[i] || ((g->tick >> 3) & 1))) spr(c, SPR_STAR, 5, x + 32, y + 3, false, false);
        text(c, UP_NAME[u], x + (40 - text_w(UP_NAME[u], 1)) / 2, y + 14, 1);
        if(g->sold[i]) {
            text(c, g->lvl[u] >= UP_MAX[u] && !on ? "MAX" : "SOLD", x + (40 - text_w(g->lvl[u] >= UP_MAX[u] && !on ? "MAX" : "SOLD", 1)) / 2, y + 22, 1);
        } else {
            if(u >= FIRST_ITEM)
                snprintf(b, sizeof(b), IS_RARE(u) ? "RARE" : IS_COMMON(u) ? "TIER 1" : "TIER 2");
            else if(IS_WEAPON(u) && g->lvl[u] == 0)
                snprintf(b, sizeof(b), "NEW");
            else
                snprintf(b, sizeof(b), "LV%d", g->lvl[u] + 1);
            text(c, b, x + (40 - text_w(b, 1)) / 2, y + 21, 1);
            snprintf(b, sizeof(b), "%d", up_cost(g, u));
            int tw = text_w(b, 1);
            spr(c, SPR_SOUL, 4, x + (40 - tw - 5) / 2, y + 28, false, false);
            text(c, b, x + (40 - tw - 5) / 2 + 5, y + 27, 1);
            if(g->souls < up_cost(g, u) && on && ((g->tick >> 3) & 1)) canvas_draw_line(c, x + 4, y + 30, x + 35, y + 30);
        }
    }
    /* a card you can't pay yet: what it does and the souls line take turns */
    if(g->sel < 3 && !g->sold[g->sel] && g->souls < up_cost(g, g->offer[g->sel]) && ((g->tick >> 5) & 1))
        text_c(c, g->held[g->sel] ? "HELD - OK = LET GO" : "TOO FEW SOULS - OK = HOLD", 47, 1);
    else if(g->sel < 3) {
        card_text(g->offer[g->sel], b, sizeof(b));
        text_c(c, b, 47, 1);
    }
    else if(g->sel == 3)
        text_c(c, "ROLL THREE NEW CARDS", 47, 1);
    else {
        snprintf(b, sizeof(b), "START WAVE %d", g->wave + 1);
        text_c(c, b, 47, 1);
    }
    /* the two buttons; the chosen one is dark */
    for(int i = 0; i < 2; i++) {
        int x = i == 0 ? 1 : 66, on = (g->sel == 3 + i) && g->shop_lock == 0;
        canvas_draw_frame(c, x, 53, 61, 11);
        if(on) canvas_draw_box(c, x + 1, 54, 59, 9);
        canvas_set_color(c, on ? ColorWhite : ColorBlack);
        if(i == 0) {
            snprintf(b, sizeof(b), "REROLL %d", reroll_cost(g));
            int tw = text_w(b, 1) + 5;
            text(c, b, x + (61 - tw) / 2, 56, 1);
            canvas_set_color(c, on ? ColorWhite : ColorBlack);
            spr_color(c, SPR_SOUL, 4, x + (61 - tw) / 2 + tw - 3, 56, on);
        } else
            text(c, "NEXT WAVE", x + (61 - text_w("NEXT WAVE", 1)) / 2, 56, 1);
        canvas_set_color(c, ColorBlack);
    }
}

/* the pause screen's list holds 21 things to a page */
static int stat_pages(const Game* g) {
    int n = 0;
    for(int k = 0; k < UP_COUNT; k++)
        if(g->lvl[k] > 0) n++;
    return at_least((n + 20) / 21, 1);
}

/* the pause screen: how you're doing, and everything you have */
static void draw_stats(Canvas* c, Game* g) {
    char b[48];
    snprintf(b, sizeof(b), "PAUSED  W%d  %s", g->wave, CH_NAME[g->ch]);
    text(c, b, 0, 1, 1);
    snprintf(b, sizeof(b), "%d", g->souls);
    int w = text_w(b, 1);
    text(c, b, SCREEN_W - w, 1, 1);
    spr(c, SPR_SOUL, 4, SCREEN_W - w - 5, 2, false, false);
    for(int x = 0; x < SCREEN_W; x += 2) canvas_draw_dot(c, x, 8);
    snprintf(b, sizeof(b), "HP %d/%d  LV %d  KILLS %d", g->hp, g->maxhp, g->plevel, g->kills);
    text(c, b, 0, 11, 1);
    /* the weapons you bought, then the upgrades, then the items: three columns, seven rows to a page */
    int pages = stat_pages(g), page = g->page % pages, n = 0;
    for(int k = 0; k < UP_COUNT; k++) {
        int u = k < WEAPONS ? FIRST_WEAPON + k : (k < FIRST_WEAPON + WEAPONS ? k - WEAPONS : k);
        if(g->lvl[u] == 0) continue;
        if(n / 21 == page) {
            if(u >= FIRST_ITEM)
                snprintf(b, sizeof(b), "%s", UP_NAME[u]);
            else
                snprintf(b, sizeof(b), "%s %d", UP_NAME[u], g->lvl[u]);
            text(c, b, (n % 3) * 43, 17 + (n % 21 / 3) * 6, 1);
        }
        n++;
    }
    /* more than one page: the two hints take turns */
    if(pages > 1 && ((g->tick >> 5) & 1)) {
        snprintf(b, sizeof(b), "UP/DOWN = PAGE %d/%d", page + 1, pages);
        text_c(c, b, 59, 1);
    } else
        text_c(c, "OK = GO ON   HOLD BACK = QUIT", 59, 1);
}

static void draw_cb(Canvas* c, void* ctx) {
    Game* g = ctx;
    furi_mutex_acquire(g->mutex, FuriWaitForever);
    canvas_clear(c);
    canvas_set_color(c, ColorBlack);
    char b[32];
    switch(g->st) {
    case StTitle:
        draw_title(c, g);
        break;
    case StChar:
        draw_char(c, g);
        break;
    case StPick:
        draw_pick(c, g);
        break;
    case StLevel:
        draw_level(c, g);
        break;
    case StShop:
        draw_shop(c, g);
        break;
    case StPause:
        draw_stats(c, g);
        break;
    default:
        draw_hud(c, g);
        draw_arena(c, g);
        if(g->msg_t > 0 && ((g->msg_t >> 2) & 1) && g->st == StPlay) text_rim(c, g->msg, 20);
        if(g->st == StOver || g->st == StWin) {
            box_panel(c, 12, 12, 104, 44);
            text_c(c, g->st == StWin ? "YOU SURVIVED!" : "MASHED!", 17, 1);
            snprintf(b, sizeof(b), "WAVE %d   KILLS %d", g->wave, g->kills);
            text_c(c, b, 26, 1);
            snprintf(b, sizeof(b), "SOULS HARVESTED %d", g->harvested);
            text_c(c, b, 33, 1);
            if(g->new_best) {
                if((g->tick >> 3) & 1) text_c(c, "NEW RECORD!", 41, 1);
            } else {
                snprintf(b, sizeof(b), "BEST WAVE %d", g->best_wave);
                text_c(c, b, 41, 1);
            }
            text_c(c, "OK = AGAIN", 48, 1);
        }
        break;
    }
    furi_mutex_release(g->mutex);
}

/* ---------- callbacks ---------- */
static void input_cb(InputEvent* e, void* ctx) {
    FuriMessageQueue* q = ctx;
    AppEvent ev = {.type = EvInput, .input = *e};
    furi_message_queue_put(q, &ev, 0);
}

static void timer_cb(void* ctx) {
    FuriMessageQueue* q = ctx;
    AppEvent ev = {.type = EvTick};
    furi_message_queue_put(q, &ev, 0);
}

static void set_held(Game* g, InputEvent* e) {
    if(e->type != InputTypePress && e->type != InputTypeRelease) return;
    bool on = (e->type == InputTypePress);
    if(e->key == InputKeyUp) g->up = on;
    if(e->key == InputKeyDown) g->down = on;
    if(e->key == InputKeyLeft) g->left = on;
    if(e->key == InputKeyRight) g->right = on;
}

/* returns false when the app should close */
static bool handle_input(Game* g, InputEvent* e, NotificationApp* n) {
    set_held(g, e);
    if(e->key == InputKeyBack && e->type == InputTypeLong) return false;
    if(e->type == InputTypePress) {
        switch(g->st) {
        case StTitle:
            if(e->key == InputKeyOk) {
                game_reset(g);
                g->st = StChar;
                if(n) notification_message(n, &seq_move);
            }
            break;
        case StChar:
            if(e->key == InputKeyLeft || e->key == InputKeyRight) {
                g->ch = (g->ch + (e->key == InputKeyRight ? 1 : CH_COUNT - 1)) % CH_COUNT;
                if(n) notification_message(n, &seq_move);
            }
            if(e->key == InputKeyOk) {
                g->st = StPick;
                if(n) notification_message(n, &seq_move);
            }
            break;
        case StPick:
            if(e->key == InputKeyLeft || e->key == InputKeyRight) {
                g->pick = (g->pick + (e->key == InputKeyRight ? 1 : WEAPONS - 1)) % WEAPONS;
                if(n) notification_message(n, &seq_move);
            }
            if(e->key == InputKeyOk) {
                g->lvl[FIRST_WEAPON + g->pick] = 1;
                apply_char(g);
                g->msg_t = 50; /* show WAVE 1 now, not while you were choosing */
                g->st = StPlay;
                if(n) notification_message(n, &seq_start);
            }
            break;
        case StPlay:
            if(e->key == InputKeyOk) {
                g->back_to = StPlay;
                g->st = StPause;
                g->page = 0;
                if(n) notification_message(n, &seq_pause);
            }
            break;
        case StPause:
            if(e->key == InputKeyOk) {
                g->st = g->back_to;
                if(n) notification_message(n, &seq_resume);
            } else if(e->key == InputKeyDown || e->key == InputKeyRight)
                g->page = (g->page + 1) % stat_pages(g);
            else if(e->key == InputKeyUp || e->key == InputKeyLeft)
                g->page = (g->page + stat_pages(g) - 1) % stat_pages(g);
            break;
        case StShop:
            if(e->key != InputKeyBack) shop_key(g, e->key, n);
            break;
        case StLevel:
            if(e->key != InputKeyBack) level_key(g, e->key, n);
            break;
        case StOver:
        case StWin:
            if(e->key == InputKeyOk && g->tick > 20) {
                game_reset(g);
                g->st = StChar;
                if(n) notification_message(n, &seq_move);
            }
            break;
        }
    } else if(e->type == InputTypeShort && e->key == InputKeyBack) {
        if(g->st == StTitle)
            return false;
        else if(g->st == StPick)
            g->st = StChar;
        else if(g->st == StChar)
            g->st = StTitle;
        else if(g->st == StPlay || g->st == StShop || g->st == StLevel) {
            g->back_to = g->st;
            g->st = StPause;
            g->page = 0;
            if(n) notification_message(n, &seq_pause);
        } else if(g->st == StPause) {
            g->st = g->back_to;
            if(n) notification_message(n, &seq_resume);
        }
        else if(g->st == StOver || g->st == StWin)
            g->st = StTitle;
    }
    return true;
}

/* ---------- main ---------- */
int32_t spud_arena_app(void* p) {
    UNUSED(p);
    srand(furi_get_tick());

    Game* g = malloc(sizeof(Game));
    memset(g, 0, sizeof(Game));
    g->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    best_load(g);
    game_reset(g);
    g->st = StTitle;

    FuriMessageQueue* q = furi_message_queue_alloc(8, sizeof(AppEvent));
    ViewPort* vp = view_port_alloc();
    view_port_draw_callback_set(vp, draw_cb, g);
    view_port_input_callback_set(vp, input_cb, q);
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, vp, GuiLayerFullscreen);
    NotificationApp* notif = furi_record_open(RECORD_NOTIFICATION);
    notification_message(notif, &sequence_display_backlight_enforce_on);

    FuriTimer* timer = furi_timer_alloc(timer_cb, FuriTimerTypePeriodic, q);
    furi_timer_start(timer, furi_kernel_get_tick_frequency() / FPS);

    bool running = true;
    AppEvent ev;
    while(running) {
        if(furi_message_queue_get(q, &ev, FuriWaitForever) != FuriStatusOk) continue;
        furi_mutex_acquire(g->mutex, FuriWaitForever);
        if(ev.type == EvTick)
            game_update(g, notif);
        else
            running = handle_input(g, &ev.input, notif);
        furi_mutex_release(g->mutex);
        view_port_update(vp);
    }

    furi_timer_stop(timer);
    furi_timer_free(timer);
    notification_message(notif, &sequence_display_backlight_enforce_auto);
    furi_record_close(RECORD_NOTIFICATION);
    gui_remove_view_port(gui, vp);
    view_port_free(vp);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(q);
    furi_mutex_free(g->mutex);
    free(g);
    return 0;
}
