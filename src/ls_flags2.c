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

static void directory_verif(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char *path;

    if (dp == NULL)
        return;
    my_putchar('\n');
    my_printf("\n%s:\n", dir);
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
    empty_ls2(dir);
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

void lst_flag(const char *dir)
{
    char **arr = read_directory(dir);
    struct stat fileStat;

    if (arr == NULL)
        return;
    arr = put_in_order(arr, dir);
    for (int i = 0; arr[i] != NULL; i++) {
        my_printf("%s ", arr[i]);
    }
    my_putchar('\n');
}

void lsra_flag(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char *path;

    my_printf(".:\n");
    lsa_upflag(dir);
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (my_strcmp(dirp->d_name, "..") == 1)
            continue;
        path = build_path(dir, dirp->d_name);
        directory_verif(path);
    }
    closedir(dp);
}

void lsd_flag(const char *dir)
{
    if (my_strcmp(dir, ".") == 1 || my_strcmp(dir, "./") == 1) {
        my_printf("./\n");
        return;
    }
    my_printf("%s ", dir);
}
