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
#include "../include/my.h"
#include "../include/my_ls.h"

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

static const struct arg_list1 s1[10] = {
    {108, lsl_flag},
    {97, lsa_flag},
    {205, lsla_flag},
    {49, ls1_flag},
    {65, lsa_upflag},
    {82, lsr_flag},
    {179, lsra_flag},
    {116, lst_flag},
    {100, lsd_flag},
    {190, lsrl_flag},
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

int ls_flag(char *str, int *deca, const char *dir)
{
    char *tmp = my_strncpy_nbr(str, 1);

    if (*deca > 9) {
        my_printf("ls: invalid option -- '%s'\n", tmp);
        free(tmp);
        return 84;
    }
    if (s1[*deca].arg == my_str_in_ascii(tmp)) {
        s1[*deca].pf(dir);
        free(tmp);
        *deca = 2;
        return 0;
    }
    free(tmp);
    *deca += 1;
    return ls_flag(str, deca, dir);
}

static void copy_flag_chars(char *src, char *flag, int *deca)
{
    for (int j = 1; src[j] != '\0'; j++){
        if (*deca >= 5)
            break;
        flag[*deca] = src[j];
        *deca += 1;
    }
}

char *multiple_flags(char **str, int posflag)
{
    int deca = 1;
    char *flag = malloc(sizeof(char) * 6);

    flag[0] = '-';
    flag[5] = '\0';
    for (int i = 1; str[i] != NULL; i++) {
        if (str[i][0] == '-') {
            copy_flag_chars(str[i], flag, &deca);
        }
    }
    return flag;
}
