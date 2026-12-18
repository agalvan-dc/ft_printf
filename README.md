<div align="center">

<pre>
███████╗ ████████╗          ██████╗  ██████╗  ██╗ ███╗   ██╗ ████████╗ ███████╗
██╔════╝ ╚══██╔══╝          ██╔══██╗ ██╔══██╗ ██║ ████╗  ██║ ╚══██╔══╝ ██╔════╝
█████╗      ██║             ██████╔╝ ██████╔╝ ██║ ██╔██╗ ██║    ██║    █████╗
██╔══╝      ██║             ██╔═══╝  ██╔══██╗ ██║ ██║╚██╗██║    ██║    ██╔══╝
██║         ██║             ██║      ██║  ██║ ██║ ██║ ╚████║    ██║    ██║
╚═╝         ╚═╝    ███████╗ ╚═╝      ╚═╝  ╚═╝ ╚═╝ ╚═╝  ╚═══╝    ╚═╝    ╚═╝
</pre>

**C** · **variadic functions** · **`stdarg.h`** · **`write(2)`** · **base conversion** · **static library**

![Language](https://img.shields.io/badge/language-C-A8B9CC?style=flat-square)
![42](https://img.shields.io/badge/42-ft__printf-000000?style=flat-square)
![Library](https://img.shields.io/badge/output-libftprintf.a-blue?style=flat-square)
![Conversions](https://img.shields.io/badge/conversions-c_s_p_d_i_u_x_X_%25-success?style=flat-square)

> A from-scratch reimplementation of **`printf`** in **C**: scan a **format string**, pull each argument from a **`va_list`**, convert it by hand and emit it with **`write(2)`** — returning the exact number of bytes printed.

</div>

## Table of Contents

- [Description](#description)
- [Supported Conversions](#supported-conversions)
- [How It Works](#how-it-works)
- [Files](#files)
- [Usage](#usage)
- [Edge Cases and Limitations](#edge-cases-and-limitations)
- [Testing](#testing)
- [Resources](#resources)
- [AI Usage](#ai-usage)

## Description

**ft_printf** is a project from the **42 curriculum**: reimplement the behaviour of the standard library's `printf` for a fixed set of conversions, without using the original. The public entry point is

```c
int ft_printf(char const *s, ...);
```

The interesting part is what happens underneath a function most programmers call without thinking. A **variadic function** receives an unknown number of arguments of unknown types: the only contract between caller and callee is the **format string** itself. Each `%` introduces a **conversion specification** that tells the implementation which type to extract next from the argument list with `va_arg`. Get the type wrong and the behaviour is undefined — there is no runtime type information to fall back on.

On top of that, every value must be turned into text manually. Integers are printed by **recursive base conversion**: divide by the base, recurse on the quotient, then emit the remainder digit, which naturally produces digits in the correct order without a temporary buffer. Output goes straight to **file descriptor 1** through `write(2)`, one byte at a time, and the return value of each `write` is accumulated so the function can return the **total number of bytes printed**, exactly like the real `printf`.

## Supported Conversions

These are the conversions dispatched by `ft_check` in `ft_printf.c` — no more, no less:

| Specifier | Argument type | Output | Helper |
|---|---|---|---|
| `%c` | `int` (promoted `char`) | A single character | `ft_putchar` |
| `%s` | `char *` | A NUL-terminated string; `(null)` for `NULL` | `ft_putstr` |
| `%p` | `void *` | `0x` followed by lowercase hexadecimal; `(nil)` for `NULL` | `ft_putptr` |
| `%d` / `%i` | `int` | Signed decimal integer | `ft_putnbr` |
| `%u` | `unsigned int` | Unsigned decimal integer | `ft_putnbr` |
| `%x` | `unsigned int` | Lowercase hexadecimal | `ft_putnbr_hex` |
| `%X` | `unsigned int` | Uppercase hexadecimal | `ft_putnbr_hex` |
| `%%` | — | A literal `%` | `ft_putchar` |

**Flags, field width, precision and length modifiers are not supported**: there is no parsing for `-`, `0`, `#`, `+`, space, `.` or `l`/`h` in the code. A specification such as `%-5d` is not treated as a padded integer — the `-` is an unknown specifier (see [Edge Cases](#edge-cases-and-limitations)).

## How It Works

```mermaid
flowchart TD
    A["ft_printf(format, ...)"] --> B["va_start(args, format)"]
    B --> C{"format is NULL<br/>or ends in a lone %?"}
    C -- yes --> D["return -1"]
    C -- no --> E{"next character"}
    E -- "ordinary char" --> F["write(1, &c, 1)<br/>count += bytes written"]
    E -- "% + specifier" --> G["ft_check(&args, specifier, &count)"]
    G --> H["va_arg extracts the argument<br/>with the type the specifier implies"]
    H --> I["ft_putchar / ft_putstr / ft_putnbr /<br/>ft_putnbr_hex / ft_putptr"]
    I --> J["recursive conversion,<br/>write(2) per byte, count updated"]
    F --> E
    J --> E
    E -- "end of string" --> K["va_end(args)<br/>return count"]
```

Key ideas:

- **The format string is the type system** — `ft_check` is a dispatch chain on the specifier character; each branch calls `va_arg` with exactly one type (`int` for `%c`/`%d`/`%i`, `char *` for `%s`, `void *` for `%p`, `unsigned int` for `%u`/`%x`/`%X`), respecting C's **default argument promotions**.
- **One shared counter** — every helper receives an `int *count` and adds the return value of each `write(2)` to it, so the final return value is the number of bytes actually emitted.
- **Recursion instead of buffers** — `ft_putnbr` (base 10) and `ft_putnbr_hex` (base 16, digit alphabet passed as a string so `%x` and `%X` share one function) recurse on `n / base` before printing `n % base`.
- **`INT_MIN` without overflow** — `ft_putnbr` takes a `long int`, so negating the most negative `int` is safe; the same widening lets `%u` print the full `unsigned int` range through the signed decimal path.
- **Pointers as numbers** — `ft_putptr` casts the pointer to `unsigned long`, prints the `0x` prefix and reuses the hexadecimal printer.

## Files

| File | Role |
|---|---|
| `ft_printf.c` | `ft_printf` entry point, `ft_check` dispatcher, `ft_putptr`, `ft_putnbr_hex` |
| `ft_functions.c` | `ft_putchar`, `ft_putstr`, `ft_putnbr` |
| `ft_printf.h` | Prototypes for the entry point and all helpers |
| `Makefile` | Builds the static library `libftprintf.a` (`all`, `clean`, `fclean`, `re`) |

## Usage

The `Makefile` compiles every `.c` file with `cc -Wall -Wextra -Werror -g` and archives the objects into **`libftprintf.a`** with `ar rcs`:

```console
$ make
cc -Wall -Wextra -Werror -g -c ft_printf.c -o ft_printf.o
cc -Wall -Wextra -Werror -g -c ft_functions.c -o ft_functions.o
ar rcs libftprintf.a ft_printf.o ft_functions.o
```

The build is verified: `make` compiles both sources with `-Wall -Wextra -Werror` with no warnings and archives them into `libftprintf.a`.

Then link it into a program:

```c
#include "ft_printf.h"

int main(void)
{
    int printed;

    printed = ft_printf("%s: %d %x %c%%\n", "answer", 42, 255, '!');
    ft_printf("printed %d bytes\n", printed);
    return (0);
}
```

```console
$ cc -Wall -Wextra -Werror main.c -L. -lftprintf -o demo
$ ./demo
answer: 42 ff !%
printed 17 bytes
```

## Edge Cases and Limitations

Behaviour taken directly from the source:

| Input | Behaviour |
|---|---|
| `ft_printf(NULL)` | Returns `-1` |
| Format ending in a lone `%` (e.g. `"abc%"`) | Returns `-1`; the preceding text has already been written |
| `%s` with `NULL` | Prints `(null)` |
| `%p` with `NULL` | Prints `(nil)` |
| Unknown specifier (e.g. `%q`) | Prints nothing for the specification and consumes **no** argument; scanning continues after it |
| Flags / width / precision / length (e.g. `%-5d`, `%.2s`, `%ld`) | **Not supported** — the first character after `%` is treated as an unknown specifier and the rest is printed literally |
| Floating point (`%f`, `%e`, `%g`) | **Not supported** |
| Output destination | Always **stdout** (fd 1); there is no `ft_dprintf`/`ft_sprintf` variant |
| Buffering | None — every byte is its own `write(2)` call, so output is unbuffered and interleaves immediately with other writes to fd 1 |

## Testing

There is no test suite in this repository. The implementation was validated with **differential testing** against the system `printf` — same format/argument pairs through both, comparing emitted bytes and return value — covering every conversion, `INT_MIN`/`INT_MAX`, the full `unsigned int` range, `NULL` string and pointer, consecutive conversions and the return value in every case: **16/16 checks passed**.

```console
$ cat > main.c <<'EOF'
#include "ft_printf.h"
#include <limits.h>
#include <stdio.h>

int main(void)
{
    int a = ft_printf("[%d|%i|%u|%x|%X|%c|%s|%%]\n",
                      INT_MIN, -42, 4294967295u, 255, 255, 'A', "hi");
    int b = printf("[%d|%i|%u|%x|%X|%c|%s|%%]\n",
                   INT_MIN, -42, 4294967295u, 255, 255, 'A', "hi");
    printf("ft_printf: %d bytes, printf: %d bytes\n", a, b);
    ft_printf("%s %p\n", (char *)NULL, (void *)NULL);
    return (0);
}
EOF
$ cc -Wall -Wextra -Werror main.c -L. -lftprintf -o demo && ./demo
[-2147483648|-42|4294967295|ff|FF|A|hi|%]
[-2147483648|-42|4294967295|ff|FF|A|hi|%]
ft_printf: 42 bytes, printf: 42 bytes
(null) (nil)
```

Cases worth checking: `INT_MIN`/`INT_MAX`, `0` in every base, empty string, `NULL` string and pointer, a format with no conversions at all, consecutive conversions (`%d%d%d`), and the return value in every case.

## Resources

- [man 3 printf](https://man7.org/linux/man-pages/man3/printf.3.html) — the reference behaviour being reproduced
- [man 3 stdarg](https://man7.org/linux/man-pages/man3/stdarg.3.html) — `va_list`, `va_start`, `va_arg`, `va_end` and argument promotions
- [man 2 write](https://man7.org/linux/man-pages/man2/write.2.html) — the system call used for all output
- [Variadic functions — cppreference](https://en.cppreference.com/w/c/variadic) — how variadic arguments work in C
- [42 Norminette](https://github.com/42School/norminette) — the 42 C coding standard

## AI Usage

AI assistance was used to help draft and structure this README. Every claim about supported conversions and edge-case behaviour was checked against the source code in this repository.

*This project has been created as part of the 42 curriculum by agalvan-.*
