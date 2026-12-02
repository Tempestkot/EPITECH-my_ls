/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** A function that repet a small part of printf
*/

#ifndef STR_H
    #define STR_H

    #include <stdarg.h>

int my_putchar(char c);
int my_putstr(const char *str);
int my_strlen(char const *str);
void put_nbr(int n);
int print_int_min(void);
int print_char(va_list *args);
#endif
