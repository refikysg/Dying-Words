# Dying Words

> Die once. Come back as nobody.

A Red Dead Redemption 2 ScriptHook plugin that makes masks, bandanas, clothing swaps and horse
context behave like a real disguise. The law stops recognising you while you are masked, bounties
don't stick, and changing your outfit out of sight lets you walk away from a pursuit.

Single-file C++ plugin, no runtime dependencies beyond ScriptHookRDR2.

## Features

- **Mask & bandana anonymity** — your identity stays hidden while you are masked in sight of lawmen
  or active searchers. Removing the mask in their line of sight blows your cover.
- **Bounty protection** — while your identity holds, new bounties are rolled back to the baseline
  you had when you were last clean.
- **Outfit & mount evasion** — changing visible clothing and/or swapping horses while unseen
  establishes a persistent disguise that survives coming back into range, until you wear the
  reported outfit again, remount the reported horse, or unmask in sight.
- **Pursuit breaking** — while disguised, engaged lawmen are silenced and their task queues are
  cleared once per disguise, and a stalled pursuit is force-cleared after a configurable delay.
- **Mission, death and flicker safety** — the mod yields during missions and death, and uses a short
  grace window so native state flicker does not tear the disguise down and rebuild it every frame.
- **Unknown-suspect HUD override** — optional, see *Known limitations* below. **Disabled by default**
  because the global indices are unverified for current game builds.

## Install

1. Install [ScriptHookRDR2](https://www.dev-c.com/rdr2/scripthookrdr2/) (requires `ScriptHookRDR2.dll`
   and an ASI loader such as `dinput8.dll`).
2. Copy `script.asi` and `MaskedCustom.ini` into your RDR2 game folder, next to `ScriptHookRDR2.dll`.
3. Launch the game. The INI is created / extended automatically on first run.

## Build

Requirements:

- Visual Studio 2022 or newer with the **Desktop development with C++** workload (x64).
- The RDR2 ScriptHook SDK, containing `inc/` (headers) and `lib/ScriptHookRDR2.lib`.

The project expects the SDK in a sibling folder of the repository:

```
parent/
  rdr2_scriptHook_sdk/   <- inc/, lib/
  RDR2_Scripts/          <- this repository
```

If your SDK lives elsewhere, either set the `RDR2_SDK` environment variable (used by `build.bat`) or
pass `/p:RDR2SdkRoot=<path>` to MSBuild.

```
build.bat
```

The build writes `build\Release\MaskedCustom.dll` and copies it to `output\script.asi` together with
the INI. `build.bat nopause` is the non-interactive form.

