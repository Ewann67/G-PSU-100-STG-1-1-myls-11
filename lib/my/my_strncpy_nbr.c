/*
** EPITECH PROJECT, 2025
** nbr
** File description:
** nbr
*/

#include "my.h"
#include <stdlib.h>

char *my_strncpy_nbr(char const *src, int n)
{
    char *dest = malloc(sizeof(char) * (my_strlen(src) - n + 1));

    if (dest == NULL)
        return NULL;
    dest[my_strlen(src) - n] = '\0';
    for (int i = 0; src[i + n] != '\0'; i++) {
        dest[i] = src[i + n];
    }
    return dest;
}
