*This project has been created as part of the 42 curriculum by freeman.*

# ft_printf

## Description

`ft_printf` is a recreation of the standard C library `printf()` function.
The goal of the project is to discover and use variadic functions
(`va_start`, `va_arg`, `va_end`) in C, and to build a small, well-structured
library that formats and prints text exactly like the original `printf()`.

The function scans a format string, copies ordinary characters to standard
output as they are, and replaces each conversion specifier (`%c`, `%s`,
`%d`, …) with the textual representation of the matching argument.
It returns the number of characters printed. No output buffering is
implemented, in line with the subject: every character is written with
`write(2)` as soon as it is produced.

## Supported conversions

| Conversion | Description |
|---|---|
| `%c` | Prints a single character |
| `%s` | Prints a string |
| `%p` | Prints a `void *` pointer in hexadecimal format, prefixed with `0x` |
| `%d` | Prints a decimal (base 10) number |
| `%i` | Prints an integer in base 10 |
| `%u` | Prints an unsigned decimal (base 10) number |
| `%x` | Prints a number in hexadecimal (base 16) lowercase format |
| `%X` | Prints a number in hexadecimal (base 16) uppercase format |
| `%%` | Prints a percent sign |

Edge cases follow the behaviour of the original `printf()`:

- `%s` with a `NULL` pointer prints `(null)`.
- `%p` with a `NULL` pointer prints `0x0`.
- `%c` with `'\0'` writes a NUL byte and counts it as one character.
- Negative values given to `%x`/`%X`/`%u` are reinterpreted as unsigned,
  so `-1` prints `ffffffff` with `%x`.
- An unknown conversion such as `%q` is printed literally (`%q`) and
  consumes no argument.

## Instructions

### Compilation

Prerequisites: a C compiler (`cc`), `make`, and `ar` — all part of a
standard Unix development environment. No external library is required.

Build the library at the root of the repository with:

```sh
make
```

This compiles every source file in `src/` with
`cc -Wall -Wextra -Werror` and archives the resulting objects into
`libftprintf.a` using `ar rcs`.

Makefile rules:

| Rule | Description |
|---|---|
| `make` / `make all` | Build `libftprintf.a` |
| `make clean` | Remove the object files (`src/*.o`) |
| `make fclean` | Remove the object files, the library, and the test binary |
| `make re` | Rebuild everything from scratch (`fclean` then `all`) |
| `make test` | Build the library and the test program, then run the tests |

Running `make` a second time does nothing when nothing has changed
(no unnecessary relinking).

### Usage

Include `ft_printf.h` in your program and link against the library:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Hello, %s! Number: %d, hex: %x\n", "world", 42, 42);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o program
./program
# Hello, world! Number: 42, hex: 2a
```

Linking with the archive path directly
(`cc main.c libftprintf.a -o program`) works as well.

### Testing

```sh
make test
```

This builds `tests/test_ft_printf.c` against `libftprintf.a` and runs it.
The test program captures the output of `ft_printf` through a pipe and
compares both the produced text and the returned character count against
the expected result — 31 cases covering every conversion, boundary values
such as `INT_MIN`, `INT_MAX` and `UINT_MAX`, `NULL` arguments, and mixed
formats. It prints one `PASS`/`FAIL` line per case, a final summary, and
exits with a non-zero status if any case fails.

## Project structure

```text
.
├── Makefile              # builds libftprintf.a, plus clean/fclean/re/test
├── README.md
├── ft_printf.h           # prototypes of ft_printf and its helpers
├── main.c                # small example program (not part of the library)
├── src/
│   ├── ft_printf.c       # format-string scan, dispatch, character count
│   ├── put_arg.c         # selects a helper per conversion, reads the argument
│   ├── ft_putcharfd.c    # writes one character to a file descriptor
│   ├── ft_putstrfd.c     # writes a string to a file descriptor
│   ├── ft_putnbrfd.c     # writes a signed decimal number
│   ├── put_dec.c         # %d / %i helper
│   ├── put_unsgn_dec.c   # %u helper
│   ├── put_lowhex.c      # %x helper
│   ├── put_uphex.c       # %X helper
│   └── put_addrs.c       # %p helper
└── tests/
    ├── test_ft_printf.c  # main() of the test program
    ├── test_helpers.c    # output capture and PASS/FAIL reporting
    ├── test_helpers.h    # shared test declarations
    ├── test_cases1.c     # %c, %s, %d, %i, %u cases
    └── test_cases2.c     # %x, %X, %%, %p and mixed cases
