# SimpleBench

A lightweight, deterministic desktop workbench for hardware development and debugging—bringing bench instruments, serial/RF telemetry, live plotting, and packet inspection together into one unified GUI.

## Overview

**SimpleBench** is designed around a clean separation between hardware/protocol I/O and the user interface so high-rate telemetry never stalls controls or rendering:

- **Unified Bench Workspace:** Control instruments, monitor live channels, and inspect raw or framed traffic from a single window.
- **Deterministic Data Flow:** Background transport threads push timestamped samples and packets through lock-free ring buffers to the UI thread.
- **Built-in Simulation & Replay:** Test layouts, parsers, and plots offline using synthetic signal sources or recorded bench sessions without physical hardware attached.
- **Modular Instrument Architecture:** Add new devices, framing protocols, or instrument panels without modifying core windowing or rendering code.