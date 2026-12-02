/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** The function for the flag d and i.
*/
#include "../include/str_function.h"
#include <limits.h>

int my_put_nbr(int nb)
{
    int count = 0;
    int result;

    if (nb == INT_MIN)
        return (print_int_min());
    if (nb < 0) {
        if (my_putchar('-') == -1)
            return (-1);
        count++;
        nb = -nb;
    }
    if (nb >= 10) {
        result = my_put_nbr(nb / 10);
        if (result < 0)
            return (-1);
        count += result;
    }
    if (my_putchar(nb % 10 + '0') == -1)
        return (-1);
    return (count + 1);
}
