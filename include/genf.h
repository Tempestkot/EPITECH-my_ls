/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** The .h for the general function
*/

#ifndef GEN_H
    #define GEN_H

    #include "struct.h"

int my_printf(const char *format, ...);
int my_strcmp(char const *s1, char const *s2);
char *my_strcpy(char *dest, char const *src);
char *my_strcat(char *dest, char const *src);
int my_strlen(char const *str);

#endif
