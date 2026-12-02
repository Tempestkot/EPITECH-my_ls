CFLAGS  = -I. -I$(INC_DIR)

NAME    = libmy.a

TSRCS	= src/lib/my_strcmp.c \
	src/lib/my_printf/flags/flag_a/flag_a.c \
	src/lib/my_printf/flags/flag_a/flag_a_up.c \
	src/lib/my_printf/flags/flag_percent.c \
	src/lib/my_printf/flags/flag_c.c \
	src/lib/my_printf/flags/flag_di.c \
	src/lib/my_printf/flags/flag_e/flag_e.c \
	src/lib/my_printf/flags/flag_e/flag_e_up.c \
	src/lib/my_printf/flags/flag_g/flag_g.c \
	src/lib/my_printf/flags/flag_g/flag_g_up.c \
	src/lib/my_printf/flags/flag_f/flag_f.c \
	src/lib/my_printf/flags/flag_f/flag_f_up.c \
	src/lib/my_printf/flags/flag_n.c \
	src/lib/my_printf/flags/flag_o.c \
	src/lib/my_printf/flags/flag_p.c \
	src/lib/my_printf/flags/flag_s.c \
	src/lib/my_printf/flags/flag_u.c \
	src/lib/my_printf/flags/flag_x/flag_x.c \
	src/lib/my_printf/flags/flag_x/flag_x_up.c \
	src/lib/my_printf/flags/wrap/wrap_other.c \
	src/lib/my_printf/flags/wrap/wrap_nbr.c \
	src/lib/my_printf/flags/wrap/wrap_str.c \
	src/lib/my_printf/source/printf.c \
	src/lib/my_printf/source/general_function.c \
	src/lib/my_strcat.c \
	src/lib/my_strcpy.c \

SRCS    = src/my_ls.c \
	src/names_func.c \
	src/lib/my_strcmp.c \
	src/lib/my_printf/flags/flag_a/flag_a.c \
	src/lib/my_printf/flags/flag_a/flag_a_up.c \
	src/lib/my_printf/flags/flag_percent.c \
	src/lib/my_printf/flags/flag_c.c \
	src/lib/my_printf/flags/flag_di.c \
	src/lib/my_printf/flags/flag_e/flag_e.c \
	src/lib/my_printf/flags/flag_e/flag_e_up.c \
	src/lib/my_printf/flags/flag_g/flag_g.c \
	src/lib/my_printf/flags/flag_g/flag_g_up.c \
	src/lib/my_printf/flags/flag_f/flag_f.c \
	src/lib/my_printf/flags/flag_f/flag_f_up.c \
	src/lib/my_printf/flags/flag_n.c \
	src/lib/my_printf/flags/flag_o.c \
	src/lib/my_printf/flags/flag_p.c \
	src/lib/my_printf/flags/flag_s.c \
	src/lib/my_printf/flags/flag_u.c \
	src/lib/my_printf/flags/flag_x/flag_x.c \
	src/lib/my_printf/flags/flag_x/flag_x_up.c \
	src/lib/my_printf/flags/wrap/wrap_other.c \
	src/lib/my_printf/flags/wrap/wrap_nbr.c \
	src/lib/my_printf/flags/wrap/wrap_str.c \
	src/lib/my_printf/source/printf.c \
	src/lib/my_printf/source/general_function.c \
	src/flag_l.c \
	src/fill_func.c \
	src/lib/my_strcat.c \
	src/lib/my_strcpy.c \
	src/sort.c

OBJS    = $(SRCS:.c=.o)

LIB_DIR = .
INC_DIR = include

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $@ $(OBJS)
	clang -o my_ls main.c -I./include -L. -lmy

%.o: %.c
	clang $(CFLAGS) -c $< -o $@

comp_main_val:
	clang -o my_ls -g -O0 main.c -I./include -L. -lmy

tests_run: clean_cov
	clang $(TSRCS) tests/*.c -o unit_tests --coverage $(CFLAGS) -lcriterion
	./unit_tests
	gcovr --gcov-executable "llvm-cov gcov" --exclude tests/

CS:
	epiclang $(SRCS) \
	main.c

clean_cov:
	find . \( -name "*.gcda" -o -name "*.gcno" \) -delete
	rm -f unit_tests

clean: clean_cov
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)
	rm -f my_ls
	rm -f a.out

re: fclean all

.PHONY: all clean fclean re tests_run clean_cov comp_main comp_main_val CS
