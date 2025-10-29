/*
** EPITECH PROJECT, 2025
** alpha
** File description:
** alpha
*/

int my_isalpha(char arg)
{
    if (arg >= 'a' && arg <= 'z'){
        return 1;
    }
    if (arg >= 'A' && arg <= 'Z'){
        return 1;
    }
    return 0;
}
