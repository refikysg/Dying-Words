# Third-party notices

This repository contains or depends on third-party material. Read this before
redistributing.

## Summary

**No third-party source code is redistributed by this repository.** The only
non-original file is `sdk/natives.h`, a mechanically regenerated declaration
header. Alexander Blade's ScriptHookRDR2 SDK is a *build dependency* that you
download yourself; it is not vendored here.

## ScriptHookRDR2 SDK — build dependency, not included

- Author: Alexander Blade — <https://www.dev-c.com/rdr2/scripthookrdr2/>
- This project builds against the SDK you download from the author. The download
  provides `inc/` (the headers `main.h`, `types.h`, `enums.h`, `nativeCaller.h`,
  `natives.h`) and `lib/ScriptHookRDR2.lib`.
- The project places your SDK's `inc/` on the include path **ahead of** `sdk/`,
  so the four SDK headers come from your own copy. `build.bat` fails with a
  clear error if the SDK is missing, rather than silently building against
  something else.
- Earlier revisions of this repository vendored copies of `main.h`, `types.h`,
  `enums.h` and `nativeCaller.h`. They were removed because redistributing them
  is not permitted by the SDK's terms. See *History* below.

## ScriptHookRDR2 runtime (`ScriptHookRDR2.dll`, `ScriptHookRDR2.lib`)

- Also Alexander Blade's. Not included in this repository, not redistributed
  here. Users must download it from the author's site.
- The build links against `ScriptHookRDR2.lib` from your local SDK download; see
  README § Build.

## `sdk/natives.h` (regenerated)

- This single file is **not** Alexander Blade's and does not derive from the
  SDK's own `natives.h`. It was regenerated from the community native database
  at <https://alloc8or.re/rdr3/nativedb/> (`natives.json`), because the SDK's
  shipped header predates the `LAW::` bounty natives this plugin needs.
- It shadows the SDK's `natives.h` by design; do not add the SDK's `inc/` after
  `sdk/` on the include path or the build will lose those natives.
- Regenerate it rather than hand-editing it; see the note at the top of the file.
- Its content is mechanical: one `static` wrapper per native, consisting of the
  native's name, its hash, parameter types and a call to `invoke<>()`. The file
  contains **no nativedb descriptions, notes or free text** — only the
  identifiers, hashes and signatures, which are facts about the engine's
  scripting interface rather than creative works. Names and hashes are not
  copyrightable; parameter names and signatures are at most thin factual schema,
  which is generally not protected as such.
- The native database is a community project, not affiliated with Rockstar. If
  you reuse this file outside this repository, attribute nativedb above. No
  license file is distributed with `natives.json` at the time of writing.
- If you need an entirely unencumbered tree, delete this file and regenerate the
  header into your own SDK checkout instead.

## Game content and trademarks

- Red Dead Redemption 2, Rockstar Games and Take-Two Interactive are trademarks
  of their respective owners.
- This project contains **no game assets**: no models, textures, audio, text
  tables, scripts or extracted data.
- It contains game *global index constants* and hash key strings (for example
  `"masks"`, `"mask_up"`, `"REL_COP"`) used to call the game's own native
  scripting functions. Names and identifiers are not copyrightable; they are
  facts about the engine's interface.
- No game binaries are modified or redistributed. The plugin is loaded by the
  user's own script hook at runtime.

## Trademark and naming

"MaskedCustom" is the original internal project name. The published repository
name was changed for presentation only; no third-party naming was reused.
Nothing here claims affiliation with, endorsement by, or sponsorship from
Rockstar Games, Take-Two Interactive, or Alexander Blade.

## What was deliberately left out

The upstream development folder this repository was extracted from also
contained research material: compiled plugins by other authors and disassembly
listings. None of that is included here, because redistributing other people's
binaries is both a licensing and a takedown risk.

No Copyright.txt, license file, readme, image, audio file, model, texture or
compiled binary from any other modder, Rockstar Games or Take-Two Interactive is
present in this repository.

## History

The repository's first published revisions vendored `sdk/main.h`, `sdk/types.h`,
`sdk/enums.h` and `sdk/nativeCaller.h` — copies of Alexander Blade's headers,
each carrying his `(C) Alexander Blade 2019` notice — and described them as
included "so the project builds without the reader having to reconstruct a
matching header set". They were removed in the revision that introduced this
notice. Git history still contains them; anyone who forked or mirrored an
earlier commit should apply the same removal.
