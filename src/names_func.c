/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Name function
*/
#include <stdlib.h>
#include "../include/struct.h"
#include "../include/names_func.h"
#include "../include/genf.h"

void sort_names(entry_t *e, int n, flags_t *flags)
{
    int i = 0;
    int j;

    while (i < n - 1) {
        j = 0;
        while (j < n - 1 - i) {
            sort_name_log(e, j, flags);
            j++;
        }
        i++;
    }
}

void print_names(entry_t *entries, int n, int show_all)
{
    int printed = 0;

    for (int i = 0; i < n; i++) {
        if (!show_all && entries[i].name[0] == '.')
            continue;
        if (printed)
            my_printf("  ");
        my_printf("%s", entries[i].name);
        printed++;
    }
}

char *dup_str(char *src)
{
    char *dest = malloc(my_strlen(src) + 1);

    if (dest == NULL)
        return NULL;
    my_strcpy(dest, src);
    return dest;
}

void free_entry(entry_t *e)
{
    free(e->name);
    free(e->path);
}

void free_names(entry_t *entries, int n)
{
    for (int i = 0; i < n; i++)
        free_entry(&entries[i]);
    free(entries);
}
