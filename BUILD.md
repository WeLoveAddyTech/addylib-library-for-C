# BUILD.md - Building addylib

This guide explains how to build, test and use **addylib** on **Windows with MSYS2 (UCRT64) and gcc**, and briefly on Linux and macOS.

## Contents

1. [Requirements](#requirements)
2. [Windows: MSYS2 UCRT64 step by step](#windows-msys2-ucrt64-step-by-step)
3. [Make targets](#make-targets)
4. [Expected output](#expected-output)
5. [Using the library in your own project](#using-the-library-in-your-own-project)
6. [Building without make](#building-without-make)
7. [Customizing the build](#customizing-the-build)
8. [Linux and macOS](#linux-and-macos)
9. [Troubleshooting](#troubleshooting)

---

## Requirements

| Tool | Notes |
|------|-------|
| gcc (C11 capable) | Tested with the MSYS2 UCRT64 toolchain; clang also works |
| GNU make | `make` or `mingw32-make` |
| `ar` | Included with the gcc toolchain |
| unzip (optional) | To extract `addylib.zip` from the shell |

No external libraries are needed.

## Windows: MSYS2 UCRT64 step by step

1. **Install MSYS2.** Download the installer from <https://www.msys2.org> and install it (default path `C:\msys64`).

2. **Open the correct shell.** From the Start menu launch **"MSYS2 UCRT64"**. Do not use "MSYS", "MINGW32" or "CLANG64". The prompt should show `UCRT64`.

3. **Update the system.**
   ```
   pacman -Syu
   ```
   If MSYS2 asks you to close the terminal, close it, reopen **MSYS2 UCRT64** and run:
   ```
   pacman -Su
   ```

4. **Install the toolchain and tools.**
   ```
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make make unzip
   ```
   Confirm with `Y` when asked.

5. **Verify the installation.**
   ```
   gcc --version
   make --version
   ```
   Both commands must print a version. If not, see [Troubleshooting](#troubleshooting).

6. **Extract the archive.** Windows drives are available under `/c`, `/d`, ... For example, if the zip is in `C:\Users\You\Downloads`:
   ```
   cd /c/Users/You/Downloads
   unzip addylib.zip
   cd addylib
   ```

7. **Build the library and the examples.**
   ```
   make
   ```
   This creates, inside `BUILD/`:
   - `addylib.o` - the compiled object
   - `libaddylib.a` - the static library
   - `hello.exe`, `files.exe` - the example programs

8. **Run the test suite.**
   ```
   make test
   ```
   The last line must read `N/N test ok` (all tests passed). The command fails with a non-zero exit status if any test fails.

9. **Run the examples** (always from the project root, because the examples use relative paths such as `BUILD/demo.txt`):
   ```
   ./BUILD/hello.exe
   ./BUILD/files.exe
   ```

10. **Clean up** (optional):
    ```
    make clean
    ```

## Make targets

| Command | Description |
|---------|-------------|
| `make` / `make all` | Builds `BUILD/libaddylib.a` and every example in `EXAMPLES/` |
| `make examples` | Builds only the examples (and the library they need) |
| `make test` | Builds `TESTS/test_main.c` and runs it |
| `make clean` | Deletes objects, the library, executables and temporary files from `BUILD/` |

Any new `.c` file you drop into `EXAMPLES/` is picked up automatically and built into `BUILD/<name>.exe` (on Windows) or `BUILD/<name>` (Linux/macOS).

## Expected output

`make test`:
```
./BUILD/test_main.exe
1034/1034 test ok
```

`./BUILD/hello.exe` (the log line goes to stderr, so its timestamp varies):
```
[Ciao, mondo!]
Ciao, Addy!
3 parti: mele | pere | kiwi
1 4 9 16 25
  uno -> 1
  due -> 2
dado: 4
```

`./BUILD/files.exe`:
```
1: riga uno
2: riga due
3: riga tre
4: riga quattro
trascorsi ~50 ms
```

(The map order in `hello` is unspecified and may differ.)

## Using the library in your own project

Assume addylib lives in `C:\dev\addylib` (`/c/dev/addylib` in MSYS2) and your program is `main.c` containing `#include "addylib.h"`.

**Link against the static library**
```
gcc -std=c11 -Wall -Wextra -I/c/dev/addylib/INCLUDE main.c /c/dev/addylib/BUILD/libaddylib.a -o main.exe
```

**Or compile the source together with your code** (no need to run `make` first)
```
gcc -std=c11 -Wall -Wextra -I/c/dev/addylib/INCLUDE main.c /c/dev/addylib/SRC/addylib.c -o main.exe
```

Put the library after your own source files on the command line, otherwise the linker may report `undefined reference to 'ady_...'`.

**In your own Makefile**
```make
ADDY = /c/dev/addylib
CFLAGS = -std=c11 -Wall -Wextra -I$(ADDY)/INCLUDE
main.exe: main.c $(ADDY)/BUILD/libaddylib.a
	gcc $(CFLAGS) main.c $(ADDY)/BUILD/libaddylib.a -o $@
```

## Building without make

If you prefer not to use make, run these commands from the project root:
```
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -IINCLUDE -c SRC/addylib.c -o BUILD/addylib.o
ar rcs BUILD/libaddylib.a BUILD/addylib.o
gcc -std=c11 -O2 -IINCLUDE EXAMPLES/hello.c BUILD/libaddylib.a -o BUILD/hello.exe
gcc -std=c11 -O2 -IINCLUDE TESTS/test_main.c BUILD/libaddylib.a -o BUILD/test_main.exe
./BUILD/test_main.exe
```

## Customizing the build

Override variables on the command line:

| Goal | Command |
|------|---------|
| Use another compiler | `make CC=clang` |
| Debug build | `make CFLAGS="-std=c11 -g -O0 -Wall -Wextra -IINCLUDE"` |
| Optimized build | `make CFLAGS="-std=c11 -O3 -Wall -Wextra -IINCLUDE"` |
| Sanitizers (Linux/macOS) | `make clean && make test CFLAGS="-std=c11 -g -fsanitize=address,undefined -IINCLUDE"` |

Note: when you override `CFLAGS`, keep `-IINCLUDE`, otherwise `addylib.h` will not be found.

If `make` is not available under that name in your shell, use `mingw32-make` (installed by `mingw-w64-ucrt-x86_64-make`) with the same arguments.

## Linux and macOS

Install gcc (or clang) and make with your package manager (for example `sudo apt install build-essential` on Debian/Ubuntu, or `xcode-select --install` on macOS), then:
```
make
make test
./BUILD/hello
```

## Troubleshooting

| Problem | Solution |
|---------|----------|
| `gcc: command not found` | You are in the wrong shell. Close it and open **MSYS2 UCRT64**; if it persists, repeat step 4 |
| `make: command not found` | Run `pacman -S make`, or use `mingw32-make` |
| `fatal error: addylib.h: No such file or directory` | Add `-I<path>/INCLUDE` to the compile command (or keep `-IINCLUDE` when overriding `CFLAGS`) |
| `undefined reference to 'ady_...'` | Add `BUILD/libaddylib.a` or `SRC/addylib.c` to the link command, after your sources |
| `No rule to make target ...` | Run `make` from the project root (the folder containing the `Makefile`) |
| `cannot open BUILD/demo.txt` or similar | Run the examples from the project root; `BUILD/` must exist |
| `unzip: command not found` | `pacman -S unzip`, or extract with Windows Explorer |
| Weird characters in console output | Use the UCRT64 terminal (UTF-8 aware) instead of the legacy Windows console |
| pacman errors about keys or mirrors | Run `pacman -Syu` again; if it still fails, see <https://www.msys2.org/docs/updating/> |
| Antivirus quarantines `.exe` files | Add the project folder to the exclusion list; the executables are built locally from the included sources |

If something still fails, run `make clean && make` and read the first error message: it usually points to the missing tool or path.
