
#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <limits.h>
#include "../src/lib/my_printf/include/printf.h"
#include "../src/lib/my_printf/include/str_function.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include "../src/my_ls.c"
#include "../src/sort.c"
#include "../src/names_func.c"
#include "../src/flag_l.c"
#include "../src/fill_func.c"

#define DIR_T "/tmp/ls_test"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(count_digits, zero)
{
    cr_assert_eq(count_digits(0), 1);
}

Test(count_digits, positive_numbers)
{
    cr_assert_eq(count_digits(7), 1);
    cr_assert_eq(count_digits(42), 2);
    cr_assert_eq(count_digits(1000), 4);
    cr_assert_eq(count_digits(123456789), 9);
}

Test(count_digits, negative_numbers)
{
    cr_assert_eq(count_digits(-1), 2);
    cr_assert_eq(count_digits(-42), 3);
    cr_assert_eq(count_digits(-1000), 5);
}

Test(count_digits, int_limits)
{
    cr_assert_eq(count_digits(INT_MAX), 10);
    cr_assert_eq(count_digits(INT_MIN), 11);
}

Test(my_printf, plain_text, .init = redirect_all_std)
{
    int ret = my_printf("Hello World");

    fflush(stdout);
    cr_assert_stdout_eq_str("Hello World");
    cr_assert_eq(ret, 11);
}

Test(my_printf, empty_string, .init = redirect_all_std)
{
    int ret = my_printf("");

    fflush(stdout);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret, 0);
}

Test(my_printf, int_positive, .init = redirect_all_std)
{
    int ret = my_printf("%d", 42);

    fflush(stdout);
    cr_assert_stdout_eq_str("42");
    cr_assert_eq(ret, 2);
}

Test(my_printf, int_negative, .init = redirect_all_std)
{
    int ret = my_printf("%d", -42);

    fflush(stdout);
    cr_assert_stdout_eq_str("-42");
    cr_assert_eq(ret, 3);
}

Test(my_printf, int_zero, .init = redirect_all_std)
{
    int ret = my_printf("%d", 0);

    fflush(stdout);
    cr_assert_stdout_eq_str("0");
    cr_assert_eq(ret, 1);
}

Test(my_printf, int_limits, .init = redirect_all_std)
{
    int ret = my_printf("%d %d", INT_MAX, INT_MIN);

    fflush(stdout);
    cr_assert_stdout_eq_str("2147483647 -2147483648");
    cr_assert_eq(ret, 22);
}

Test(my_printf, flag_i, .init = redirect_all_std)
{
    int ret = my_printf("%i", -123);

    fflush(stdout);
    cr_assert_stdout_eq_str("-123");
    cr_assert_eq(ret, 4);
}

Test(my_printf, string_basic, .init = redirect_all_std)
{
    int ret = my_printf("%s", "hello");

    fflush(stdout);
    cr_assert_stdout_eq_str("hello");
    cr_assert_eq(ret, 5);
}

Test(my_printf, string_empty, .init = redirect_all_std)
{
    int ret = my_printf("%s", "");

    fflush(stdout);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret, 0);
}

Test(my_printf, char_basic, .init = redirect_all_std)
{
    int ret = my_printf("%c", 'A');

    fflush(stdout);
    cr_assert_stdout_eq_str("A");
    cr_assert_eq(ret, 1);
}

Test(my_printf, char_multiple, .init = redirect_all_std)
{
    int ret = my_printf("%c%c%c", 'a', 'b', 'c');

    fflush(stdout);
    cr_assert_stdout_eq_str("abc");
    cr_assert_eq(ret, 3);
}

Test(my_printf, percent, .init = redirect_all_std)
{
    int ret = my_printf("100%%");

    fflush(stdout);
    cr_assert_stdout_eq_str("100%");
    cr_assert_eq(ret, 4);
}

Test(my_printf, mixed_format, .init = redirect_all_std)
{
    int ret = my_printf("%s has %d apples and grade %c (%d%%)",
                        "Tom", 5, 'A', 90);

    fflush(stdout);
    cr_assert_stdout_eq_str("Tom has 5 apples and grade A (90%)");
    cr_assert_eq(ret, 34);
}

