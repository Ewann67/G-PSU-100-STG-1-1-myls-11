/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls functions
*/

#include <time.h>
#include <pwd.h>
#include <grp.h>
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
    struct dirent *dirp = readdir(dp);

    if (dp == NULL)
        return;
    while (dirp != NULL) {
        my_printf("%s\n", dirp->d_name);
        dirp = readdir(dp);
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

static void print_long_entry(const char *name, const struct stat *st)
{
    struct passwd *pwd = getpwuid(st->st_uid);
    struct group *grp = getgrgid(st->st_gid);

    print_permissions(st->st_mode);
    my_printf(" %d", st->st_nlink);
    my_printf(" %s %s", pwd ? pwd->pw_name : "unknown",
        grp ? grp->gr_name : "unknown");
    my_printf(" %d", st->st_size);
    my_printf(" %s", my_ctime(st->st_mtime));
    my_printf(" %s\n", name);
}

static int total_size_block(void)
{
    DIR *dp = opendir(".");
    struct dirent *dirp;
    struct stat fileStat;
    int cmpt = 0;

    if (dp == NULL)
        return 84;
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        if (stat(dirp->d_name, &fileStat) == -1)
            continue;
        cmpt += fileStat.st_blocks;
    }
    closedir(dp);
    return cmpt;
}

static void lsl_flag(void)
{
    DIR *dp = opendir(".");
    struct dirent *dirp;
    struct stat fileStat;

    if (dp == NULL)
        return;
    my_printf("total %d\n", total_size_block() / 2);
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        if (stat(dirp->d_name, &fileStat) == -1)
            continue;
        print_long_entry(dirp->d_name, &fileStat);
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
    int arg;
    void (*pf)(void);
};
static const struct arg_list1 s1[2] = {
    {108, lsl_flag},
    {97, lsa_flag},
};
static void ls_flag(char *str, int *deca)
{
    char *tmp = my_strncpy_nbr(str, 1);

    if (*deca > 1)
        return;
    if (s1[*deca].arg == my_str_in_ascii(tmp)) {
        s1[*deca].pf();
        *deca = 2;
        return;
    }
    free(tmp);
    *deca += 1;
    ls_flag(str, deca);
}

static void print_by_file(char *str)
{
    DIR *dp = opendir(str);
    struct dirent *dirp;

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
