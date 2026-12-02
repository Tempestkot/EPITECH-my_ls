/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** A function that repet a small part of printf
*/
#ifndef WRAP_H
    #define WRAP_H

    #include <stdarg.h>

int wrap_uns(va_list *args);
int wrap_oct(va_list *args);
int wrap_hex(va_list *args);
int wrap_float(va_list *args);
int wrap_float_upr(va_list *args);
int wrap_sct(va_list *args);
int wrap_sct_upr(va_list *args);
int wrap_shr(va_list *args);
int wrap_shr_upr(va_list *args);
int wrap_hexf(va_list *args);
int wrap_ptr(va_list *args);
int wrap_n(va_list *args);
int wrap_hexf_upr(va_list *args);
int wrap_hex_upr(va_list *args);

#endif
