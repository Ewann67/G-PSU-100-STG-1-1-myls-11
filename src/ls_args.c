/*
** EPITECH PROJECT, 2025
** ls
** File description:
** ls argument parsing
*/

#include <dirent.h>
#include <stdio.h>
#include "my.h"
#include "my_ls.h"
#include <stdlib.h>

static int find_flag_position(char **str)
{
    int posflag = 0;
    int mode = 0;

    while (1) {
        if (str[posflag] == NULL) {
            mode = 1;
            break;
        }
        if (str[posflag][0] == '-')
            break;
        posflag++;
    }
    if (mode == 1)
        return -1;
    return posflag;
}

static void print_by_file_flag(char **str, int deca, int posflag)
{
    DIR *dp = opendir(str[deca]);
    struct dirent *dirp;
    struct stat fileStat;
    int nb = 0;

    stat(str[deca], &fileStat);
    if (dp == NULL) {
        if (S_ISREG(fileStat.st_mode)) {
            my_printf("%s\n", str[deca]);
            return;
        } else
            perror("opendir");
        return;
    }
    ls_flag(str[posflag], &nb, str[deca]);
    closedir(dp);
}

static int has_more_directories(char **str, int current_pos)
{
    for (int j = current_pos + 1; str[j] != NULL; j++) {
        if (is_directory(str[j]))
            return 1;
    }
    return 0;
}

static void print_directory_with_flag(char **str, int i,
    int should_print_name, int posflag)
{
    if (should_print_name)
        my_printf("%s:\n", str[i]);
    print_by_file_flag(str, i, posflag);
    if (has_more_directories(str, i))
        my_putchar('\n');
}

static void process_with_flags(char **str, int posflag, int len, int mode)
{
    int deca = 0;
    int detected_d_flag = 0;

    for (int i = 1; str[i] != NULL; i++) {
        if (my_strcmp(str[i], "-d") == 1)
            detected_d_flag = 1;
    }
    for (int i = 1; str[i] != NULL; i++) {
        if (is_directory(str[i])) {
            print_directory_with_flag(str, i, (len > 3 || mode == 1), posflag);
        }
    }
}

static void print_directory_no_flag(char **str, int i, int len, int mode)
{
    if (len > 3 || mode == 1 && my_strcmp(str[i], "/dev/tty") != 1)
        my_printf("%s:\n", str[i]);
    print_by_file(str[i]);
    if (str[i + 1] != NULL)
        my_putchar('\n');
}

static void process_without_flags(char **str, int len, int mode)
{
    for (int i = 1; str[i] != NULL; i++){
        print_directory_no_flag(str, i, len, mode);
    }
}

static int find_and_process_directory(char **str)
{
    int mode = (find_flag_position(str) == -1) ? 1 : 0;
    int len = 0;
    int nb_flag = 0;
    int deca = 0;

    for (int i = 0; str[i] != NULL; i++) {
        if (str[i][0] == '-')
            nb_flag++;
    }
    if (nb_flag > 1) {
        ls_flag(multiple_flags(str, find_flag_position(str)), &deca, ".");
        return 1;
    }
    for (; str[len] != NULL; len++);
    if (mode == 1){
        process_without_flags(str, len, mode);
        return 1;
    }
    process_with_flags(str, find_flag_position(str), len, mode);
    return 1;
}

int arg_ls(char **str, int argc)
{
    int deca = 0;
    int pos = 0;

    if (argc > 2) {
        if (find_and_process_directory(str))
            return 0;
    }
    if (argc > 1 && str[1][0] == '-')
        return ls_flag(str[1], &deca, ".");
    else {
        if (argc > 1) {
            return print_by_file(str[1]);
        } else
            return empty_ls();
    }
}
