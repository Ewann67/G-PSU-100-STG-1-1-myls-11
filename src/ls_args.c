/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls argument parsing
*/

#include <dirent.h>
#include <stdio.h>
#include "my.h"
#include "my_ls.h"

static void print_by_file_flag(char **str, int deca)
{
    DIR *dp = opendir(str[deca]);
    struct dirent *dirp;
    int nb = 0;

    if (dp == NULL) {
        perror("opendir");
        return;
    }
    if (str[1] && str[1][0] == '-')
        ls_flag(str[1], &nb, str[deca]);
    else if (str[2])
        ls_flag(str[2], &nb, str[deca]);
    closedir(dp);
}

static int find_and_process_directory(char **str)
{
    for (int i = 1; str[i] != NULL; i++) {
        if (is_directory_path(str[i])) {
            print_by_file_flag(str, i);
            return 1;
        }
    }
    return 0;
}

void arg_ls(char **str, int argc)
{
    int deca = 0;

    if (argc > 2) {
        if (find_and_process_directory(str))
            return;
    }
    if (argc > 1 && str[1][0] == '-')
        ls_flag(str[1], &deca, ".");
    else {
        if (argc > 1)
            print_by_file(str[1]);
        else
            empty_ls();
    }
}
