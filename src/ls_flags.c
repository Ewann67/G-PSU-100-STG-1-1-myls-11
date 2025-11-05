/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls flag handlers
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stdlib.h>
#include "my.h"
#include "my_ls.h"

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

static int total_size_blockla(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    struct stat fileStat;
    int cmpt = 0;

    if (dp == NULL)
        return 84;
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (process_directory_entry(dir, dirp->d_name, &fileStat) == -1)
            continue;
        cmpt += fileStat.st_blocks;
    }
    closedir(dp);
    return cmpt;
}

void lsla_flag(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    struct stat fileStat;

    if (dp == NULL)
        return;
    my_printf("total %d\n", (total_size_blockla(dir) / 2));
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (process_directory_entry(dir, dirp->d_name, &fileStat) == -1)
            continue;
        print_long_entry(dirp->d_name, &fileStat);
    }
    closedir(dp);
}

static const struct arg_list1 s1[8] = {
    {108, lsl_flag},
    {97, lsa_flag},
    {205, lsla_flag},
    {49, ls1_flag},
    {65, lsa_upflag},
    {82, lsr_flag},
    {179, lsra_flag},
    {116, lst_flag}
};
void lsa_flag(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp = readdir(dp);

    if (dp == NULL)
        return;
    while (dirp != NULL) {
        my_printf("%s ", dirp->d_name);
        dirp = readdir(dp);
    }
    my_putchar('\n');
    closedir(dp);
}

static int total_size_block(const char *dir)
{
    DIR *dp = opendir(dir);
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
        if (process_directory_entry(dir, dirp->d_name, &fileStat) == -1)
            continue;
        cmpt += fileStat.st_blocks;
    }
    closedir(dp);
    return cmpt;
}

void lsl_flag(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    struct stat fileStat;

    if (dp == NULL)
        return;
    my_printf("total %d\n", total_size_block(dir) / 2);
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        if (process_directory_entry(dir, dirp->d_name, &fileStat) == -1)
            continue;
        print_long_entry(dirp->d_name, &fileStat);
    }
    closedir(dp);
}

void ls_flag(char *str, int *deca, const char *dir)
{
    char *tmp = my_strncpy_nbr(str, 1);

    if (*deca > 7) {
        free(tmp);
        return;
    }
    if (s1[*deca].arg == my_str_in_ascii(tmp)) {
        s1[*deca].pf(dir);
        free(tmp);
        *deca = 2;
        return;
    }
    free(tmp);
    *deca += 1;
    ls_flag(str, deca, dir);
}
