/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** The function for the flag X.
*/
#include "../../include/str_function.h"

int dop_zero_upr(unsigned int nb)
{
    if (nb == 0) {
        my_putchar('0');
        return 1;
    }
    return 0;
}

int print_conv_hex_upr(unsigned int nb)
{
    char base[] = "0123456789ABCDEF";
    char result[8];
    int i = 0;
    int count = 0;

    dop_zero_upr(nb);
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
