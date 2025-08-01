# ⌨️ Realtime Keylogger in C (Linux)

A real-time keylogger written in C for educational and research purposes.  
Captures and displays keystrokes from a Linux input device (`/dev/input/eventX`) with minimal latency.

> ⚠️ **This project is for educational use only. Do not use it on machines you do not own or without explicit permission.**

---

## 🚀 Features

- Captures keyboard input directly from the Linux input subsystem
- Maps key codes to readable characters using `linux/input-event-codes.h`
- Outputs pressed keys in real time to the terminal
- Lightweight and fast (no dependencies beyond libc)

---

## 🧠 How It Works

This keylogger listens to input events (`EV_KEY`) from `/dev/input/eventX`.  
It only reacts to key press events (value == 1), then uses a static `keymap[]` array to convert key codes to characters or key names.

---

## 🛠️ Build Instructions

```bash
make
