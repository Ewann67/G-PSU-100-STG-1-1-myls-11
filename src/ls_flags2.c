/*
** EPITECH PROJECT, 2025
** epi
** File description:
** lsflag2
*/

#include <time.h>
#include <pwd.h>
#include <grp.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stdio.h>
#include "my.h"
#include "my_ls.h"

void lsa_upflag(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;

    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (my_strcmp(dirp->d_name, ".") == 1
            || my_strcmp(dirp->d_name, "..") == 1)
            continue;
        my_printf("%s ", dirp->d_name);
    }
    my_putchar('\n');
    closedir(dp);
}

void directory_verif(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char *path;

    if (dp == NULL)
        return;
    my_putchar('\n');
    my_putchar('\n');
    my_printf("%s:\n", dir);
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        my_printf("%s ", dirp->d_name);
        path = build_path(dir, dirp->d_name);
        directory_verif(path);
    }
}

void lsr_flag(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char *path;

    my_printf(".:\n");
    empty_ls2();
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        path = build_path(dir, dirp->d_name);
        directory_verif(path);
    }
    closedir(dp);
}
