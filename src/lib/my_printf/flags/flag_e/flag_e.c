/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** The function for the flag d and i.
*/

#include <unistd.h>
#include "../../include/nbr_funcion.h"
#include "../../include/str_function.h"

static void normalize(double *nb, int *pwr)
{
    while (*nb >= 10.0) {
        *nb = *nb / 10.0;
        *pwr = *pwr + 1;
    }
    while (*nb < 1.0) {
        *nb = *nb * 10.0;
        *pwr = *pwr - 1;
    }
    if (*nb >= 9.9999995) {
        *nb = 1.0;
        *pwr = *pwr + 1;
    }
}

static void display_exp(int pwr)
{
    my_putchar('e');
    if (pwr < 0) {
        my_putchar('-');
        pwr = -pwr;
    } else
        my_putchar('+');
    if (pwr < 10)
        my_putchar('0');
    my_put_nbr(pwr);
}

int print_double_sct_nbr(double nb)
{
    int pwr = 0;

    if (nb < 0) {
        my_putchar('-');
        nb = -nb;
    }
    if (nb != 0)
        normalize(&nb, &pwr);
    print_float(nb);
    display_exp(pwr);
    return 0;
}
