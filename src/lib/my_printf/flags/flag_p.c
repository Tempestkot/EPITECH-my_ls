/*
** EPITECH PROJECT, 2026
** emacs
** File description:
** print_pointer
*/

#include <stdarg.h>
#include <stdint.h>
#include "../include/str_function.h"

static int print_ptr_hex(uintptr_t nb)
{
    char *base = "0123456789abcdef";
    int count = 0;

    if (nb >= 16) {
        count = print_ptr_hex(nb / 16);
        if (count == -1)
            return 84;
    }
    if (my_putchar(base[nb % 16]) == -1)
        return 84;
    return count + 1;
}

int print_pointer(va_list *args)
{
    void *ptr = va_arg(*args, void *);
    uintptr_t nb = (uintptr_t)ptr;
    int count = my_putstr("0x");

    if (count == -1)
        return 84;
    count = print_ptr_hex(nb);
    if (count == -1)
        return 84;
    return count + 2;
}
