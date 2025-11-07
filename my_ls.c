/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls
*/

#include "include/my.h"
#include "include/my_ls.h"

int main(int argc, char **argv)
{
    if (argc == 1)
        return empty_ls();
    else
        return arg_ls(argv, argc);
}
