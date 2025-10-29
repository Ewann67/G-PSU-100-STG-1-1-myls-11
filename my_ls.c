/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls
*/

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include "include/my.h"

static void lsa_flag(void)
{
    DIR *dp = opendir(".");
    struct dirent *dirp;

    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        my_printf("%s\n", dirp->d_name);
    }
    closedir(dp);
}

void lsl_flag(void)
{
    DIR *dp = opendir(".");
    struct dirent *dirp;

    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        my_printf("%s\n", dirp->d_name);
    }
    closedir(dp);
}

void empty_ls(void)
{
    DIR *dp = opendir(".");
    struct dirent *dirp;

    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        my_printf("%s\n", dirp->d_name);
    }
    closedir(dp);
}

struct arg_list1
{
    char *arg;
    void (*pf)(void);
};
static const struct arg_list1 s1[3] = {
    {"l", lsl_flag},
    {"a", lsa_flag},
    {"NULL"},
};
void ls_flag(char *str, int *deca)
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (s1[*deca].arg[0] == str[i])
            s1[*deca].pf();
    }
    if (*deca > 1)
        return;
    *deca += 1;
    ls_flag(str, deca);
}

void arg_ls(char *str)
{
    int deca = 0;

    if (str[0] == '-') {
        ls_flag(str, &deca);
    }
}

int main(int argc, char **argv)
{
    if (argc == 1)
        empty_ls();
    if (argc == 2)
        arg_ls(argv[1]);
}
