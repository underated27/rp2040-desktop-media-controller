# Contributing

Use a focused branch and describe the behavior changed, affected hardware, and validation performed. Keep GPIO and timing choices in `board_config.h`, input-to-action mappings in `control_mapping.c`, and hardware-dependent code outside the host-testable modules.

Before opening a pull request:

1. Run `python3 scripts/run_tests.py` with GCC or Clang.
2. Rebuild the firmware if any C source or configuration changed.
3. Update the wiring table, control mapping, or protocol documentation when those change.
4. For changes affecting USB behavior, test real enumeration, press/release, long holds, mode switching, and disconnect/reconnect on a board. Record the host OS and board revision.

The four HID tests simulate a dispatcher and do not compile the production transport. Do not use them as proof of on-target USB correctness. Include measured evidence for claims about latency or reliability.

Do not commit build caches, SDK checkouts, credentials, or unrelated archives. Keep historical binaries clearly labeled and regenerate their checksums after intentional changes. No repository-wide license has been selected; agree on licensing before accepting external contributions intended for redistribution.
