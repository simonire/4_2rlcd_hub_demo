# Source provenance

Repository: https://github.com/pocket-nexus/pocketjs

Snapshot: main archive downloaded 2026-11-29/30, crate version 0.17.0.
Archive SHA256: 33733FBEBD2317EC49EA7672CADEC10D175E0AA6CD74CDB6630CF84AA715217B
This is an archive identity, not a Git commit identifier.

Selected upstream engine crates are copied without source modifications.
Only this packaging workspace Cargo.toml is custom: unrelated platforms are omitted.
The raster crate is included to satisfy the upstream core dev-dependency manifest;
it is NOT linked into the CH585 firmware. Upstream LICENSE is retained.
Registry dependencies are pinned by ../../Cargo.lock and vendored separately.
