*This project has been created as part of the 42 curriculum by ncanchel.*

# ft_printf

## Description

**ft_printf** is a re-implementation of the standard C library function `printf`. The goal of the project is to understand how variadic functions work in C (`<stdarg.h>`) and to build a clean, extensible function that formats and prints data to the standard output.

The function has the following prototype:

```c
int ft_printf(const char *format, ...);
```

It returns the number of characters printed, like the original `printf`.

### Supported conversions

| Specifier | Description                                  |
|-----------|----------------------------------------------|
| `%c`      | Prints a single character                    |
| `%s`      | Prints a string                              |
| `%p`      | Prints a pointer address in hexadecimal      |
| `%d`      | Prints a signed decimal integer              |
| `%i`      | Prints a signed integer (base 10)            |
| `%u`      | Prints an unsigned decimal integer           |
| `%x`      | Prints an unsigned hexadecimal (lowercase)   |
| `%X`      | Prints an unsigned hexadecimal (uppercase)   |
| `%%`      | Prints a percent sign                        |

### Project structure

```
.
├── Makefile
├── ft_printf.h
├── ft_printf.c
└── ... (conversion helper files)
```

## Instructions

### Compilation

The project is compiled with `cc` and the flags `-Wall -Wextra -Werror`. Use the provided Makefile:

```bash
make        # builds libftprintf.a
make clean  # removes object files
make fclean # removes object files and libftprintf.a
make re     # rebuilds everything from scratch
```

### Usage

Include the header in your source file and link against the generated library:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s, you are %d years old!\n", "42", 42);
    return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

## Resources

- `man 1` — Executable programs or shell commands 
- `man 3` — Library calls (functions within program libraries) 

### Use of AI

AI was used to help generate the structure of this README. All code in this project was written and understood by the author.

