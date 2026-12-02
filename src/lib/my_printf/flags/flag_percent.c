/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** A function that repet a small part of printf
*/
#include <stdarg.h>
#include "../include/str_function.h"

int print_percent(va_list *args)
{
    (void)args;
    my_putchar('%');
    return 1;
}
