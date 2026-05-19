# Smart File Compression Using Huffman Encoding

A simple C++ implementation of Huffman file compression and decompression.

## Files

- `main.cpp` - command-line interface for compressing and decompressing files.
- `huffman.cpp` / `huffman.h` - Huffman tree construction and encoding/decoding logic.
- `compressor.cpp` - file compression helper.
- `decompressor.cpp` - file decompression helper.
- `utils.cpp` / `utils.h` - utility functions for file I/O and bit handling.
- `Makefile` - build rules for compiling the project and running a demo.

## Build

From the project root directory, run:

```sh
make
```

This compiles the project and produces the executable `huffpress`.

## Usage

Compress a file:

```sh
./huffpress -c input.txt output.huff
```

Decompress a file:

```sh
./huffpress -d input.huff output.txt
```

## Demo

Run the built-in demo with:

```sh
make run-demo
```

It compresses `sample.txt` to `sample.huff`, decompresses back to `recovered.txt`, and compares the files.

## Clean

Remove build artifacts:

```sh
make clean
```

## Requirements

- `g++` with C++17 support
- `make`

If you are on Windows, use an environment such as MSYS2, MinGW, Git Bash, or WSL to run `make` and `g++`.
