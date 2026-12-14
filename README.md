# Linux Input Event Reader (C)

A small C program that reads raw events from a Linux `evdev` device
(`/dev/input/eventX`) and prints key presses in real time. It's a learning
project for understanding how the Linux input subsystem delivers keyboard
events to user space.

> **Scope and ethics.** This tool reads from local input devices, which
> requires root or membership in the `input` group — it is not a stealth or
> remote capture tool. Use it only on machines you own or are explicitly
> authorised to use. It is published for education and research into the
> Linux input stack.

## How it works

The kernel exposes input devices as character files under `/dev/input/`.
Each read returns a fixed-size `struct input_event` (timestamp, type, code,
value). For keyboards the type is `EV_KEY` and the value is `1` (press),
`0` (release) or `2` (autorepeat). This program listens for presses and maps
each key code to a readable name with a lookup table.

## Requirements

- Linux with `evdev` (any modern distribution)
- GCC or Clang, and `make`
- Permission to read `/dev/input` (root, or the `input` group)

## Build

```bash
make
```

## Usage

List the available input devices and their names:

```bash
sudo ./input_reader --list
```

```
/dev/input/event0    Power Button
/dev/input/event3    AT Translated Set 2 keyboard
...
```

Then read key presses from the device you want:

```bash
sudo ./input_reader /dev/input/event3
```

Press `Ctrl+C` to stop.

To avoid `sudo`, add your user to the `input` group (then log out and back in):

```bash
sudo usermod -aG input "$USER"
```

## Project structure

```
include/keymap.h       key code -> name lookup table
src/input_reader.c     device listing and event loop
Makefile
```

## Notes on the implementation

- The key-name table is sized to `KEY_CNT` and every lookup is bounds-checked,
  so out-of-range or unmapped codes print as `code <n>` instead of reading
  past the array.
- `read()` is interrupted cleanly by `Ctrl+C` (`SIGINT`) and short reads stop
  the loop rather than spinning.
- The device path is a command-line argument, not hard-coded.

## License

MIT — see [LICENSE](LICENSE).
