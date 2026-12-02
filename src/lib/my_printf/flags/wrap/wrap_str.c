/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** The wrap for the printf
*/
#include "../../include/nbr_funcion.h"
#include <stdarg.h>

int wrap_float_upr(va_list *args)
{
    return print_float_upr(va_arg(*args, double));
}

int wrap_sct(va_list *args)
{
    return print_double_sct_nbr(va_arg(*args, double));
}

int wrap_sct_upr(va_list *args)
{
    return print_double_sct_nbr_upr(va_arg(*args, double));
}

int wrap_n(va_list *args)
{
    (void)args;
    return print_current_char();
}