Test(my_printf, text_between_flags, .init = redirect_all_std)
{
    int ret = my_printf("[%d][%s][%c]", 1, "x", 'z');

    fflush(stdout);
    cr_assert_stdout_eq_str("[1][x][z]");
    cr_assert_eq(ret, 9);
}

Test(my_printf, unsigned_basic, .init = redirect_all_std)
{
    int ret = my_printf("%u", 42u);

    cr_assert_stdout_eq_str("42");
    cr_assert_eq(ret, 2);
}

Test(my_printf, unsigned_zero, .init = redirect_all_std)
{
    int ret = my_printf("%u", 0u);

    cr_assert_stdout_eq_str("0");
    cr_assert_eq(ret, 1);
}

Test(my_printf, unsigned_max, .init = redirect_all_std)
{
    int ret = my_printf("%u", UINT_MAX);

    cr_assert_stdout_eq_str("4294967295");
    cr_assert_eq(ret, 10);
}

Test(my_printf, unsigned_int_min_bug, .init = redirect_all_std)
{
    int ret = my_printf("%u", 2147483648u);

    cr_assert_stdout_eq_str("2147483648");
    cr_assert_eq(ret, 10);
}

Test(my_printf, octal_basic, .init = redirect_all_std)
{
    int ret = my_printf("%o", 8u);

    cr_assert_stdout_eq_str("10");
    cr_assert_eq(ret, 2);
}

Test(my_printf, octal_zero, .init = redirect_all_std)
{
    int ret = my_printf("%o", 0u);

    cr_assert_stdout_eq_str("0");
    cr_assert_eq(ret, 1);
}

Test(my_printf, octal_max, .init = redirect_all_std)
{
    int ret = my_printf("%o", UINT_MAX);

    cr_assert_stdout_eq_str("37777777777");
    cr_assert_eq(ret, 11);
}

Test(my_printf, hex_output, .init = redirect_all_std)
{
    my_printf("%x", 255u);
    cr_assert_stdout_eq_str("ff");
}

Test(my_printf, hex_zero_and_max, .init = redirect_all_std)
{
    my_printf("%x %x", 0u, 0xdeadbeefu);
    cr_assert_stdout_eq_str("0 deadbeef");
}

Test(my_printf, hex_return_value, .init = redirect_all_std)
{
    int ret = my_printf("%x", 255u);

    cr_assert_eq(ret, 2);
}

Test(my_printf, hex_uppercase_bug, .init = redirect_all_std)
{
    my_printf("%X", 255u);
    cr_assert_stdout_eq_str("FF");
}

Test(my_printf, float_basic, .init = redirect_all_std)
{
    my_printf("%f", 3.14);
    cr_assert_stdout_eq_str("3.140000");
}

Test(my_printf, float_negative, .init = redirect_all_std)
{
    my_printf("%f", -2.5);
    cr_assert_stdout_eq_str("-2.500000");
}

Test(my_printf, float_zero, .init = redirect_all_std)
{
    my_printf("%f", 0.0);
    cr_assert_stdout_eq_str("0.000000");
}

Test(my_printf, float_rounding_overflow_bug, .init = redirect_all_std)
{
    my_printf("%f", 0.999);
    cr_assert_stdout_eq_str("0.999000");
}

Test(my_printf, sct_large, .init = redirect_all_std)
{
    my_printf("%e", 12345.0);
    cr_assert_stdout_eq_str("1.234500e+04");
}

Test(my_printf, sct_small_bug, .init = redirect_all_std)
{
    my_printf("%e", 0.00123);
    cr_assert_stdout_eq_str("1.230000e-03");
}

Test(my_printf, sct_zero_bug, .init = redirect_all_std)
{
    my_printf("%e", 0.0);
    cr_assert_stdout_eq_str("0.000000e+00");
}

Test(my_printf, shortest_float_todo, .disabled = true)
{
    my_printf("%g", 0.5);
    cr_assert_stdout_eq_str("0.5");
}

