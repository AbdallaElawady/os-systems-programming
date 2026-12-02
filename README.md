# Operating Systems & Systems Programming in C

A collection of systems-programming projects written in C. They go from user-space tools, to a memory allocator, to changes inside a real kernel.

| Project | What it is | Folder |
|---|---|---|
| **Memory allocator** | `malloc`/`free` replacement with best-fit placement, splitting, and coalescing | [`malloc/`](./malloc) |
| **Unix shell (`wish`)** | Interactive and batch shell with redirection and parallel commands | [`processes-shell/`](./processes-shell) |
| **xv6 kernel changes** | Lottery scheduler and new system calls in the xv6 kernel | [`xv6-public/`](./xv6-public) |
| **File utilities** | `wcat`, `wgrep`, `wzip`, `wunzip` | [`utilities/`](./utilities) |

---

## 1. Memory Allocator (`malloc/`)

A dynamic memory allocator with a `malloc`/`free` style interface (`myalloc`, `myfree`, plus `mycalloc`).

**Design**
- Every block starts with a header (`size`, `is_free`, `next`) and ends with a **boundary tag** that repeats the size.
- The boundary tag lets `myfree` find the neighbouring block on its left in constant time, so adjacent free blocks are **coalesced** immediately to limit fragmentation.
- **Best-fit placement:** the free list is searched for the smallest block that satisfies the request.
- **Block splitting:** a large free block is split when the remainder is big enough to be a block of its own.
- **Alignment:** payloads are aligned to `max_align_t`.
- **`heap_check()`** is a consistency checker that asserts the heap invariants (alignment, minimum size, matching header and boundary tag, contiguous blocks). The tests call it after operations.

**Build and run the tests**
```bash
cd malloc
gcc -Wall -Wextra -g -o myalloc_test main.c mymalloc.c heap_check.c
./myalloc_test
```

**Limitations:** no `realloc`.

---

## 2. Unix Shell (`processes-shell/`)

`wish` is a command-line interpreter. It creates a child process for each command with `fork` and `execv`, then waits for it.

**Features**
- Interactive mode (`wish> ` prompt) and batch mode (`./wish commands.txt`).
- Built-in commands: `cd`, `path`, `exit`.
- Output redirection: `ls -la > out.txt`
- Parallel commands: `cmd1 & cmd2 & cmd3` (all start, then the shell waits for all of them).
- A configurable search path for executables.

**Build and run**
```bash
cd processes-shell
make
./wish
```
```
wish> path /bin /usr/bin
wish> ls -la > out.txt
wish> echo one & echo two & echo three
wish> exit
```

---

## 3. xv6 Kernel Changes (`xv6-public/`)

[xv6](https://github.com/mit-pdos/xv6-public) is MIT's teaching port of Unix v6. This folder is a copy of it with my changes, which are listed below. Everything else is the original MIT code, kept under its original [MIT license](./xv6-public/LICENSE).

### Lottery scheduler

xv6's round-robin scheduler is replaced by a **proportional-share lottery scheduler**:
- Each process has a number of **tickets**. A new process starts with 1, and a child inherits its parent's tickets.
- On every scheduling decision the kernel adds up the tickets of all runnable processes, draws a random number in that range, and runs the process whose ticket range contains it.
- Random numbers come from a small linear congruential generator in `random.c`.
- The timer interrupt counts the **ticks** each running process receives (`trap.c`).

**New system calls**

| System call | Purpose |
|---|---|
| `int settickets(int n)` | Set the caller's tickets (1 to 100000, otherwise returns -1) |
| `int getpinfo(struct pstat *)` | Fill a `pstat` with `inuse`, `pid`, `tickets`, and `ticks` for every process slot |
| `int trace(const char *path)` | Start counting how many times `path` is opened |
| `int count(void)` | Return the number of opens of the traced path |
| `int getreadcount(void)` | Return the number of `read` calls made so far |

### Benchmark: `testlottery`

`testlottery.c` forks three CPU-bound children with **10, 20, and 30 tickets**, lets them run for 500 ticks, and prints the ticks each received using `getpinfo`. With a correct lottery scheduler the tick counts should be roughly in the ratio 1 : 2 : 3.

```
PID     Tickets Ticks Accumulated
6       10      107
7       20      196
8       30      286
Benchmark Finished.
```

### What I changed

| File | Change |
|---|---|
| `proc.c`, `proc.h` | Ticket and tick fields, lottery `scheduler()`, `settickets`, `getpinfo` |
| `trap.c` | Per-process tick accounting on timer interrupts |
| `syscall.c`, `syscall.h`, `sysproc.c`, `sysfile.c`, `user.h`, `usys.S`, `defs.h` | Wiring for the five new system calls |
| `string.c` | Added `strcmp` for the kernel (used by `trace`) |
| `random.c`, `pstat.h`, `trace.h` | New files |
| `testlottery.c`, `hello.c` | New user programs |
| `Makefile` | Registers the new files and programs, and adds warning flags so the old xv6 code builds with a modern GCC |

### Build and run

Requires `qemu-system-i386` and a GCC that can build 32-bit code (`-m32`).
```bash
cd xv6-public
make qemu-nox
```
Then, inside xv6:
```
$ testlottery
```
Press `Ctrl-A` then `X` to leave QEMU.

---

## 4. File Utilities (`utilities/`)

Small Unix-style tools that practice file I/O, memory management, and error handling.

| Tool | Description |
|---|---|
| `wcat` | Print files to standard output |
| `wgrep` | Print the lines of a file that contain a search term |
| `wzip` | Run-length encode files (each run is a 4-byte count followed by the character) |
| `wunzip` | Decode `wzip` output |

```bash
cd utilities
gcc -Wall -Werror -o wcat wcat.c
gcc -Wall -Werror -o wgrep wgrep.c
gcc -Wall -Werror -o wzip wzip.c
gcc -Wall -Werror -o wunzip wunzip.c

./wzip a.txt b.txt > out.z
./wunzip out.z
```
