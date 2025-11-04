/*
** EPITECH PROJECT, 2025
** day06
** File description:
** day06
*/

#include <stdio.h>

int my_strncmp2(char const *s1, char const *s2, int n)
{
    int i = 0;

    while (i < n && s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return ((int)s1[i] - (int)s2[i]);
        }
        i++;
    }
    if (i < n) {
        return ((int)s1[i] - (int)s2[i]);
    }
    return 0;
}
