# vi Crash Recovery

- Swap file (.filename.swp): updated periodically during editing. Next time
  you open the file, vi detects the swap file and offers to recover it. This
  is the mechanism that actually protects unsaved work from a crash.
- Undo history: kept in memory only during the session, so it's lost on
  crash unless `set undofile` was enabled beforehand.
- Registers: hold yanked/deleted text in memory, also lost on crash unless
  viminfo was saved.
- Backup files (~filename): only written at save time, so they don't help
  recover changes that were never saved.
- Auto-recovery: running `vi -r filename` (or vi prompts automatically)
  rebuilds the file from the swap file.

## Recommended strategy
Swap-file recovery via `vi -r` is the most reliable option, since it's the
only mechanism that captures the file's state before a crash without
requiring a prior manual save. For extra safety on critical config files,
combine this with periodic `git commit`s as a second layer of protection.
