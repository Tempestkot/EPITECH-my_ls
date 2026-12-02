/*
** EPITECH PROJECT, 2026
** emacs
** File description:
** hexa_float
*/

#include "../../include/nbr_funcion.h"
#include "../../include/str_function.h"

static int stocked_pwr_upr(double nb)
{
    int pwr = 0;

    if (nb < 1 && nb > 0) {
        while (nb < 1) {
            nb *= 2;
            pwr--;
        }
    }
    if (nb >= 2) {
        while (nb >= 2) {
            nb /= 2;
            pwr++;
        }
    }
    return pwr;
}

static double between_pwr_two_upr(double nb)
{
    if (nb < 1 && nb > 0) {
        while (nb < 1)
            nb *= 2;
    }
    if (nb >= 2) {
        while (nb >= 2)
            nb /= 2;
    }
    return nb;
}

static char get_hexa_char_upr(int nb)
{
    if (nb < 10)
        return '0' + nb;
    return 'A' + nb - 10;
}

static int conv_upr(double deci, char *temp)
{
    int inter = 0;
    int i = 0;

    deci -= 1;
    while (deci > 0 && i < 13) {
        deci *= 16;
        inter = (int)deci;
        temp[i + 1] = get_hexa_char_upr(inter);
        deci -= inter;
    }
    return i;
}

static int print_exponent_upr(int pwr)
{
    if (my_putchar('P') == -1 ||
        my_putchar(pwr < 0 ? '-' : '+') == -1)
        return 84;
    if (pwr < 0)
        pwr = -pwr;
    return my_put_nbr(pwr);
}

static int print_mantissa_upr(double nb)
{
    char temp[13];
    int count = conv_upr(nb, temp);
    int i = 0;
    int ret;

    if (my_putstr("0x1") < 0)
        return 84;
    if (count > 0 && my_putchar('.') == -1)
        return 84;
    while (i < count) {
        ret = my_putchar(temp[i + 1]);
        if (ret == -1)
            return 84;
    }
    return count + 3 + (count > 0);
}

int print_assist_upr(double nb, int ret, int len)
{
    if (nb == 0) {
        ret = my_putstr("0x0P+0");
        return ret < 0 ? -1 : len + ret;
    }
    return 0;
}

int print_hex_float_upr(double nb)
{
    int pwr;
    int len = 0;
    int ret = 0;

    if (nb < 0 && my_putchar('-') == -1)
        return 84;
    if (nb < 0) {
        nb = -nb;
        len = 1;
    }
    print_assist_upr(nb, ret, len);
    pwr = stocked_pwr_upr(nb);
    ret = print_mantissa_upr(between_pwr_two_upr(nb));
    if (ret < 0)
        return 84;
    len += ret;
    ret = print_exponent_upr(pwr);
    return ret < 0 ? -1 : len + ret + 2;
}