Test(my_printf, hex_float_todo, .disabled = true)
{
    my_printf("%a", 1.0);
    cr_assert_stdout_eq_str("0x1p+0");
}

Test(my_printf, pointer_todo, .disabled = true)
{
    int x = 0;

    my_printf("%p", (void *)&x);
    cr_assert_stdout_neq_str("");
}

Test(my_strlen, basic)
{
    cr_assert_eq(my_strlen(""), 0);
    cr_assert_eq(my_strlen("a"), 1);
    cr_assert_eq(my_strlen("Hello World"), 11);
}

int print_hex_float(double nb);

Test(hex_float, one, .init = redirect_all_std)
{
    int ret = print_hex_float(1.0);

    fflush(stdout);
    cr_assert_stdout_eq_str("0x1p+0");
    cr_assert_eq(ret, 6);
}

Test(hex_float, two, .init = redirect_all_std)
{
    int ret = print_hex_float(2.0);

    fflush(stdout);
    cr_assert_stdout_eq_str("0x1p+1");
    cr_assert_eq(ret, 6);
}

Test(hex_float, half, .init = redirect_all_std)
{
    int ret = print_hex_float(0.5);

    fflush(stdout);
    cr_assert_stdout_eq_str("0x1p-1");
    cr_assert_eq(ret, 6);
}

Test(hex_float, quarter, .init = redirect_all_std)
{
    int ret = print_hex_float(0.25);

    fflush(stdout);
    cr_assert_stdout_eq_str("0x1p-2");
    cr_assert_eq(ret, 6);
}

static void setup(void)
{
    system("mkdir -p " DIR_T "; touch " DIR_T "/a " DIR_T "/b " DIR_T "/.h");
}
static void setup_out(void)
{
    setup();
    cr_redirect_stdout();
}

Test(to_lower, upper_and_other)
{
    cr_assert_eq(to_lower('A'), 'a');
    cr_assert_eq(to_lower('z'), 'z');
    cr_assert_eq(to_lower('1'), '1');
}

Test(count_entries, valid_and_invalid, .init = setup)
{
    cr_assert_eq(count_entries(DIR_T), 5);
    cr_assert_eq(count_entries("/nonexistent"), -1);
}

Test(list_single, valid_file, .init = setup_out)
{
    flags_t f = {0};

    cr_assert_eq(list_single(DIR_T "/a", &f), 0);
    fflush(stdout);
    cr_assert_stdout_eq_str(DIR_T "/a");
}

Test(list_single, invalid_file, .init = setup)
{
    flags_t f = {0};

    cr_assert_eq(list_single("/nonexistent", &f), 84);
}

Test(chose, null_entries)
{
    flags_t f = {0};

    cr_assert_eq(chose(DIR_T, &f, 5, NULL), 84);
}

Test(chose, valid, .init = setup)
{
    flags_t f = {0};
    entry_t *e = malloc(sizeof(entry_t) * 5);

    cr_assert_eq(chose(DIR_T, &f, 5, e), 0);
    free_names(e, 5);
}

Test(chose, bad_path)
{
    flags_t f = {0};
    entry_t *e = malloc(sizeof(entry_t) * 5);

    cr_assert_eq(chose("/nonexistent", &f, 5, e), 84);
}

Test(list_dir, normal, .init = setup_out)
{
    flags_t f = {0};

    cr_assert_eq(list_dir(DIR_T, &f), 0);
    fflush(stdout);
    cr_assert_stdout_eq_str("a  b");
}

Test(list_dir, flag_d, .init = setup_out)
{
    flags_t f = {0};

    f.d = 1;
    cr_assert_eq(list_dir(DIR_T, &f), 0);
    fflush(stdout);
    cr_assert_stdout_eq_str(DIR_T);
}

Test(list_dir, bad_path)
{
    flags_t f = {0};

    cr_assert_eq(list_dir("/nonexistent", &f), 84);
}

Test(switcher, each_flag)
{
    flags_t f = {0};
    char *argv[] = {"ls", "-adtRl", NULL};

    for (int j = 1; j <= 5; j++)
        switcher(argv, &f, 1, j);
    cr_assert(f.a && f.d && f.t && f.R && f.l);
}

