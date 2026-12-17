# Spud Arena

*A Harvest of Horror*, now on the Flipper Zero. You are a potato with a weapon of your choice: a pea gun, carrots, onion rings, popcorn or beet bombs. Survive twenty waves of monsters, harvest their souls and spend them on upgrades between the waves. The Flipper version of the [SNES homebrew Spud Arena](https://davyschroeder.nl/spud-arena.html), made for a 1-bit screen of 128 by 64 pixels.

<img src="screenshots/title.png" alt="The title screen: SPUD ARENA, A HARVEST OF HORROR, and a potato chased by a ghoul" width="384"> <img src="screenshots/char.png" alt="Pick your potato: eight characters in a row, with what the chosen one does and what it pays for that" width="384"> <img src="screenshots/pick.png" alt="Pick your weapon: the pea gun, carrots, onion rings, popcorn and beet bombs, with the pea gun chosen" width="384">

**Play it in your browser:** [davyschroeder.nl/spud-arena-flipper.html](https://davyschroeder.nl/spud-arena-flipper.html)

## How to play

- First you pick your potato (see the table below), then the weapon you start with: the pea gun, carrots, onion rings, popcorn or beet bombs. Left and Right choose, OK starts. The others can turn up in the shop later.
- Walk with the D-pad. Your weapons aim at the nearest monster and fire by themselves, so all you do is move and stay alive.
- OK pauses the game and shows how you're doing: health, your level, kills, and every weapon and upgrade you have with its level. When the list is too long for one screen, Up and Down turn the page.
- A blinking cross shows where a monster is about to come up. Standing on it? Then the monster comes up a little farther away, never on top of you. Ghouls walk straight at you, bats flutter, from wave 5 eyes keep their distance and spit seeds, and from wave 9 brutes push through everything.
- Every monster drops a soul. Walk close and it flies to you. At the end of a wave the souls still lying around are yours too, but only the ones you picked up yourself count as XP. So picking them up (and Magnet) gets you levels faster.
- A touch doesn't always cost the same: a ghoul takes 2 health, a bat or an eye 1, a seed 2, a brute 4 and the Pumpkin King 4 (wave 10) or 8 (wave 20, and 16 once he has mutated). All but the King hit 1 harder every few waves. You start with 20 health, and every wave starts with full health.
- Every soul is also XP: the dotted line under the status bar fills up solid. A full line is a level: +1 max health right away, and after the wave you choose one of three upgrades for free, before the shop opens. The next level takes a little more XP each time.
- A wave lasts as long as the clock at the top, and it beeps for the last three seconds. After it the shop opens: three cards on top, and the buttons Reroll (new cards for a few souls) and Next wave below. Choose with the D-pad and press OK to buy or to confirm, so a wave never starts by accident. For the first moment the shop ignores the keys, in case you're still holding one from the wave. You start every wave with full health.
- Too few souls for a card? The line under the cards switches between what the card does and TOO FEW SOULS. Press OK on it to hold it: a little lock shows, and the card stays through rerolls and in the next shop until you buy it or press OK again to let it go.
- Waves 10 and 20 are boss waves: the Pumpkin King shoots rings of seeds and calls in ghouls, and while he's out even more monsters keep coming than in a normal wave. He's tough: 750 health in wave 10, a fight of about 50 seconds, and 22,500 in wave 20, a fight of a minute or more. While he's out, about one in five of his monsters leaves a heart behind: pick it up for 5 health. The wave ends when he falls. Beat wave 20 and you've survived the harvest.
- In wave 20 the Pumpkin King mutates when his health is down to half (a notch in his health bar shows where). "MUTATION!": he stands still for a second while he changes, and then he walks twice as fast and everything he does hurts twice as much, his touch and his seeds. You can tell his heavy seeds apart: they are solid.

Each of the eight potatoes plays by a rule of its own, and pays a price for it that weighs about as much:

| Potato | What makes it special | What it pays for that |
|---|---|---|
| Spud | mashed? It sprouts back once, with half its health and a blast that hits everything around it | it bruises easily: every hit costs 1 health more |
| Hot Potato | leaves a trail of fire while it walks; monsters that step in it burn. +1 Speed | −5 max health |
| Couch Potato | stand still for a moment (a couch appears) and all your weapons fire twice as fast, with +1 Armor | −1 Speed |
| Tank | thorns: a monster that touches you is hurt too and thrown back (Armor makes them sharper). +4 max health | −1 Speed |
| Twins | a tater tot follows you and shoots peas of its own | −1 Damage and −4 max health |
| Scholar | souls give double XP, so twice as many free upgrades | the shop costs 50% more |
| Merchant | the shop is 15% cheaper, the first reroll in every shop is free, and after every wave you get interest: 1 soul per 10 you kept, 5 at most | souls give half XP |
| Leech | every 3rd kill heals 1 health, and below half health you do +1 damage | waves don't refill your health, and −4 max health |

In the arena every potato looks like its face on the character screen: the Hot Potato has a flame on its head, the Couch Potato sits in its chair, the Tank is square with battlements, the Twin has the tater tot's wide eyes, the Scholar wears glasses, the Merchant a top hat, and the Leech shows its teeth.

<img src="screenshots/looks.png" alt="The eight potatoes as they look in the arena, from Spud to Leech; the Couch Potato has sat down on its couch" width="512">

<img src="screenshots/hot.png" alt="The Hot Potato, a flame on its head, with a trail of small flames behind it" width="384"> <img src="screenshots/twins.png" alt="The Twins: the potato with its tater tot next to it" width="384">


| Upgrade | What it does |
|---|---|
| Damage | +1 damage for every weapon |
| Rate | shoot faster |
| Range | every weapon reaches farther: peas, carrots and beets fly farther, popcorn bursts wider and the onion rings circle wider |
| Multi | one more pea per shot, in a fan |
| Pierce | peas go through one more monster |
| Speed | walk faster |
| Health | +5 max health |
| Regen | heal 1 health every 7 seconds, faster with every level (5, 3, 2 seconds) |
| Armor | every hit costs 1 health less per level, but never less than half of the hit (rounded up). So it does nothing against a bat's 1, takes a ghoul's 2 down to 1 and a brute's 6 down to 3 at level 3 |
| Magnet | pull souls from farther away |
| Harvest | more souls after every wave you survive; the harvest grows a little each wave |

The shop also sells the weapons you don't have yet. They fire by themselves too, and you can own all of them at once. Buying one again raises its level, up to 3: more damage and shorter waits. The Damage and Rate upgrades make every weapon stronger. Multi only turns up once you have the pea gun, and Pierce once you have the pea gun or popcorn.

| Weapon | What it does |
|---|---|
| Pea gun | shoots peas at the nearest monster; Multi, Pierce and Range work on it (+1 pea damage per level) |
| Carrot | throws a slow carrot at the nearest monster that goes through everything on its way |
| Onion | onion rings circle around you, hurt every monster they touch and stop the monsters' seeds (two rings to start with, one more per level) |
| Corn | popcorn bursts in all sixteen directions when monsters come close (harder and faster per level) |
| Beet | lobs a beet bomb onto a monster, and the blast hurts everything around it |

The shop also sells items, in tiers. You can buy each item once, and the line under the cards shows what it does.

Tier 1 items are cheap and small: one plus, nothing against it. In the first three shops the first card is always a tier 1 item (as long as there is one you don't have yet), so even after wave 1 there is something to buy. Until wave 4 they are the only items in the shop. The card says TIER 1.

| Tier 1 item | What it gives | Price |
|---|---|---|
| Chips | +3 max health | 2 souls in wave 1 |
| Socks | +1 Speed | 2 |
| Twine | +1 Magnet | 2 |
| Straw | +1 Range | 2 |
| Jar | +2 Harvest | 3 |
| Plaster | +1 Regen | 5 |

Prices grow with the waves like everything else in the shop. From wave 4 the tier 2 items join in. Each one changes more than one thing: something gets better, something gets worse. The card says TIER 2.

<img src="screenshots/tier1.png" alt="The shop after wave 1: Twine, a tier 1 item for 2 souls, next to Damage and the Carrot" width="384"> <img src="screenshots/tier1b.png" alt="The six tier 1 items: Chips, Socks, Twine, Straw, Jar and Plaster" width="384">

| Tier 2 item | What it changes |
|---|---|
| Masher | +2 Damage, −1 Rate |
| Fryer | +2 Rate, −1 Armor |
| Peeler | +2 Pierce, +1 Range, −1 Speed |
| Spudnik | +2 Speed, +1 Rate, −5 max health |
| Compost | +6 Harvest, −1 Speed |
| Pot lid | +2 Armor, −1 Speed, −1 Rate |

Now and then a card says RARE and has a blinking star. A rare item changes a rule of the game, you can have each one once, and they only turn up from level 5 on. From there the chance grows with your level: 3 in 100 per card at level 5, two more for every level after it, 15 at most.

| Rare item | What it does |
|---|---|
| Gold Spud | souls count 1.5 times (the XP stays the same) |
| Cooker | a big blast around you every 8 seconds |
| Garlic | monsters within reach of the smell (the dots that drift round you) wilt: they take damage every 2 seconds and walk slower |
| Clover | 1 in 4 hits misses you |
| Sprout | mashed? You sprout back once, with half your health and a blast (Spud gets a second time) |
| Salt | 1 in 4 shots hits three times as hard |

<img src="screenshots/rare.png" alt="The shop with two rare cards, Gold Spud and Garlic, each with a star, and Armor as the third card" width="384"> <img src="screenshots/garlic.png" alt="The potato with two onion rings and the dots of the garlic's smell around it, a soul and a heart on the floor" width="384">

| | Flipper | Browser |
|---|---|---|
| Walk | D-pad | arrow keys or WASD (or a game controller: D-pad or stick, A = OK, B = Back). On a touch screen: slide your thumb over the whole pad |
| Pause, with your weapons and upgrades | OK or Back | Space, Enter or Esc. On the on-screen pad only Back: its OK button does nothing during a wave, so your thumb can cross it |
| Shop | D-pad to choose a card, Reroll or Next wave; OK to buy, hold or confirm | the same keys |
| Quit | Back on the title screen, or hold Back | |

<img src="screenshots/wave.png" alt="Wave 16: the potato among ghouls, bats and an eye, with peas flying and a cloud where a monster fell" width="384"> <img src="screenshots/shop.png" alt="The shop after wave 7: three cards with their prices in souls, and the buttons Reroll and Next wave below" width="384">

<img src="screenshots/level.png" alt="Level up: three free upgrades to choose one from, and +1 max health" width="384">

<img src="screenshots/boss.png" alt="Wave 10: the Pumpkin King with his health bar at the top of the arena" width="384"> <img src="screenshots/mutation.png" alt="Wave 20: MUTATION! The Pumpkin King at half health, with thorns and two rows of teeth, and his solid seeds" width="384"> <img src="screenshots/pause.png" alt="The pause screen: health, kills, and the pea gun, weapons and upgrades you have with their levels" width="384">

## On your real Flipper

### Download (easiest)

1. Download [`spud_arena.fap`](https://github.com/davyschroeder/fz_spudarena/releases/latest/download/spud_arena.fap). It is built automatically from the newest code on `main` for the official firmware.
2. Open [qFlipper](https://flipper.net/downloads) and connect your Flipper with USB.
3. In the file manager, drag the file to `SD Card/apps/Games`.
4. Start it on your Flipper with **Apps → Games**.

Does the Flipper say the API doesn't match? Update the firmware in qFlipper first.

### Build it yourself

1. Download this repository (Code → Download ZIP) or clone it. The app needs `application.fam`, `spud_arena.c` and `spud_arena.png` together in one folder.
2. Install [ufbt](https://github.com/flipperdevices/flipperzero-ufbt) and connect your Flipper with USB.
3. Build and start the game in that folder:

```
pip install --upgrade ufbt
cd fz_spudarena
ufbt launch
```

After that the game is also listed under Apps → Games. Your best run is kept on the SD card (`apps_data/spud_arena/best.bin`).

## Status

Every push to `main` is built with ufbt on GitHub for the official firmware, so the code compiles. It has not been played on a real Flipper yet: if something is off, please open an issue. What has been tested besides the build:

- The C version was run on a PC against a small stand-in for the Flipper API, with strict warnings and with address and undefined-behaviour checks on, by a script player for hundreds of games. Those games were also used to set the numbers: how fast monsters come, how tough they get and what upgrades cost.
- 1.9 (tier 1 items, a tougher first boss, bigger waves): the test player now also reports how many souls it has in each shop and how many of the three cards it can pay. In 1.8 it had 8 souls after wave 1, could pay 1.3 cards and bought 0.6: the first shops were mostly for looking. With tier 1 items it pays 2.2 cards and buys 1.4. Measured one by one (by leaving each out), Twine was worth the most: the player that buys with taste never bought Magnet, and a cheap +1 Magnet showed what it misses. A player that always takes Magnet wins 12 in 100, with tier 1 items and without. The first boss has twice the health (375 → 750, the fight lasts 49 seconds instead of 26), monsters grow a bit faster from wave to wave (the health curve's square term 0.07 → 0.09) and the last boss has 22,500 instead of 18,000. The player that buys with taste wins 15 games in 100 (1.1 in 1.8, when it never took Magnet), the one that buys anything 9.4 (9.5 in 1.8). The first boss is now the wall: the player with taste loses a quarter of its games there instead of a tenth, the one that buys anything half instead of a third. The pause screen got pages, because with eighteen items the list no longer fits.
- 1.8 (the potatoes' own looks, the mutation): the release check now compares 47 screens dot for dot (among them the eight potatoes standing and walking, and five of the Pumpkin King: with the notch in his bar, while he mutates, after it with his heavy seeds, and the banner) and 16 scripted games, 4 of which go straight to the last wave to meet the mutation. All 11,753 compared moments are identical in both versions, and 1,160 games ran without runtime errors. What the mutation does to the balance, 1,200 games per setting by the player that buys with taste: without it 25 games in 100 are won, with it 1 in 100. Almost all of that is the double damage (double damage alone: 4 in 100, double speed alone: 23 in 100). That player is poor at staying out of the King's reach, so a person will do better, but the last fight is now far harder than anything before it. Both are one number in the source (`MUT_SPEED`, `MUT_DMG`). Not tried on a real Flipper yet.
- 1.7 (a price for every potato, rare items later, a pad you can slide over): each potato was played 1,500 times by the player that buys with taste. It won 41 games in 100 with Spud and 52 with Scholar, but 19 with Merchant. Now the eight are between 18 and 32 (24 overall, 15 for the player that buys anything). Tried and dropped: a tater tot that can be hit. It trails behind you, right where the monsters are, so nothing you do keeps it safe (2 to 8 games in 100 won). A rare item for free at wave 8 lifts the 24 in 100 to between 31 (Garlic) and 50 (Clover). The release check ran again: 1,160 games without errors, 26 screens the same dot for dot, and all 11,110 compared moments of 12 scripted games identical in both versions (the 13 moments that were a dot apart in 1.6 came from the comparison itself: the browser version rounds the walking speed to single precision). The on-screen pad was tested with made-up pointer events, 30 checks, not yet on a real phone.
- 1.6 (a new balance, rare items): two new script players were written for this, one that walks away from the monsters and buys whatever it can pay, and one that also buys with taste. They played tens of thousands of games on a PC to measure what every upgrade, weapon, item and potato is worth. Before: 95 of 100 hits cost 1 health (so Armor did nothing), 8 of 10 lost games ended at the first boss and nobody died after it, and the start weapons won between 8 and 61 games in 100. Now a hit costs 1 to 8, the lost games are spread over the whole run (about 3 in 10 of them at the last boss, 1 in 8 at the first), and the start weapons win between 33 and 43 in 100 with the player that buys with taste (38 in 100 overall; 21 with the one that buys anything). 1,160 games ran with undefined-behaviour and bounds checks without errors, 360 of them with a rare item from the first wave. 26 screens (all eight potatoes, shop cards for every rare item, the field with garlic, onion rings and a heart, the pause list) are the same dot for dot in the Flipper code and the browser version. And both versions played 12 scripted games of up to six minutes with the same random numbers, half of them with all six rare items: of 11,492 compared moments (health, souls, XP, kills, where you stand, how many monsters and how much health they have left) 11,479 were identical, and the other 13 were one dot apart in one game.
- 1.3 (weapon choice and levels): the C version ran 300 games against the stand-in with undefined-behaviour and bounds checks, without errors. The script player, which only walks in circles, used to survive all twenty waves in about 1 of 50 games; with levels (about 8 per game) it now does so in about half, mostly with the pea gun, carrots or beet bombs. Onion rings and popcorn are the harder start. The pick screen is the same pixel for pixel in both versions.
- The C version and the browser version were run side by side with the same script and the same random numbers, twice for 6,000 frames: once with only the pea gun and once with all four extra weapons. 5,877 and 5,813 of the screens were the same pixel for pixel, and the game state (wave, health, souls) stayed the same all the way. Now and then a sprite lands one pixel apart, because the Flipper calculates with 32-bit numbers and the browser with 64-bit ones.

## Files

| File | What it is |
|---|---|
| `spud_arena.c` | The game for the Flipper |
| `application.fam` | App manifest for ufbt |
| `spud_arena.png` | Icon in the app menu (10x10) |
| `web/index.html` | The browser version as one file, also playable from disk |
| `screenshots/` | Pictures for this page |

By Invict Game Studio.
