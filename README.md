# Spud Arena

*A Harvest of Horror*, now on the Flipper Zero. You are a potato with a weapon of your choice: a pea gun, carrots, onion rings, popcorn or beet bombs. Survive twenty waves of monsters, harvest their souls and spend them on upgrades between the waves. The Flipper version of the [SNES homebrew Spud Arena](https://davyschroeder.nl/spud-arena.html), made for a 1-bit screen of 128 by 64 pixels.

<img src="screenshots/title.png" alt="The title screen: SPUD ARENA, A HARVEST OF HORROR, and a potato chased by a ghoul" width="384"> <img src="screenshots/char.png" alt="Pick your potato: eight characters in a row, with what the chosen one does and what it pays for that" width="384"> <img src="screenshots/pick.png" alt="Pick your weapon: the pea gun, carrots, onion rings, popcorn and beet bombs, with the pea gun chosen" width="384">

**Play it in your browser:** [davyschroeder.nl/spud-arena-flipper.html](https://davyschroeder.nl/spud-arena-flipper.html)

## How to play

- First you pick your potato (see the table below), then the weapon you start with: the pea gun, carrots, onion rings, popcorn or beet bombs. Left and Right choose, OK starts. The others can turn up in the shop later.
- Walk with the D-pad. Your weapons aim at the nearest monster and fire by themselves, so all you do is move and stay alive.
- OK pauses the game and shows how you're doing: health, your level, kills, and every weapon and upgrade you have with its level.
- A blinking cross shows where a monster is about to come up. Standing on it? Then the monster comes up a little farther away, never on top of you. Ghouls walk straight at you, bats flutter, from wave 5 eyes keep their distance and spit seeds, and from wave 9 brutes push through everything.
- Every monster drops a soul. Walk close and it flies to you; at the end of a wave the souls still lying around are yours too.
- Every soul is also XP: the dotted line under the status bar fills up solid. A full line is a level: +1 max health right away, and after the wave you choose one of three upgrades for free, before the shop opens. The next level takes a little more XP each time.
- A wave lasts as long as the clock at the top, and it beeps for the last three seconds. After it the shop opens: three cards on top, and the buttons Reroll (new cards for a few souls) and Next wave below. Choose with the D-pad and press OK to buy or to confirm, so a wave never starts by accident. For the first moment the shop ignores the keys, in case you're still holding one from the wave. You start every wave with full health.
- Too few souls for a card? The line under the cards switches between what the card does and TOO FEW SOULS. Press OK on it to hold it: a little lock shows, and the card stays through rerolls and in the next shop until you buy it or press OK again to let it go.
- Waves 10 and 20 are boss waves: the Pumpkin King shoots rings of seeds and calls in ghouls, and while he's out even more monsters keep coming than in a normal wave. He's tough: 375 health in wave 10 and 1,500 in wave 20. The wave ends when he falls. Beat wave 20 and you've survived the harvest.

Each of the eight potatoes plays by a rule of its own:

| Potato | What makes it special | What it pays for that |
|---|---|---|
| Spud | mashed? It sprouts back once, with half its health and a blast that hits everything around it | nothing |
| Hot Potato | leaves a trail of fire while it walks; monsters that step in it burn. +1 Speed | −3 max health |
| Couch Potato | sit still for a second (a couch appears) and all your weapons fire 50% faster | −2 Rate while walking |
| Tank | thorns: a monster that touches you is hurt too and thrown back (Armor makes them sharper). +3 max health | −1 Speed |
| Twins | a tater tot follows you and shoots peas of its own | −1 Damage |
| Scholar | souls give double XP, so twice as many free upgrades | the shop costs 20% more |
| Merchant | the shop is 15% cheaper, the first reroll in every shop is free, and after every wave you get interest: 1 soul per 10 you kept, 5 at most | souls give half XP |
| Leech | every 5th kill heals 1 health, and below half health you do +1 damage | waves don't refill your health |

<img src="screenshots/hot.png" alt="The Hot Potato with a trail of small flames behind it" width="384"> <img src="screenshots/twins.png" alt="The Twins: the potato with its tater tot next to it" width="384">


| Upgrade | What it does |
|---|---|
| Damage | +1 damage per pea |
| Rate | shoot faster |
| Range | shoot farther |
| Multi | one more pea per shot, in a fan |
| Pierce | peas go through one more monster |
| Speed | walk faster |
| Health | +3 max health |
| Regen | heal over time |
| Armor | take 1 less damage per hit |
| Magnet | pull souls from farther away |
| Harvest | more souls after every wave you survive; the harvest grows a little each wave |

The shop also sells the weapons you don't have yet. They fire by themselves too, and you can own all of them at once. Buying one again raises its level, up to 3: more damage and shorter waits. The Damage and Rate upgrades make every weapon stronger. Multi only turns up once you have the pea gun, and Pierce once you have the pea gun or popcorn.

| Weapon | What it does |
|---|---|
| Pea gun | shoots peas at the nearest monster; Multi, Pierce and Range work on it (+1 pea damage per level) |
| Carrot | throws a slow carrot at the nearest monster that goes through everything on its way |
| Onion | onion rings circle around you and hurt every monster they touch (one ring per level) |
| Corn | popcorn bursts in all directions when monsters come close (more kernels per level) |
| Beet | lobs a beet bomb onto a monster, and the blast hurts everything around it |

The shop now and then also has an item. You can buy each item once, and each one changes more than one thing: something gets better, something gets worse. The shop card says ITEM and the line under the cards shows what it does.

| Item | What it changes |
|---|---|
| Masher | +2 Damage, −1 Rate |
| Fryer | +2 Rate, −1 Armor |
| Peeler | +1 Pierce, +1 Range, −1 Damage |
| Spudnik | +2 Speed, −3 max health |
| Compost | +6 Harvest, −1 Speed |
| Pot lid | +2 Armor, −1 Speed, −1 Rate |

| | Flipper | Browser |
|---|---|---|
| Walk | D-pad | arrow keys or WASD (or a game controller: D-pad or stick, A = OK, B = Back) |
| Pause, with your weapons and upgrades | OK or Back | Space, Enter or Esc |
| Shop | D-pad to choose a card, Reroll or Next wave; OK to buy, hold or confirm | the same keys |
| Quit | Back on the title screen, or hold Back | |

<img src="screenshots/wave.png" alt="Wave 16: the potato among ghouls, bats and an eye, with peas flying and a cloud where a monster fell" width="384"> <img src="screenshots/shop.png" alt="The shop after wave 7: three cards with their prices in souls, and the buttons Reroll and Next wave below" width="384">

<img src="screenshots/level.png" alt="Level up: three free upgrades to choose one from, and +1 max health" width="384">

<img src="screenshots/boss.png" alt="Wave 10: the Pumpkin King with his health bar at the top of the arena" width="384"> <img src="screenshots/pause.png" alt="The pause screen: health, kills, and the pea gun, weapons and upgrades you have with their levels" width="384">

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
