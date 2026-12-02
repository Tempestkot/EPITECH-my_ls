/*
** EPITECH PROJECT, 2026
** CPool day6
** File description:
** A function that copy from a varibal to other.
*/

char *my_strcpy(char *dest, char const *src)
{
    int i = 0;

    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return (dest);
}
