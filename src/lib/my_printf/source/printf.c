/*
** EPITECH PROJECT, 2026
** printf
** File description:
** A function that repet a small part of printf
*/
# include "../include/structure.h"
# include "../include/wrap.h"
# include "../include/nbr_funcion.h"
# include "../include/str_function.h"
# include <stdarg.h>
# include <stddef.h>
# include <limits.h>
# include <unistd.h>

int count_digits(long nb)
{
    int count = 0;

    if (nb == 0){
        return 1;
    }
    if (nb < 0){
        count = 1;
        nb = -nb;
    }
    while (nb != 0){
        count++;
        nb = nb / 10;
    }
    return count;
}

static int print_int(va_list *args)
{
    int nbr = va_arg(*args, int);

    my_put_nbr(nbr);
    return count_digits(nbr);
}

static int print_percent(va_list *args)
{
    (void)args;
    my_putchar('%');
    return 1;
}

static int my_print_str(va_list *args)
{
    char *str = va_arg(*args, char *);

    if (str == NULL) {
        my_putstr("(null)");
        return 6;
    }
    my_putstr(str);
    return my_strlen(str);
}

static const flag_t FLAGS[] = {
    {'d', print_int},
    {'i', print_int},
    {'u', wrap_uns},
    {'o', wrap_oct},
    {'x', wrap_hex},
    {'X', wrap_hex_upr},
    {'f', wrap_float},
    {'F', wrap_float_upr},
    {'e', wrap_sct},
    {'E', wrap_sct_upr},
    {'g', wrap_shr},
    {'G', wrap_shr_upr},
    {'a', wrap_hexf},
    {'A', wrap_hexf_upr},
    {'c', print_char},
    {'s', my_print_str},
    {'p', wrap_ptr},
    {'n', wrap_n },
    {'%', print_percent},
    {0, NULL}
};
static int chose(char c, va_list *args)
{
    for (int j = 0; FLAGS[j].func != NULL; j++) {
        if (FLAGS[j].spec == c)
            return FLAGS[j].func(args);
    }
    my_putchar('%');
    my_putchar(c);
    return 2;
}

int my_printf(const char *format, ...)
{
    va_list args;
    int count = 0;

    va_start(args, format);
    for (int i = 0; format[i] != '\0'; i++) {
        if (format[i] != '%') {
            my_putchar(format[i]);
            count++;
            continue;
        }
        i++;
        if (format[i] == '\0')
            break;
        count += chose(format[i], &args);
    }
    va_end(args);
    return count;
}
