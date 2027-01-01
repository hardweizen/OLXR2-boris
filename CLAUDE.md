# Notes for working on this repository

- `cheatsheet.md` lists every function, menu and button combination this firmware adds. Update it in the same commit whenever one of
  them changes or is added, and raise the version in its title together with `BORIS_VERSION` in `CMakeLists.txt`.
- The README, `docs/ENGINES.md` and `.github/releases/OLXR2-boris-v<version>.md` describe the same functions: keep them in line.
- The manual, `docs/manual/index.md`, is for LXR-02, FM-1 and browser. The same file (with `docs/lxr.jpg` and `docs/fm1.jpg`) is in the repository
  olxr2-boris-fm1, which makes the website from it: change both. It is in our own words: no text or pictures from Erica Synths' manual.
- `docs/ENGINE_DEFAULTS.md` lists the standard settings of all engines (`kitEngines_info` in `KitEngines.c`, `initKit.c`): update it with them.
- Releases are named "OLXR2+boris <version> - <changes>", e.g. "OLXR2+boris 0.19 - Mikado randomizer". The changes come from the first
  line of the release text: `<!-- title: Mikado randomizer -->`.
- As long as the version is a beta (`1.11b`), every release text has this note above "New in", word for word:

  > **This is a beta release.** It is not recommended to be used in an actual live show, though the author personally doesn't care and does it anyway.
  > If you notice any strange or faulty behaviour please get in touch so we can fix it.
