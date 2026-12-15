# Spud Arena

*A Harvest of Horror*, now on the Flipper Zero. You are a potato with a pea gun, and later carrots, onion rings, popcorn and beet bombs. Survive twenty waves of monsters, harvest their souls and spend them on upgrades between the waves. The Flipper version of the [SNES homebrew Spud Arena](https://davyschroeder.nl/spud-arena.html), made for a 1-bit screen of 128 by 64 pixels.

<img src="screenshots/title.png" alt="The title screen: SPUD ARENA, A HARVEST OF HORROR, and a potato chased by a ghoul" width="384">

**Play it in your browser:** [davyschroeder.nl/spud-arena-flipper.html](https://davyschroeder.nl/spud-arena-flipper.html)

## How to play

- Walk with the D-pad. The pea gun aims at the nearest monster and fires by itself, so all you do is move and stay alive.
- OK is a dash: a quick dart in the way you walk, during which nothing can hurt you. The little bar at the top shows when it's ready again.
- A blinking cross shows where a monster is about to come up. Ghouls walk straight at you, bats flutter, from wave 5 eyes keep their distance and spit seeds, and from wave 9 brutes push through everything.
- Every monster drops a soul. Walk close and it flies to you; at the end of a wave the souls still lying around are yours too.
- A wave lasts as long as the clock at the top. After it the shop opens: three upgrades, Left and Right to choose, OK to buy, Up to roll new ones (for a few souls), Down for the next wave. You start every wave with full health.
- Waves 10 and 20 are boss waves: the Pumpkin King shoots rings of seeds and calls in ghouls. The wave ends when he falls. Beat wave 20 and you've survived the harvest.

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

Besides the pea gun the shop sells four more weapons. They fire by themselves too, and you can own all of them at once. Buying one again raises its level, up to 3: more damage and shorter waits. The Damage and Rate upgrades make every weapon stronger.

| Weapon | What it does |
|---|---|
| Carrot | throws a slow carrot at the nearest monster that goes through everything on its way |
| Onion | onion rings circle around you and hurt every monster they touch (one ring per level) |
| Corn | popcorn bursts in all directions when monsters come close (more kernels per level) |
| Beet | lobs a beet bomb onto a monster, and the blast hurts everything around it |

| | Flipper | Browser |
|---|---|---|
| Walk | D-pad | arrow keys or WASD |
| Dash | OK | Space or Enter |
| Shop | Left/Right choose, OK buy, Up reroll, Down next wave | the same keys |
| Pause | Back | Esc |
| Quit | Back on the title screen, or hold Back | |

<img src="screenshots/wave.png" alt="Wave 16: the potato among ghouls, bats and an eye, with peas flying and a cloud where a monster fell" width="384"> <img src="screenshots/shop.png" alt="The shop after wave 3: three cards, Rate, Multi and Health, each with its price in souls" width="384">

<img src="screenshots/boss.png" alt="Wave 10: the Pumpkin King with his health bar at the top of the arena" width="384">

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
- The C version and the browser version were run side by side with the same script and the same random numbers, twice for 6,000 frames: once with only the pea gun and once with all four extra weapons. 5,940 and 5,886 of the screens were the same pixel for pixel, and the game state (wave, health, souls) stayed the same all the way. Now and then a sprite lands one pixel apart, because the Flipper calculates with 32-bit numbers and the browser with 64-bit ones.

## Files

| File | What it is |
|---|---|
| `spud_arena.c` | The game for the Flipper |
| `application.fam` | App manifest for ufbt |
| `spud_arena.png` | Icon in the app menu (10x10) |
| `web/index.html` | The browser version as one file, also playable from disk |
| `screenshots/` | Pictures for this page |

By Invict Game Studio.
