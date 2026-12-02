/*
** EPITECH PROJECT, 2026
** CPool
** File description:
** A function that concatenates two strings.
*/

int my_strlen_strcat(char const *str)
{
    int count = 0;

    while (str[count] != '\0')
        count++;
    return (count);
}

char *my_strcat(char *dest, char const *src)
{
    int i = 0;
    int dest_len = my_strlen_strcat(dest);

    while (src[i] != '\0') {
        dest[dest_len + i] = src[i];
        i++;
    }
    dest[dest_len + i] = '\0';
    return (dest);
}
