/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Sort function
*/

#include "../include/genf.h"
#include "../include/general.h"

int is_after(char *a, char *b)
{
    int i = 0;
    char x;
    char y;

    while (a[i] != '\0' && b[i] != '\0') {
        x = to_lower(a[i]);
        y = to_lower(b[i]);
        if (x > y)
            return 1;
        if (x < y)
            return 0;
        i++;
    }
    if (a[i] != '\0')
        return 1;
    if (b[i] != '\0')
        return 0;
    return my_strcmp(a, b) > 0;
}

int sort_time(entry_t *a, entry_t *b)
{
    if (a->st.st_mtim.tv_sec != b->st.st_mtim.tv_sec)
        return a->st.st_mtim.tv_sec < b->st.st_mtim.tv_sec;
    if (a->st.st_mtim.tv_nsec != b->st.st_mtim.tv_nsec)
        return a->st.st_mtim.tv_nsec < b->st.st_mtim.tv_nsec;
    return is_after(a->name, b->name);
}

void sort_name_log(entry_t *e, int j, flags_t *flags)
{
    entry_t tmp;
    int swap;

    if (flags->t)
        swap = sort_time(&e[j], &e[j + 1]);
    else
        swap = is_after(e[j].name, e[j + 1].name);
    if (swap) {
        tmp = e[j];
        e[j] = e[j + 1];
        e[j + 1] = tmp;
    }
}