The `sdk/` folder holds one file: `natives.h`, regenerated from the community
[nativedb](https://alloc8or.re/rdr3/nativedb/) because the SDK's own header predates the `LAW::`
bounty natives. Blade's SDK headers are **not** vendored — they come from your own SDK download.

## Configuration

`MaskedCustom.ini`, section `[Settings]`. Existing user values are never overwritten when new keys
are added — missing keys are appended with their defaults.

| Key | Default | Range | Meaning |
| --- | --- | --- | --- |
| `DisableDuringMissions` | `1` | 0/1 | Yield while a mission is active. |
| `HideIdentityWhileMasked` | `1` | 0/1 | Enable the wanted-HUD identity override (see limitations). |
| `EvadeByChangingClothes` | `1` | 0/1 | Enable outfit/mount evasion. |
| `TrackMountDisguise` | `1` | 0/1 | Include the active horse in disguise matching. |
| `DetectionRadius` | `65` | 15–150 | Law/searcher detection radius in metres. |
| `IncidentGraceMs` | `500` | 0–3000 | Flicker bridge after an incident drops. |
| `CombatRevealsIdentity` | `1` | 0/1 | Any hostile in combat counts as "seen". Set 0 so wildlife/random hostiles do not. |
| `BreakActivePursuit` | `1` | 0/1 | Clear task queues on engaged lawmen (once per cop per disguise, radius-bounded). |
| `BountyRollback` | `1` | 0/1 | Roll back bounties while hidden. |
| `DisguiseEscapeDelayMs` | `20000` | 0–120000 | After this long with a fresh disguise and no resolution, force-lose the pursuit. `0` disables. |
| `DisguiseEscapeGraceMs` | `10000` | 0–60000 | How long the disguise keeps holding after a forced escape. |
| `DisguiseMaxDurationMs` | `120000` | 0–600000 | Hard cap on suppression per disguise. On expiry the mod releases all suppression and does not re-arm until you are clean. `0` = unlimited. |
| `WantedGlobalsLayout` | `auto` | `auto`/`legacy` | `auto` refuses to write identity globals that fail validation. `legacy` forces the original 64-bit writes. |
| `DiagnosticsHotkeyVk` | `121` | 0–255 | Virtual-key code that writes a diagnostic report on demand. `121` = F10, `0` disables. |
| `DebugOverlay` | `0` | 0/1 | On-screen debug text. The log file is written regardless. |

## Diagnostics

The mod is always logging, so a bug report never needs a special run:

- `%LOCALAPPDATA%\MaskedCustom.log` — current session. The previous session is kept as
  `MaskedCustom.prev.log`, which makes before/after comparisons easy.
- Every line carries wall clock, session uptime, frame number, level and tag:
  `[00:12:14.865][+30.000][f001801][I][STATE    ] clean=0 wanted=2 masked=0 ...`
- `STATE` lines are written only when the decision state actually changes; `HB` heartbeats prove the
  mod is alive. There is no per-frame spam.
- `REPORT` blocks contain config, episode state, appearance/pose, suppression, bounty, performance
  counters and a replay of the last events. They are written automatically on the first occurrence of
  each anomaly, on disguise expiry, at the end of any episode that used a disguise, on the hotkey and
  at unload.
- Anomalies are logged as `[E][ANOMALY]` — for example suppression held while the wanted level is
  pinned, a wanted level unchanged for 90 s, an everyone-ignore leak, bounty-clamp thrash, an
  `update()` over 8 ms, an unknown clothing signature, or a rejected globals layout.

Press **F10** in game to write a report at any moment.

## Known limitations

- **The wanted-identity globals are unverified.** The indices target game build 1.0.1491.50 and were
  not re-derived for later patches. A runtime probe shows the suspect slot holding
  `0x0000024BFFFFFFFF` (32-bit `-1` followed by `32-bit 587`) rather than the 64-bit handle the code
  assumes, and the identity/label slots reading zero in every observed state. `auto` mode therefore
  refuses to write and logs `WANTED_GLOBALS_REJECTED` with the reason. Set
  `WantedGlobalsLayout=legacy` only if you have verified the offsets against your own build — a wrong
  index writes into unrelated game state instead of failing loudly. The `GLOBALS_PROBE` lines in the
  log (slot stride plus per-index `u64`/`lo32`/`hi32`) are the evidence needed to correct them.
- Behavioural assumptions that cannot be checked from a header: the line-of-sight trace type (`17`),
  the `"mask_up"` wearable-state hash, the `REL_COP` relationship hash, and the parameter semantics of
  `CLEAR_PED_TASKS` / `STOP_PED_SPEAKING`.
- `SET_EVERYONE_IGNORE_PLAYER` is global: while a disguise is active, *all* NPCs ignore the player,
  not only lawmen.
- If your identity is revealed, changing outfit again out of sight returns you to anonymous for the
  remainder of that episode. This also rolls the bounty back to your clean baseline.
- `DetectionRadius` bounds the law scan; peds beyond the `worldGetAllPeds` pool capacity are not seen.

## License

Released into the public domain under the [Unlicense](UNLICENSE). Do whatever you want with the
original code; no attribution required, no warranty given.

**Not covered by that dedication:** `sdk/natives.h`, which is regenerated from the community
native database at [nativedb](https://alloc8or.re/rdr3/nativedb/). The ScriptHookRDR2 SDK is a
build dependency you download yourself and is not redistributed here. See
[THIRD-PARTY.md](THIRD-PARTY.md) for the full breakdown — it also covers trademarks and why no game
assets and no third-party binaries are included.

This project is not affiliated with or endorsed by Rockstar Games or Take-Two Interactive.
