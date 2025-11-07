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
void lsa_flag(const char *dir);
void lsra_flag(const char *dir);
int ls_flag(char *str, int *deca, const char *dir);
int empty_ls(void);
int tty_verif(char *str);
void empty_ls2(const char *str);
void print_permissions(mode_t mode);
void print_long_entry(const char *name, const struct stat *st);
int print_by_file(char *str);
char *build_path(const char *dir, const char *name);
int is_directory_path(char *str);
int is_directory(char *path);
int process_directory_entry(const char *dir, const char *name,
    struct stat *fileStat);
int arg_ls(char **str, int argc);
void ls1_flag(const char *dir);
void lsla_flag(const char *dir);
void lsa_upflag(const char *dir);
void lsr_flag(const char *dir);
void lst_flag(const char *dir);
int dirp_cmpt(const char *dir);
void lsd_flag(const char *dir);
char **dirp_alloc(const char *dir);
char **read_directory(const char *dir);
long int time_stat(const char *dir, const char *name);
char **put_in_order(char **argv, const char *dir);
char *multiple_flags(char **str, int posflag);
void ls1_flag(const char *dir);
void lsrl_flag(const char *dir);

#endif
