# Secure Input & Validation Mini-Library (C)

A small C utility library to safely read and validate user input using `fgets` + `strtol`.
It focuses on input validation, range checks, and clear error codes.

## Features
- Safe integer parsing (`parse_int`) with overflow detection
- Range validation (`is_in_range_int`)
- Read integer from stdin with prompt + retry (`read_int`)
- Read non-empty string safely (`read_string`)

## Build (MSYS2 UCRT64)
Run the following commands in the **MSYS2 UCRT64** terminal.

```bash
make
./demo.exe
make test
