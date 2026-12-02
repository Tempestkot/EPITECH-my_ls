/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** The function for the flag f.
*/
#include "../../include/str_function.h"
#include "../../include/nbr_funcion.h"

static int print_decimals(long dec)
{
    char digits[6];
    int i;
    int count;

    for (i = 5; i >= 0; i--) {
        digits[i] = dec % 10 + '0';
        dec /= 10;
    }
    for (i = 0; i < 6; i++){
        if (my_putchar(digits[i]) == -1)
            return (84);
        count++;
    }
    return (count);
}

int print_assist_f(int numb, int in, long dec)
{
    numb = my_put_nbr(in);
    if (numb == -1 || my_putchar('.') == -1)
        return (84);
    print_decimals(dec);
    return 0;
}

int print_float(double nb)
{
    int in;
    long dec;
    int ret = 0;
    int numb = 0;

    if (nb < 0) {
        if (my_putchar('-') == -1)
            return (84);
        nb = -nb;
    }
    in = (int)nb;
    dec = (long)((nb - in) * 1000000 + 0.5);
    if (dec >= 1000000) {
        in++;
        dec -= 1000000;
    }
    print_assist_f(numb, in, dec);
    return (numb + 7);
}
