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

static void print_directory_with_flag(char **str, int i,
    int should_print_name, int posflag)
{
    if (should_print_name)
        my_printf("%s:\n", str[i]);
    print_by_file_flag(str, i, posflag);
    if (str[i + 2] != NULL)
        my_putchar('\n');
}

static void process_with_flags(char **str, int posflag, int len, int mode)
{
    for (int i = 1; str[i] != NULL; i++) {
        if (is_directory(str[i])) {
            print_directory_with_flag(str, i, (len > 3 || mode == 1), posflag);
        }
    }
}

static void print_directory_no_flag(char **str, int i, int len, int mode)
{
    if (len > 3 || mode == 1)
        my_printf("%s:\n", str[i]);
    print_by_file(str[i]);
    if (str[i + 1] != NULL)
        my_putchar('\n');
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

static char *multiple_flags(char **str, int posflag)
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

void arg_ls(char **str, int argc)
{
    int deca = 0;

    if (argc > 2) {
        if (find_and_process_directory(str))
            return;
    }
    if (argc > 1 && str[1][0] == '-')
        ls_flag(str[1], &deca, ".");
    else {
        if (argc > 1)
            print_by_file(str[1]);
        else
            empty_ls();
    }
}
