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
        empty_ls();
    if (argc == 2)
        arg_ls(argv[1]);
}
