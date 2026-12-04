# Dots and Boxes — Sprint 1

## Description
A two-player console-based Dots and Boxes game implemented in C using a 4 × 5 grid of boxes.

## Project Structure
- `main.c` — Program entry point.
- `board.c` and `board.h` — Board management.
- `game.c` and `game.h` — Game logic and player turns.
- `Makefile` — Compilation and linking.

## Compilation
Run `make` to compile the program.

Run `./dotsandboxes.exe` to start the game.

## Gameplay
Players A and B take turns connecting adjacent dots by entering four coordinates: row1, col1, row2, col2. Completing a box awards a point to the player.

## Environment
The game was compiled and tested on Alpine Linux using Oracle VirtualBox.

## Debugging
GDB was used to set breakpoints, step through functions, and inspect local variables.

Valgrind reported zero memory errors and no memory leaks during the tested gameplay sequence.
## Sprint 3: Network multiplayer
Build on Linux with `make clean && make`. Host chooses 3; client chooses 4 and enters the host IPv4 address. TCP port 5000 must be reachable. Both machines maintain identical game state by exchanging valid moves in turn order. A receiver pthread stores incoming moves in a mutex-protected mailbox; a condition variable coordinates the game and receiver threads. The main thread alone modifies the board. This is intended for trusted peers on a LAN, not public Internet play.

Run `python3 tests/test_network.py` after compiling for a full loopback game test. For two VMs use bridged networking or a shared host-only network and obtain the host IP with `ip addr`. On Alpine install build-base, gdb and valgrind with apk as root. Run `gdb ./dotsandboxes` and `valgrind --leak-check=full ./dotsandboxes` on both peers for debugging evidence. Retain the Sprint 1 VM autologin/startup configuration, pointing it to the updated executable. Verify on actual VMs before submission.
