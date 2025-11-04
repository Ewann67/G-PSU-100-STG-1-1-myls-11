/*
** EPITECH PROJECT, 2025
** string_utils
** File description:
** String utility functions
*/

#include <stdlib.h>
#include "my.h"

int my_str_in_ascii(char *str)
{
    int result = 0;

    for (int i= 0; str[i] != '\0'; i++)
        result += (int)str[i];
    return result;
}

char *my_strncpy_nbr(char const *src, int n)
{
    char *dest = malloc(sizeof(char) * (my_strlen(src) - n + 1));

    if (dest == NULL)
        return NULL;
    for (int i = 0; src[i + n] != '\0'; i++) {
        dest[i] = src[i + n];
    }
    dest[my_strlen(src) - n] = '\0';
    return dest;
}

static int word_cmpt(const char *str)
{
    int cmpt = 0;

    for (int i = 0; i < my_strlen(str); i++){
        if (my_isalpha(str[i]) == 0){
            cmpt++;
        }
    }
    return cmpt;
}

static char **allocte_str(const char *str, char **ptr, int i, int *temp)
{
    for (int z = 0; str[*temp] != '\0'; z++){
        if (my_isalpha(str[*temp]) == 0){
            ptr[i] = malloc(sizeof(char) * z);
            z++;
            break;
        }
        *temp += 1;
    }
    return ptr;
}

static char **allocate(int wrd_cmpt, const char *str)
{
    int z = 0;
    int temp = 0;
    char **ptr = malloc(sizeof(char *) * wrd_cmpt + 2);

    for (int i = 0; str[i] != '\0'; i++){
        ptr = allocte_str(str, ptr, i, &temp);
    }
    ptr[wrd_cmpt + 1] = NULL;
    return ptr;
}

static char **put_str(const char *str, char **ptr, int i, int *temp)
{
    for (int z = 0; str[*temp] != '\0'; z++){
        if (my_isalpha(str[*temp]) == 0){
            ptr[i][z] = '\0';
            *temp += 1;
            break;
        }
        ptr[i][z] = str[*temp];
        *temp += 1;
    }
    return ptr;
}

char **my_str_to_word_array(char const *str)
{
    int temp = 0;
    int W_cmpt = word_cmpt(str);
    char **ptr = allocate(W_cmpt, str);

    for (int i = 0; ptr[i] != NULL; i++){
        ptr = put_str(str, ptr, i, &temp);
    }
    return ptr;
}
