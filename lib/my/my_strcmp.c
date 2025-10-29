/*
** EPITECH PROJECT, 2025
** strcmp
** File description:
** strcmp
*/
#include "my.h"

int my_strcmp(char const *s1, char const *s2)
{
    int i = 0;

    if (my_strlen(s1) == my_strlen(s2)) {
        for (; s1[i] == s2[i] && s1[i] != '\0'; i++);
    }
    if (i == my_strlen(s1))
        return 1;
    return 0;
}
