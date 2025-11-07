/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls helper functions
*/

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include "../include/my.h"
#include "../include/my_ls.h"

char *build_path(const char *dir, const char *name)
{
    int len_dir = my_strlen(dir);
    int need_slash = (len_dir > 0 && dir[len_dir - 1] != '/') ? 1 : 0;
    char *full = malloc(len_dir + need_slash + my_strlen(name) + 1);
    int k = 0;

    for (int i = 0; i < len_dir; i++) {
        full[k] = dir[i];
        k++;
    }
    if (need_slash) {
        full[k] = '/';
        k++;
    }
    for (int j = 0; j < my_strlen(name); j++) {
        full[k] = name[j];
        k++;
    }
    full[k] = '\0';
    return full;
}

int is_directory_path(char *str)
{
    int len = my_strlen(str);

    if (len == 0)
        return 0;
    return (str[len - 1] == '/');
}

int is_directory(char *path)
{
    struct stat fileStat;

    if (stat(path, &fileStat) == -1)
        return 0;
    return S_ISDIR(fileStat.st_mode);
}

int process_directory_entry(const char *dir, const char *name,
    struct stat *fileStat)
{
    char *full = build_path(dir, name);

    if (!full)
        return -1;
    if (stat(full, fileStat) == -1) {
        free(full);
        return -1;
    }
    free(full);
    return 0;
}

int tty_verif(char *str)
{
    if (my_strcmp(str, "/dev/tty") == 1){
        my_printf("/dev/tty\n");
        return 1;
    }
    return 0;
}
