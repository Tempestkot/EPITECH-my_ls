/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** The function for the flag x.
*/
#include "../../include/str_function.h"

int dop_zero(unsigned int nb)
{
    if (nb == 0) {
        my_putchar('0');
        return 1;
    }
    return 0;
}

int print_conv_hex(unsigned int nb)
{
    char base[] = "0123456789abcdef";
    char result[8];
    int i = 0;
    int count = 0;

    dop_zero(nb);
    while (nb > 0) {
        result[i] = base[nb % 16];
        nb = nb / 16;
        i++;
    }
    while (i > 0) {
        i--;
        count++;
        if (my_putchar(result[i]) == -1)
            return 84;
    }
    return count;
}
