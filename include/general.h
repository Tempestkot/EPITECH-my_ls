/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** The .h for the general function
*/

#ifndef GENERAL_H
    #define GENERAL_H

    #include "struct.h"

char to_lower(char c);
int is_after(char *a, char *b);
int count_entries(char *path);
int list_dir(char *path, flags_t *flags);
int parse_flags(int argc, char **argv, flags_t *flags, char **path);

#endif
