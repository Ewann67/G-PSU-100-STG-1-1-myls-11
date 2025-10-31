/*
** EPITECH PROJECT, 2025
** nbr
** File description:
** nbr
*/

#include "my.h"

char *my_strncpy_nbr(char *dest, char const *src, int n)
{
    for (int i = 0; src[i + n] != '\0'; i++) {
        dest[i] = src[i + n];
    }
    return dest;
}
