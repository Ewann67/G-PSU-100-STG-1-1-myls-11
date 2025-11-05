/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls sorting functions
*/

#include <dirent.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include "my.h"
#include "my_ls.h"

int dirp_cmpt(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    int size = 0;

    if (dp == NULL)
        return 0;
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (my_strcmp(dirp->d_name, ".") == 1
            || my_strcmp(dirp->d_name, "..") == 1)
            continue;
        size++;
    }
    closedir(dp);
    return size;
}

char **dirp_alloc(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char **dirp_alloc = malloc(sizeof(char *) * (dirp_cmpt(dir) + 1));
    int count = 0;

    if (dp == NULL || dirp_alloc == NULL)
        return NULL;
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (my_strcmp(dirp->d_name, ".") == 1
            || my_strcmp(dirp->d_name, "..") == 1)
            continue;
        dirp_alloc[count] = malloc(sizeof(char) * my_strlen(dirp->d_name) + 1);
        dirp_alloc[count][my_strlen(dirp->d_name)] = '\0';
        count++;
    }
    closedir(dp);
    return dirp_alloc;
}

char **read_directory(const char *dir)
{
    DIR *dp = opendir(dir);
    struct dirent *dirp;
    char **aalloc = dirp_alloc(dir);
    int cmpt = 0;

    if (dp == NULL || aalloc == NULL)
        return NULL;
    while (1) {
        dirp = readdir(dp);
        if (dirp == NULL)
            break;
        if (my_strcmp(dirp->d_name, ".") == 1
            || my_strcmp(dirp->d_name, "..") == 1)
            continue;
        my_strcpy(aalloc[cmpt], dirp->d_name);
        cmpt++;
    }
    aalloc[cmpt] = NULL;
    closedir(dp);
    return aalloc;
}

long int time_stat(const char *dir, const char *name)
{
    struct stat fileStat;
    char *full = build_path(dir, name);

    if (!full)
        return 0;
    if (stat(full, &fileStat) == -1) {
        free(full);
        return 0;
    }
    free(full);
    return fileStat.st_mtime;
}

static void swap_if_needed(char **argv, int i, const char *dir, int *swap)
{
    long int time1 = time_stat(dir, argv[i]);
    long int time2 = time_stat(dir, argv[i + 1]);
    char *tmp;

    if (time1 < time2) {
        tmp = argv[i];
        argv[i] = argv[i + 1];
        argv[i + 1] = tmp;
        *swap = 1;
    }
}

char **put_in_order(char **argv, const char *dir)
{
    int len = 0;
    int swap = 1;

    for (; argv[len] != NULL; len++);
    while (swap) {
        swap = 0;
        for (int i = 0; i < len - 1; i++) {
            swap_if_needed(argv, i, dir, &swap);
        }
    }
    return argv;
}