Test(switcher, invalid, .init = cr_redirect_stdout)
{
    flags_t f = {0};
    char *argv[] = {"ls", "-z", NULL};

    switcher(argv, &f, 1, 1);
    fflush(stdout);
    cr_assert_stdout_eq_str("invalid option -- 'z'\n");
}

Test(switch_flag, several_flags)
{
    flags_t f = {0};
    char *argv[] = {"ls", "-at", NULL};

    cr_assert_eq(switch_flag(argv, &f, 1), 0);
    cr_assert(f.a && f.t);
    cr_assert_eq(f.l, 0);
}

Test(opt, flag_and_path)
{
    flags_t f = {0};
    char *path = ".";
    char *argv[] = {"ls", "-l", "/tmp", NULL};

    cr_assert_eq(opt(argv, &f, &path, 1), 0);
    cr_assert_eq(f.l, 1);
    cr_assert_eq(opt(argv, &f, &path, 2), 0);
    cr_assert_str_eq(path, "/tmp");
}

Test(parse_flags, full)
{
    flags_t f = {0};
    char *path = ".";
    char *argv[] = {"ls", "-lt", "/tmp", NULL};

    cr_assert_eq(parse_flags(3, argv, &f, &path), 0);
    cr_assert(f.l && f.t);
    cr_assert_str_eq(path, "/tmp");
}

Test(is_after, basic)
{
    cr_assert_eq(is_after("b", "a"), 1);
    cr_assert_eq(is_after("a", "b"), 0);
    cr_assert_eq(is_after("a", "B"), 0);
    cr_assert_eq(is_after("ab", "a"), 1);
    cr_assert_eq(is_after("a", "ab"), 0);
    cr_assert_eq(is_after("a", "a"), 0);
}

Test(sort_time, by_time_then_name)
{
    entry_t a = {0};
    entry_t b = {0};

    a.st.st_mtim.tv_sec = 10;
    b.st.st_mtim.tv_sec = 20;
    cr_assert_eq(sort_time(&a, &b), 1);
    cr_assert_eq(sort_time(&b, &a), 0);
    b.st.st_mtim.tv_sec = 10;
    a.st.st_mtim.tv_nsec = 1;
    cr_assert_eq(sort_time(&b, &a), 1);
    a.st.st_mtim.tv_nsec = 0;
    a.name = "a";
    b.name = "b";
    cr_assert_eq(sort_time(&b, &a), 1);
}

Test(sort_name_log, swap_by_name)
{
    entry_t e[2] = {0};
    flags_t f = {0};

    e[0].name = "b";
    e[1].name = "a";
    sort_name_log(e, 0, &f);
    cr_assert_str_eq(e[0].name, "a");
}

Test(sort_name_log, swap_by_time)
{
    entry_t e[2] = {0};
    flags_t f = {0};

    f.t = 1;
    e[0].name = "a";
    e[1].name = "b";
    e[0].st.st_mtim.tv_sec = 10;
    e[1].st.st_mtim.tv_sec = 20;
    sort_name_log(e, 0, &f);
    cr_assert_str_eq(e[0].name, "b");
}

Test(sort_names, alphabetical)
{
    entry_t e[3] = {0};
    flags_t f = {0};

    e[0].name = "c";
    e[1].name = "a";
    e[2].name = "b";
    sort_names(e, 3, &f);
    cr_assert_str_eq(e[0].name, "a");
    cr_assert_str_eq(e[1].name, "b");
    cr_assert_str_eq(e[2].name, "c");
}

Test(print_names, hide_and_show_hidden, .init = cr_redirect_stdout)
{
    entry_t e[3] = {0};

    e[0].name = "a";
    e[1].name = ".h";
    e[2].name = "b";
    print_names(e, 3, 0);
    fflush(stdout);
    cr_assert_stdout_eq_str("a  b");
}

Test(print_names, show_all, .init = cr_redirect_stdout)
{
    entry_t e[2] = {0};

    e[0].name = "a";
    e[1].name = ".h";
    print_names(e, 2, 1);
    fflush(stdout);
    cr_assert_stdout_eq_str("a  .h");
}

