/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls functions
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include "my.h"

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

static void print_permissions(mode_t mode)
{
    if (S_ISDIR(mode))
        my_putchar('d');
    else if (S_ISLNK(mode))
        my_putchar('l');
    else
        my_putchar('-');
    my_putchar((mode & S_IRUSR) ? 'r' : '-');
    my_putchar((mode & S_IWUSR) ? 'w' : '-');
    my_putchar((mode & S_IXUSR) ? 'x' : '-');
    my_putchar((mode & S_IRGRP) ? 'r' : '-');
    my_putchar((mode & S_IWGRP) ? 'w' : '-');
    my_putchar((mode & S_IXGRP) ? 'x' : '-');
    my_putchar((mode & S_IROTH) ? 'r' : '-');
    my_putchar((mode & S_IWOTH) ? 'w' : '-');
    my_putchar((mode & S_IXOTH) ? 'x' : '-');
}

static void lsl_flag(void)
{
    DIR *dp = opendir(".");
    struct dirent *dirp;
    struct stat fileStat;

    if (dp == NULL) {
        perror("opendir");
        return;
    }
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        if (stat(dirp->d_name, &fileStat) == -1)
            continue;
        print_permissions(fileStat.st_mode);
        my_printf(" %s\n", dirp->d_name);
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

static void ls_flag(char *str, int *deca)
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

static void print_by_file(char *str)
{
    DIR *dp = opendir(str);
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

void arg_ls(char *str)
{
    int deca = 0;

    if (str[0] == '-') {
        ls_flag(str, &deca);
    } else {
        print_by_file(str);
    }
}
