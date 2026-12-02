/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** The function for the flag o
*/
#include "../include/str_function.h"

int print_oct_nbr(unsigned int n)
{
    char octal[12];
    int i = 0;
    int count = 0;

    if (n == 0)
        return (my_putchar('0'));
    while (n != 0) {
        octal[i] = (n % 8) + '0';
        n /= 8;
        i++;
    }
    for (int j = i - 1; j >= 0; j--) {
        if (my_putchar(octal[j]) == -1)
            return (-1);
        count++;
    }
    return (count);
}
