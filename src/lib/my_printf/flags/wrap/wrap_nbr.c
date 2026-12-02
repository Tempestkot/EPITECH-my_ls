/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** The wrap for the printf
*/
#include "../../include/nbr_funcion.h"
#include <stdarg.h>

int wrap_uns(va_list *args)
{
    return my_put_uns_nbr(va_arg(*args, unsigned int));
}

int wrap_oct(va_list *args)
{
    return print_oct_nbr(va_arg(*args, unsigned int));
}

int wrap_hex(va_list *args)
{
    return print_conv_hex(va_arg(*args, unsigned int));
}

int wrap_hex_upr(va_list *args)
{
    return print_conv_hex_upr(va_arg(*args, unsigned int));
}

int wrap_float(va_list *args)
{
    return print_float(va_arg(*args, double));
}
