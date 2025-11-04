/*
** EPITECH PROJECT, 2025
** string_manip
** File description:
** String manipulation functions
*/

#include "my.h"

char *my_strcat(char *dest, char const *src)
{
    int l = my_strlen(dest);

    for (int i = 0; src[i] != '\0'; i++) {
        dest[l + i] = src[i];
    }
    dest[l + my_strlen(src)] = '\0';
    return dest;
}

char *my_revstr(char *str)
{
    char temp;
    int i = my_strlen(str);

    if (i <= 1) {
        return str;
    }
    i--;
    for (int y = 0; y < i; y++) {
        temp = str[y];
        str[y] = str[i];
        str[i] = temp;
        i--;
    }
    return str;
}
