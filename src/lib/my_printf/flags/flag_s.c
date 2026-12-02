/*
** EPITECH PROJECT, 2026
** Printf
** File description:
** The function for the flag s.
*/
#include "../include/str_function.h"
#include <stdio.h>

int my_putstr(const char *str)
{
    int i = 0;

    if (str == NULL) {
        return (84);
    }
    while (str[i] != '\0') {
        if (my_putchar(str[i]) == -1) {
            return (84);
        }
        i++;
    }
    return (i);
}
