#include <stdlib.h>
#include "arrayutils.h"

void free_str_array(char **args) {
    if (args == NULL) return;
    int i = 0;
    while (args[i] != NULL) {
        free(args[i++]);
    }

    free(args);
}

int count_str_array(char** args) {
    if (args == NULL) return 0;

    int count = 0;
    while (args[count] != NULL) {
        count++;
    }
    return count;
}