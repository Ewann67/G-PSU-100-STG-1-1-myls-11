/*
** EPITECH PROJECT, 2025
** epi
** File description:
** epi
*/

#include <time.h>
#include <pwd.h>
#include <grp.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stdio.h>
#include "../lib/my/my.h"
#include "../include/my_ls.h"

void ls1_flag(const char *dir)
{
    DIR *dp = opendir(dir);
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

static void directory_verif2(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char *path;

    if (dp == NULL)
        return;
    my_printf("\n%s:\n", dir);
    lsl_flag(dir);
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        path = build_path(dir, dirp->d_name);
        directory_verif2(path);
    }
}

void lsrl_flag(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char *path;

    my_printf(".:\n");
    lsl_flag(dir);
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        path = build_path(dir, dirp->d_name);
        directory_verif2(path);
    }
    closedir(dp);
}
