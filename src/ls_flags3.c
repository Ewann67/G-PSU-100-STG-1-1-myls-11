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
