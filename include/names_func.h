/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** The .h for the name function
*/
#ifndef NAME_FUNC_H
    #define NAME_FUNC_H

    #include "struct.h"

char *dup_str(char *src);
void free_entry(entry_t *e);
int fill_entry(entry_t *e, char *dir, char *name);
int fill_names(char *path, entry_t *entries, int n);
void free_names(entry_t *entries, int n);
void print_names(entry_t *entries, int n, int show_all);
void sort_names(entry_t *e, int n, flags_t *flags);
void sort_name_log(entry_t *e, int j, flags_t *flags);
int sort_time(entry_t *a, entry_t *b);
int is_after(char *a, char *b);
void print_entry_l(entry_t *e);
void print_l(entry_t *entries, int n, int show_all);

#endif