Test(dup_str, copy)
{
    char *s = dup_str("hello");

    cr_assert_not_null(s);
    cr_assert_str_eq(s, "hello");
    free(s);
}

Test(free_entry, no_crash)
{
    entry_t e;

    e.name = dup_str("a");
    e.path = dup_str("b");
    free_entry(&e);
}

Test(free_names, no_crash)
{
    entry_t *e = malloc(sizeof(entry_t) * 2);

    for (int i = 0; i < 2; i++) {
        e[i].name = dup_str("a");
        e[i].path = dup_str("b");
    }
    free_names(e, 2);
}

Test(fill_entry, valid, .init = setup)
{
    entry_t e;

    cr_assert_eq(fill_entry(&e, DIR_T, "a"), 0);
    cr_assert_str_eq(e.name, "a");
    cr_assert_str_eq(e.path, DIR_T "/a");
    free_entry(&e);
}

Test(fill_entry, missing_file, .init = setup)
{
    entry_t e;

    cr_assert_eq(fill_entry(&e, DIR_T, "nope"), -1);
}

Test(fill_names, valid, .init = setup)
{
    entry_t *e = malloc(sizeof(entry_t) * 5);

    cr_assert_eq(fill_names(DIR_T, e, 5), 5);
    free_names(e, 5);
}

Test(fill_names, bad_dir)
{
    entry_t e[1];

    cr_assert_eq(fill_names("/nonexistent", e, 1), -1);
}

Test(type_char, all_types)
{
    cr_assert_eq(type_char(S_IFREG), '-');
    cr_assert_eq(type_char(S_IFDIR), 'd');
    cr_assert_eq(type_char(S_IFLNK), 'l');
    cr_assert_eq(type_char(S_IFCHR), 'c');
    cr_assert_eq(type_char(S_IFBLK), 'b');
    cr_assert_eq(type_char(S_IFIFO), 'p');
    cr_assert_eq(type_char(S_IFSOCK), 's');
    cr_assert_eq(type_char(0), '?');
}

Test(bit_char, set_and_unset)
{
    cr_assert_eq(bit_char(S_IRUSR, S_IRUSR, 'r'), 'r');
    cr_assert_eq(bit_char(0, S_IRUSR, 'r'), '-');
}

Test(exec_char, all_cases)
{
    cr_assert_eq(exec_char(S_IXUSR | S_ISUID, S_IXUSR, S_ISUID, 's'), 's');
    cr_assert_eq(exec_char(S_ISUID, S_IXUSR, S_ISUID, 's'), 'S');
    cr_assert_eq(exec_char(S_IXUSR, S_IXUSR, S_ISUID, 's'), 'x');
    cr_assert_eq(exec_char(0, S_IXUSR, S_ISUID, 's'), '-');
}

Test(perm_string, file_and_dir)
{
    char s[11];

    perm_string(S_IFREG | 0644, s);
    cr_assert_str_eq(s, "-rw-r--r--");
    perm_string(S_IFDIR | 0755, s);
    cr_assert_str_eq(s, "drwxr-xr-x");
}

Test(print_owner, root, .init = cr_redirect_stdout)
{
    entry_t e = {0};

    e.st.st_uid = 0;
    e.st.st_gid = 0;
    print_owner(&e);
    fflush(stdout);
    cr_assert_stdout_eq_str(" root root");
}

Test(print_date, no_crash, .init = cr_redirect_stdout)
{
    entry_t e = {0};

    e.st.st_mtime = time(NULL);
    print_date(&e);
    e.st.st_mtime = 0;
    print_date(&e);
}

Test(print_entry_l, no_crash, .init = setup_out)
{
    entry_t e;

    fill_entry(&e, DIR_T, "a");
    print_entry_l(&e);
    free_entry(&e);
}

Test(print_l, no_crash, .init = setup_out)
{
    entry_t *e = malloc(sizeof(entry_t) * 5);

    fill_names(DIR_T, e, 5);
    print_l(e, 5, 0);
    print_l(e, 5, 1);
    free_names(e, 5);
}
