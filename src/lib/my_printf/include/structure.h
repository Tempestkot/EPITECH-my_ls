/*
** EPITECH PROJECT, 2026
** My_mini_printf
** File description:
** A function that repet a small part of printf
*/
#ifndef STRUCT_H
    #define STRUCT_H

    #include <stdarg.h>

typedef struct flag {
    char spec;
    int (*func)(va_list *);
} flag_t;

#endif
