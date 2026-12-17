*This project has been created as part of the 42 curriculum by obenboua.*

## Description

A mandatory-only implementation of printf in C. It supports c, s, p, d, i,
u, x, X and the literal percent sign. It returns the number of printed
characters during successful output. It does not use Libft.

## Instructions

Run `make` to create `libftprintf.a`.
Include `ft_printf.h` in a test program and link the library with
`cc -Wall -Wextra -Werror main.c libftprintf.a -o test`.

Run `make clean` to remove object files, `make fclean` to remove the archive
and object files, or `make re` to rebuild.

## Algorithm and data structures

A loop scans the format string, one character at a time. A va_list tracks
variadic arguments, and a conversion dispatcher routes each specifier to
the correct output logic. The argument list is passed by pointer to avoid
copying its state. Decimal and hexadecimal output use recursion: division
extracts higher digits, then the remainder selects the current digit
from its base. Negative integers use unsigned arithmetic to obtain a
magnitude without signed overflow at INT_MIN. Strings are counted by
scanning for their terminating zero. Each conversion returns a character
count; the format loop accumulates the counts.

## Resources

- `man 3 printf`
- `man 3 stdarg`
- `man 2 write`
- The ft_printf subject, version 12.1.

