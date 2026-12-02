/*
** EPITECH PROJECT, 2026
** CPool DAY06
** File description:
** A function that reproduce the behavior of the strcmp function
*/

int my_strlen_strcmp(char const *str)
{
    int i;

    i = 0;
    while (str[i] != '\0') {
        i++;
    }
    return (i);
}

int my_strcmp(char const *s1, char const *s2)
{
    int i = 0;
    int res = 0;
    int s1_len = my_strlen_strcmp(s1);
    int s2_len = my_strlen_strcmp(s2);

    if (s1_len > s2_len){
        return (s1_len - s2_len);
    }
    if (s1_len < s2_len){
        return (s1_len - s2_len);
    }
    for (; s1[i] != '\0' && s2[i] != '\0'; i++){
        if (s1[i] < s2[i])
            res = res - 1;
        if (s1[i] > s2[i])
            res = res + 1;
    }
    return (res);
}
