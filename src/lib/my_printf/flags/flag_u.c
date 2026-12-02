/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** The function for the flag u.
*/
#include "../include/str_function.h"
#include "../include/nbr_funcion.h"

int my_put_uns_nbr(unsigned int nb)
{
    int count = 0;
    int result;

    if (nb >= 10) {
        result = my_put_uns_nbr(nb / 10);
        if (result == 84)
            return (84);
        count += result;
    }
    if (my_putchar(nb % 10 + '0') == -1)
        return (84);
    return (count + 1);
}
