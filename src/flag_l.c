/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** flag l
*/
#include <time.h>
#include <pwd.h>
#include <grp.h>
#include <sys/stat.h>
#include "../include/struct.h"
#include "../include/genf.h"

static char type_char(mode_t m)
{
    if (S_ISREG(m))
        return '-';
    if (S_ISDIR(m))
        return 'd';
    if (S_ISLNK(m))
        return 'l';
    if (S_ISCHR(m))
        return 'c';
    if (S_ISBLK(m))
        return 'b';
    if (S_ISFIFO(m))
        return 'p';
    if (S_ISSOCK(m))
        return 's';
    return '?';
}

static char bit_char(mode_t m, mode_t bit, char c)
{
    if (m & bit)
        return c;
    return '-';
}

static char exec_char(mode_t m, mode_t x, mode_t special, char low)
{
    if (m & special) {
        if (m & x)
            return low;
        return low - 'a' + 'A';
    }
    return bit_char(m, x, 'x');
}

static void perm_string(mode_t m, char *s)
{
    s[0] = type_char(m);
    s[1] = bit_char(m, S_IRUSR, 'r');
    s[2] = bit_char(m, S_IWUSR, 'w');
    s[3] = exec_char(m, S_IXUSR, S_ISUID, 's');
    s[4] = bit_char(m, S_IRGRP, 'r');
    s[5] = bit_char(m, S_IWGRP, 'w');
    s[6] = exec_char(m, S_IXGRP, S_ISGID, 's');
    s[7] = bit_char(m, S_IROTH, 'r');
    s[8] = bit_char(m, S_IWOTH, 'w');
    s[9] = exec_char(m, S_IXOTH, S_ISVTX, 't');
    s[10] = '\0';
}

static void print_owner(entry_t *e)
{
    struct passwd *pw;
    struct group *gr;

    pw = getpwuid(e->st.st_uid);
    gr = getgrgid(e->st.st_gid);
    if (pw != NULL)
        my_printf(" %s", pw->pw_name);
    else
        my_printf(" %u", e->st.st_uid);
    if (gr != NULL)
        my_printf(" %s", gr->gr_name);
    else
        my_printf(" %u", e->st.st_gid);
}

static void print_date(entry_t *e)
{
    char *s;
    time_t now;

    s = ctime(&e->st.st_mtime);
    for (int i = 0; i < 12; i++)
        s[i] = s[i + 4];
    now = time(NULL);
    s[12] = '\0';
    if (now - e->st.st_mtime > 15778476 || e->st.st_mtime > now)
        my_printf("%s %s", s + 4, s + 20);
    else
        my_printf("%s", s + 4);
}

void print_entry_l(entry_t *e)
{
    char perms[11];

    perm_string(e->st.st_mode, perms);
    my_printf("%s %d", perms, (long)e->st.st_nlink);
    print_owner(e);
    my_printf(" %d ", (long)e->st.st_size);
    print_date(e);
    my_printf(" %s\n", e->name);
}

void print_l(entry_t *entries, int n, int show_all)
{
    long total = 0;

    for (int i = 0; i < n; i++)
        if (show_all || entries[i].name[0] != '.')
            total += entries[i].st.st_blocks;
    my_printf("total %d\n", total / 2);
    for (int i = 0; i < n; i++) {
        if (!show_all && entries[i].name[0] == '.')
            continue;
        print_entry_l(&entries[i]);
    }
}
