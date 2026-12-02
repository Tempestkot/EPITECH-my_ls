/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** A function that repet a small part of printf
*/
#include "../../include/nbr_funcion.h"
#include <stdarg.h>

int wrap_shr(va_list *args)
{
    return print_shr_float(va_arg(*args, double));
}

int wrap_shr_upr(va_list *args)
{
    return print_shr_float_upr(va_arg(*args, double));
}

int wrap_hexf(va_list *args)
{
    return print_hex_float(va_arg(*args, double));
}

int wrap_hexf_upr(va_list *args)
{
    return print_hex_float_upr(va_arg(*args, double));
}

int wrap_ptr(va_list *args)
{
    (void)args;
    return print_pointer();
}
