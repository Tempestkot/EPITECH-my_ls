/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Name function
*/

#include "include/general.h"
#include "include/genf.h"

int main(int argc, char **argv)
{
    flags_t flags = {0};
    char *path = ".";
    int ret;

    if (parse_flags(argc, argv, &flags, &path) == 84)
        return 84;
    ret = list_dir(path, &flags);
    if (ret == 0 && !flags.l)
        my_printf("\n");
    return ret;
}
