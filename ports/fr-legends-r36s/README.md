# FR Legends for R36S (PortMaster)

An unofficial port that runs the Android version of **FR Legends** natively on the R36S, with the game's touch controls mapped to the handheld's buttons.

**The game is not included.** You need your own copy. This project is not affiliated with or endorsed by the developers of FR Legends.

![Main menu](https://raw.githubusercontent.com/Andre3ee/portmaster-unity/main/ports/fr-legends-r36s/screenshots/menu.png)

| | |
|---|---|
| ![Driving](https://raw.githubusercontent.com/Andre3ee/portmaster-unity/main/ports/fr-legends-r36s/screenshots/driving-1.png) | ![Drifting](https://raw.githubusercontent.com/Andre3ee/portmaster-unity/main/ports/fr-legends-r36s/screenshots/driving-2.png) |

## Account and save data

With the console connected to Wi-Fi, you can sign in to your own FR Legends account and load the data you have on your phone.

Online play with other players has **not been tested**.

## Requirements

- An R36S with PortMaster (tested on one device only)
- FR Legends **0.4.7** for Android, as a `.apks`, `.apkm` or `.xapk` file that includes the `arm64_v8a` split
- About 500 MB free on the SD card

Other game versions, handhelds and firmwares are untested.

## Installation

1. Download `FR_Legends_R36S_port.zip` from the Releases page.
2. Extract it into your `ports` folder. You should get `ports/FR Legends.sh` and `ports/frlegends/`.
3. Copy your game file into `ports/frlegends/gamedata/`.
4. Start **FR Legends** from the Ports menu. The first launch sets the game up and takes a little longer. You can delete the file in `gamedata` afterwards.

## Controls

The game has two modes. Press **SELECT** to switch between them: use the cursor in menus, and switch to driving once you are on the track.

| Button | Menu mode (cursor visible) | Driving mode |
|---|---|---|
| Left stick | Move cursor | Steer |
| D-pad | Move cursor one slot | Steer |
| A | Click | Handbrake |
| B | Back | - |
| R2 | Next car (garage) | Throttle |
| L2 | Previous car (garage) | Brake |
| L1 | Jump to first owned part | - |
| R1 | Jump to first shop part | - |
| Y | - | Camera |
| X | - | Headlights |
| START | - | Pause (then SELECT for the cursor) |
| SELECT + START | Quit | Quit |

In the game settings, choose **arrow buttons** for steering.

Button positions are defined in `ports/frlegends/touchmap.txt` as fractions of the screen. You can edit them without recompiling.

## Known limitations

- Real-money purchases and rewarded ads do not work, because there are no Google Play services on the device.
- Online play with other players has not been tested.

## Troubleshooting

The log is in `ports/frlegends/log.txt`. Check it for personal information before attaching it to an issue. Never attach APK files or your `data` folder, which holds your saves and may hold your account session.

## Changes compared to upstream

- Stubs for Google's consent SDK (UMP) and Mobile Ads initialisation, so the game no longer hangs on the loading screen
- Java method lookup accepts dotted class names in signatures
- Touch mapping from gamepad buttons to screen positions (`touchmap.txt`)

## Credits and licence

Built on [portmaster-unity](https://github.com/wild1walker/portmaster-unity) by wild1walker, under the MIT licence. It includes third-party code under other licences: see `THIRD_PARTY.md` and `frlegends/licenses/` in the release.

The port changes were developed with help from Claude.

FR Legends and its assets belong to their respective owners.
