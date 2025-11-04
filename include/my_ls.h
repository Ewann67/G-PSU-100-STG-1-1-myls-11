/*
** EPITECH PROJECT, 2025
** ls
** File description:
** my_ls header
*/

#ifndef MY_LS_H_
    #define MY_LS_H_
    #include <sys/types.h>
    #include <sys/stat.h>

struct arg_list1 {
    int arg;
    void (*pf)(const char *dir);
};
void lsa_flag(const char *dir);
void lsl_flag(const char *dir);
int total_size_block(const char *dir);
void ls_flag(char *str, int *deca, const char *dir);
const struct arg_list1 *get_flag_handlers(void);
void empty_ls(void);
void print_permissions(mode_t mode);
void print_long_entry(const char *name, const struct stat *st);
void print_by_file(char *str);
char *build_path(const char *dir, const char *name);
int is_directory_path(char *str);
int process_directory_entry(const char *dir, const char *name,
    struct stat *fileStat);
void arg_ls(char **str, int argc);

#endif
