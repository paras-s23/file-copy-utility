# CSC325 Project 02: File Copy Utility

This project is a low-level C++ file copy program built with POSIX system calls instead of high-level stream copying.

## What it does

- Copies data from a source file to a destination file
- Supports a configurable buffer size with the `-b` flag
- Supports append mode with `-a`
- Supports truncate mode with `-t`
- Prevents invalid combinations such as using append and truncate together
- Rejects attempts to copy a file onto itself

## Command-line options

- `-a`: append to the destination file
- `-t`: truncate the destination file before writing
- `-b <size>`: set the buffer size used for reads and writes

## Implementation details

The program uses:

- `open`
- `read`
- `write`
- `close`

That makes it a systems-programming exercise focused on file descriptors, flags, and buffered copying.

## File

- `proj02.cpp`
