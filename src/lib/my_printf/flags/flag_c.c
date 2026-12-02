/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** The function of the flag c
*/
#include <stdarg.h>
#include "../include/str_function.h"

int print_char(va_list *args)
{
    my_putchar((char)va_arg(*args, int));
    return 1;
}
