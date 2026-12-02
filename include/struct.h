/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** The .h for the structure
*/

#ifndef STRUCT_H
    #define STRUCT_H

    #include <sys/types.h>
    #include <sys/stat.h>

typedef struct entry_s {
    char *name;
    char *path;
    struct stat st;
} entry_t;

typedef struct flags_s {
    int a;
    int d;
    int t;
    int R;
    int l;
} flags_t;

#endif
