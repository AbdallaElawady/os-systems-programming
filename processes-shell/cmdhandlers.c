#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "cmdhandlers.h"
#include "arrayutils.h"

int exit_handler(char **args) {
    if (count_str_array(args) != 1) {
        return -1;
    }

    exit(0);
}

int cd_handler(char **args) {
    if (count_str_array(args) != 2) {
        return -1;
    }

    if (chdir(args[1]) != 0) {
        return -1;
    }

    return 0;
}

int add_path(struct path_t *pathes, char *path) {
    free_str_array(pathes->envp);
    pathes->count = 0;

    pathes->envp = (char**)malloc(2 * sizeof(char*));
    if (pathes->envp == NULL) {
        return -1;
    }

    pathes->envp[0] = strdup(path);
    if (pathes->envp[0] == NULL) {
        free(pathes->envp);
        return -1;
    }

    pathes->envp[1] = NULL;
    pathes->count = 1;

    return 0;
}

int path_handler(struct path_t *pathes, char **args) {
    free_str_array(pathes->envp);
    pathes->count = 0;
;
    int pathes_cnt = count_str_array(args);
    

    pathes->envp = (char**)malloc((pathes_cnt + 1) * sizeof(char*));
    if (pathes->envp == NULL) {
        return -1;
    }

    for (int i = 0; i < pathes_cnt; i++) {
        pathes->envp[pathes->count] = strdup(args[i]);
        if (pathes->envp[pathes->count] == NULL) {
            free_str_array(pathes->envp);
            return -1;
        }
        pathes->count++;
    }

    pathes->envp[pathes->count] = NULL;

    return 0;
}