```

Each function declared in `ft_printf.h` lives in its own file in `src/`,
which keeps every conversion independent and easy to extend: supporting a
new conversion means adding one helper file and one branch in `put_arg.c`.

## Algorithm and data structures

### Overall flow

`ft_printf` walks the format string once, from left to right, keeping an
index `i` and a running total of printed characters:

1. An ordinary character is written immediately with `ft_putcharfd`
   (a single `write(2)` call) and added to the total.
2. On `%`, the next character decides what happens:
   - `%%` prints a single `%` and consumes no argument;
   - a trailing `%` at the end of the string prints `%`;
   - any other character is handed to `put_arg`, which consumes exactly
     one variadic argument and prints its representation;
   - an unknown conversion prints `%` followed by the character and
     consumes no argument.
3. `va_end` is called before returning the total.

`put_arg` receives a `va_list *` rather than a `va_list`. On some
platforms a `va_list` is passed by value, so a helper taking it by value
would advance only its own copy and every conversion would re-read the
first argument. Passing a pointer makes the advancement visible to the
caller on every platform, which is what allows several conversions in a
single format string to consume successive arguments correctly.

Inside `put_arg`, each conversion extracts its argument with the type
promoted by the default argument promotions, matching how the caller
passed it: `int` for `%c`, `%d` and `%i`; `unsigned int` for `%u`, `%x`
and `%X`; `char *` for `%s`; `void *` for `%p`. Getting this right is
essential — reading an argument with the wrong type is undefined
behaviour and produces garbage on most platforms.

### Number formatting

All numeric helpers share the same idea: repeatedly divide by the base
(10 or 16) to peel off the least significant digit, then emit the digits
in reverse order. Two variants are used:

- **Recursion** (`ft_putnbrfd`, `put_lowhex`, `put_uphex`): the helper
  first recurses on `n / base`, then prints the digit `n % base`. The
  recursion unwinds from the most significant digit, so no temporary
  buffer is needed. Depth is bounded by the number of digits — at most
  10 for a 32-bit decimal, 8 for a 32-bit hexadecimal — so stack usage
  stays tiny and predictable.
- **A small stack buffer** (`put_unsgn_dec`, `put_addrs`): digits are
  generated least-significant first into a fixed 32-byte array on the
  stack, then printed backwards. A 64-bit value needs at most 20 decimal
  digits or 16 hexadecimal digits, so 32 bytes is always enough. This
  variant suits `%p`, where recursing through the public helper would
  repeat the `0x` prefix, and `%u`, where the value arrives through the
  `double` parameter declared in the header.

Signed values are converted through their magnitude as an
`unsigned long`, computed as `-(nb + 1) + 1` for negative inputs. This
handles the most negative value (`INT_MIN`, `LONG_MIN`) correctly,
where a plain `-nb` would overflow a signed type.

Hexadecimal digits are mapped with `'0' + digit` below 10 and
`'a' + digit - 10` (or `'A' + digit - 10` for `%X`) above it. The value
is first cast to `unsigned int`, mirroring `printf`: a negative `int`
argument therefore wraps to its two's-complement representation, e.g.
`-1` prints `ffffffff` with `%x` and `FFFFFFFF` with `%X`.

Pointers are cast to `uintptr_t` and printed in lowercase hexadecimal
after a `0x` prefix; a `NULL` pointer prints `0x0`, matching `printf`
on this platform.

### Data structures and cost

No heap allocation and no custom data structure are needed: the state is
a format index, a `va_list`, a character counter, and — for two helpers —
a fixed-size stack buffer. Output is produced in a single left-to-right
pass, so the running time is linear in the size of the output, and the
extra memory is constant (plus the bounded recursion depth described
above). Every helper returns the number of characters it printed, and
`ft_printf` simply sums those counts, which keeps each helper
self-contained and testable in isolation.

## Resources

- `man 3 printf` — the original function being recreated: conversions,
  return value, and edge-case behaviour.
- `man 3 stdarg` — `va_start`, `va_arg`, `va_copy` and `va_end`, the
  variadic-argument macros this project is built around.
- `man 2 write` — the system call used to emit every character.
- cppreference: [`std::printf`](https://en.cppreference.com/w/cpp/io/c/fprintf)
  and [`<cstdarg>`](https://en.cppreference.com/w/cpp/header/cstdarg) —
  concise references for the format function and the variadic macros.
- Brian W. Kernighan and Dennis M. Ritchie, *The C Programming
  Language*, chapter 7 (Input and Output) — variadic functions and a
  hand-written `printf` are presented there.
- The GNU C Library manual, “Variadic Functions” — background on
  `va_list` passing rules across platforms.
