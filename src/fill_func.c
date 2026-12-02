/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Name function
*/
#include <dirent.h>
#include <stdlib.h>
#include "../include/names_func.h"
#include "../include/genf.h"

int fill_entry(entry_t *e, char *dir, char *name)
{
    e->name = dup_str(name);
    e->path = malloc(my_strlen(dir) + my_strlen(name) + 2);
    if (e->name != NULL && e->path != NULL) {
        my_strcpy(e->path, dir);
        my_strcat(e->path, "/");
        my_strcat(e->path, name);
        if (lstat(e->path, &e->st) == 0)
            return 0;
    }
    free_entry(e);
    return -1;
}

int fill_names(char *path, entry_t *entries, int n)
{
    DIR *dir = opendir(path);
    struct dirent *entry;
    int i = 0;

    if (dir == NULL)
        return -1;
    entry = readdir(dir);
    while (i < n && entry != NULL) {
        if (fill_entry(&entries[i], path, entry->d_name) == -1) {
            closedir(dir);
            free_names(entries, i);
            return -1;
        }
        i++;
        entry = readdir(dir);
    }
    closedir(dir);
    return i;
}
