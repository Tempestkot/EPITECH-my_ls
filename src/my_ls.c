/*
** EPITECH PROJECT, 2026
** My_ls
** File description:
** the heart of my_ls
*/

#include <stdlib.h>
#include <dirent.h>
#include <stdio.h>
#include "../include/struct.h"
#include "../include/names_func.h"
#include "../include/genf.h"

char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 'a';
    return c;
}

static int count_entries(char *path)
{
    DIR *dir = opendir(path);
    int n = 0;

    if (dir == NULL) {
        perror(path);
        return -1;
    }
    while (readdir(dir) != NULL)
        n++;
    closedir(dir);
    return n;
}

static int list_single(char *path, flags_t *flags)
{
    entry_t e;

    e.name = dup_str(path);
    e.path = dup_str(path);
    if (e.name == NULL || e.path == NULL || lstat(path, &e.st) == -1) {
        perror(path);
        free_entry(&e);
        return 84;
    }
    if (flags->l)
        print_entry_l(&e);
    else
        print_names(&e, 1, 1);
    free_entry(&e);
    return 0;
}

int chose(char *path, flags_t *flags, int n, entry_t *entries)
{
    if (entries == NULL && n > 0)
        return 84;
    n = fill_names(path, entries, n);
    if (n < 0) {
        free(entries);
        return 84;
    }
    return 0;
}

int list_dir(char *path, flags_t *flags)
{
    int n;
    entry_t *entries;

    if (flags->d == 1)
        return list_single(path, flags);
    n = count_entries(path);
    if (n < 0)
        return 84;
    entries = malloc(sizeof(entry_t) * n);
    if (chose(path, flags, n, entries)){
        return 84;
    }
    sort_names(entries, n, flags);
    if (flags->l)
        print_l(entries, n, flags->a);
    else
        print_names(entries, n, flags->a);
    free_names(entries, n);
    return 0;
}

static void switcher(char **argv, flags_t *flags, int i, int j)
{
    switch (argv[i][j]) {
        case 'a':
            flags->a = 1;
            break;
        case 'd':
            flags->d = 1;
            break;
        case 't':
            flags->t = 1;
            break;
        case 'R':
            flags->R = 1;
            break;
        case 'l':
            flags->l = 1;
            break;
        default:
            my_printf("invalid option -- '%c'\n", argv[i][j]);
    }
}

static int switch_flag(char **argv, flags_t *flags, int i)
{
    for (int j = 1; argv[i][j] != '\0'; j++) {
        switcher(argv, flags, i, j);
    }
    return 0;
}

static int opt(char **argv, flags_t *flags, char **path, int i)
{
    if (argv[i][0] == '-' && argv[i][1] != '\0') {
        if (switch_flag(argv, flags, i) == 84)
            return 84;
    } else
        *path = argv[i];
    return 0;
}

int parse_flags(int argc, char **argv, flags_t *flags, char **path)
{
    for (int i = 1; i < argc; i++) {
        if (opt(argv, flags, path, i) == 84) {
            return 84;
        }
    }
    return 0;
}
