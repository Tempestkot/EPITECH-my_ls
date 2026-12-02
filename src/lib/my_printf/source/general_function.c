/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** A function that repet a small part of printf
*/
#include "../include/str_function.h"
#include <unistd.h>

int my_putchar(char c)
{
    if (write(1, &c, 1) != 1)
        return (-1);
    return (1);
}

int my_strlen(char const *str)
{
    int count = 0;

    while (str[count] != '\0')
        count++;
    return (count);
}

void put_nbr(int n)
{
    int count = 0;

    if (n >= 10)
        put_nbr(n / 10);
    my_putchar((n % 10) + '0');
    count++;
}

int print_int_min(void)
{
    return (my_putstr("-2147483648"));
}
