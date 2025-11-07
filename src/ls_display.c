/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls display functions
*/

#include <time.h>
#include <pwd.h>
#include <grp.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stdio.h>
#include "../include/my.h"
#include "../include/my_ls.h"
#include <stdlib.h>

void print_permissions(mode_t mode)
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

static char *format_time(long int nbr)
{
    char *date;
    char *format;

    format = malloc(sizeof(char) * my_nbrlen(nbr) + 1);
    date = my_ctime(nbr);
    for (int i = 0; format[i] != '\0' || date[i] != '\0'; i++)
        format[i] = date[i];
    return format;
}

void print_long_entry(const char *name, const struct stat *st)
{
    struct passwd *pwd = getpwuid(st->st_uid);
    struct group *grp = getgrgid(st->st_gid);

    print_permissions(st->st_mode);
    my_printf(" %d", st->st_nlink);
    my_printf(" %s %s", pwd ? pwd->pw_name : "unknown",
        grp ? grp->gr_name : "unknown");
    my_printf(" %d", st->st_size);
    my_printf(" %s", format_time(st->st_mtime));
    my_printf(" %s\n", name);
    free(format_time(st->st_mtime));
}

int empty_ls(void)
{
    DIR *dp = opendir(".");
    struct dirent *dirp;

    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        my_printf("%s ", dirp->d_name);
    }
    my_putchar('\n');
    closedir(dp);
    return 0;
}

void empty_ls2(const char *str)
{
    DIR *dp = opendir(str);
    struct dirent *dirp;

    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (dirp->d_name[0] == '.')
            continue;
        my_printf("%s ", dirp->d_name);
    }
    closedir(dp);
}

static int handle_file_or_error(char *str, struct stat *fileStat)
{
    if (S_ISREG(fileStat->st_mode)) {
        my_printf("%s\n", str);
        return 0;
    } else {
        my_printf("ls: cannot access '%s': No such file or directory\n", str);
        return 84;
    }
}

static const struct arg_list1 s1[9] = {
    {108, lsl_flag},
    {97, lsa_flag},
    {205, lsla_flag},
    {49, ls1_flag},
    {65, lsa_upflag},
    {82, lsr_flag},
    {179, lsra_flag},
    {116, lst_flag},
    {190, lsrl_flag}
};
int print_by_file(char *str)
{
    DIR *dp = opendir(str);
    struct dirent *dirp;
    struct stat fileStat;

    if (tty_verif(str))
        return 0;
    stat(str, &fileStat);
    if (dp == NULL) {
        return handle_file_or_error(str, &fileStat);
    }
    for (dirp = readdir(dp); dirp != NULL; dirp = readdir(dp)) {
        if (dirp->d_name[0] == '.')
            continue;
        my_printf("%s ", dirp->d_name);
    }
    my_putchar('\n');
    closedir(dp);
    return 0;
}
