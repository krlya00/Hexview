# hexview
A minimal command-line hex dump viewer written in C (C11).

## Build
Clone the repository and compile:

```
git clone https://github.com/krlya00/hexview.git
cd hexview
make
``` 

This requires a C11 compiler (GCC or Clang) and `make`.  
If you don't have `make`, compile directly with:
```
gcc -Wall -Wextra -std=c11 -O2 -o hexview main.c
```

No external libraries are needed.

## Usage
```
./hexview <file> [start_offset] [length]
```
- `file` – Path to the file to dump.
- `start_offset` – Byte offset to start from. Accepts decimal or `0x`-prefixed hexadecimal. Default: `0`.
- `length` – Number of bytes to display. Default: `256`.

If the specified range exceeds the file size, the program automatically trims it.
If no bytes are available (empty file or zero-length request), the program prints a message and exits cleanly.

## Example
Command:
```
./hexview test.bin 0x10 32
```
Output:
```
00000010 48 65 6C 6C 6F 20 57 6F 72 6C 64 21 0A 00 00 00 |Hello World!....|
00000020 FF FE 00 00 01 02 03 04 05 06 07 08 09 0A 0B 0C |................|
```

## Dependencies
- C11 compiler (GCC, Clang, or equivalent)
- Standard C library
- `make` (optional, direct `gcc` compilation also works)

## Limitations
- File size is limited by the `long` type (typically 2 GB on 32‑bit platforms).
- Does not support reading from standard input.
- No search, color, or interactive features.

## License
This project is provided under the MIT License. See the `LICENSE` file for details.
