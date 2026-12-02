#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <sys/wait.h>
#include <stdbool.h>
#include "stringutils.h"
#include "cmdhandlers.h"
#include "arrayutils.h"

#define ERROR_MSG "An error has occurred\n"

char* get_executable_path(struct path_t *pathes, char *cmd) {

    for (int i = 0; i < pathes->count; i++) {
        char *cmd_path = concat_str("/", cmd);
        char *absolute_path = concat_str(pathes->envp[i], cmd_path);
        if (access(absolute_path, X_OK) == 0) {
            return absolute_path;
        }
    }

    return NULL;
}

int redirect(char **args) {
    if (args == NULL ) {
        return 0;
    }

    if (count_str_array(args) != 1) {
        return -1;
    }

    int fd = open(args[0], O_CREAT | O_RDWR | O_TRUNC, 0666);
    if (fd < 0) {
        return -1;
    }

    if (dup2(fd, STDOUT_FILENO) == -1 || dup2(fd, STDERR_FILENO) == -1) {
        close(fd);
        return -1;
    }
    close(fd);

    return 0;
}

int main(int argc, char *argv[]) {

    FILE *file = stdin;
    if (argc > 2) {
        write(STDERR_FILENO, ERROR_MSG, strlen(ERROR_MSG)); 
        exit(1);
    }
    if (argc == 2) {
        file = fopen(argv[1], "r");
        if (file == NULL) {
            write(STDERR_FILENO, ERROR_MSG, strlen(ERROR_MSG)); 
            exit(1);
        }
    } 

    struct path_t *pathes = (struct path_t*) malloc(sizeof(struct path_t));
    pathes->envp = NULL;
    pathes->count = 0;
    add_path(pathes, "/usr/bin");
    

    char *line = NULL;
    size_t size = 0;

    while (1) {
        if (argc == 1) {
            printf("wish> ");
        }
        if (getline(&line, &size, file) == -1) {
            exit(0);
        }

        clear_str(line);
        if (line[0] == '\0' || strcmp(line, "&") == 0) {
            continue;
        }

        char** cmds = split(line, "&");

        int i = 0;
        while (cmds[i] != NULL) {

            int error_code = 0;

            clear_str(cmds[i]);
            
            char **red_args = split(cmds[i], ">");
            if (count_str_array(red_args) > 2) {
                error_code = -1;
            }
            clear_str(red_args[0]);
            clear_str(red_args[1]);
            
            if (strcmp(red_args[0], "\0") == 0) {
                error_code = -1;
            }
            
            char **cmd_args = split(red_args[0], " ");

            bool built_in = false;
            if (error_code != -1 && strcmp(cmd_args[0], "exit") == 0) {
                built_in = true;
                error_code = exit_handler(cmd_args);
            } else if (error_code != -1 && strcmp(cmd_args[0], "path") == 0) {
                built_in = true;
                error_code = path_handler(pathes, cmd_args + 1);
            } else if (error_code != -1 && strcmp(cmd_args[0], "cd")  == 0) {
                built_in = true;
                error_code = cd_handler(cmd_args);
            }

            if (error_code == -1) {
                write(STDERR_FILENO, ERROR_MSG, strlen(ERROR_MSG)); 
                i++;
                continue;
            }             

            if (built_in) {
                i++;
                continue;
            }

            error_code = fork();

            if (error_code == 0) {
                
                char *exec_path = get_executable_path(pathes, cmd_args[0]);
                
                if (exec_path == NULL) {
                    error_code = -1;
                } else { 
                    char **args = split(red_args[1], " ");
                    error_code = redirect(args);
                    free_str_array(args);
                    if (error_code != -1) {
                        execvp(exec_path, cmd_args);
                    }
                }
                
                free_str_array(cmds);
                free_str_array(red_args);
                free_str_array(cmd_args);
                
                if (error_code == -1) {
                    write(STDERR_FILENO, ERROR_MSG, strlen(ERROR_MSG)); 
                    exit(1);
                }

                exit(0);
            } else if (error_code == -1) {
                write(STDERR_FILENO, ERROR_MSG, strlen(ERROR_MSG)); 
            }

            i++;
        }

        while (wait(NULL) > 0);

    }


    return 0; 
}