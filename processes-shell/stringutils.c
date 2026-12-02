#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stringutils.h"
#include "arrayutils.h"


int count_char(char *str, char *sep) {
    if (str == NULL || sep == NULL || sep[0] == '\0') { 
        return 0;
    }

    int count = 0;
    char target = sep[0];

    while (strchr(str, target) != NULL) {
        count++;
        str++;
    }

    return count;
}

char** split(char *str, char *sep) {
    if (str == NULL) {
        return NULL;
    }

    size_t size = count_char(str, sep) + 1;
    char **res = (char **) malloc(sizeof(char *) * (size + 1));
    if (!res) {
        return NULL;
    }

    char *str_cpy = strdup(str);
    if (str_cpy == NULL) {
        free(res);
        return NULL;
    }
    char *to_free = str_cpy;

    char *token;
    int i = 0;


    while ((token = strsep(&str_cpy, sep)) != NULL) {
        res[i] = strdup(token);
        if (res[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(res[j]);
            }
            free(res);
            free(to_free);
            return NULL;
        }

        i++;
    }

    res[i] = NULL;
    free(to_free);
    return res;
}

char* concat_str(char *str1, char *str2) {
    
    size_t len_sum = strlen(str1) + strlen(str2);
    char *res = (char *)malloc(sizeof(char) * (len_sum + 1));
    if (!res) {
        return NULL;
    }

    strncpy(res, str1, strlen(str1));
    res[strlen(str1)] = '\0';
    strcat(res, str2);

    return res;
}

void strtrim(char *str) {
    if (str == NULL || str[0] == '\0') return;
    size_t start = 0;
    size_t end = strlen(str) - 1;

    while (str[start] != '\0' && isspace(str[start]) != 0) {
        start++;
    }

    while (end >= start && isspace(str[end])) {
        end--;
    }

    int i;
    for (i = start; i <= end; i++) {
        str[i - start] = str[i];
    }

    str[i - start] = '\0';
}

void delete_additional_spaces(char *str) {
    if (str == NULL || str[0] == '\0') return;

    int front = 0;
    int back = 0;
    int in_space = 0;

    while (str[front] != '\0') {
        if (isspace(str[front])) {
            if (!in_space) {
                str[back++] = ' ';
                in_space = 1;
            } 
        } else {
            str[back++] = str[front];
            in_space = 0;
        }

        front++;
    }

    str[back] = '\0';
}

void clear_str(char *str) {
    if (str == NULL) {
        return;
    }
    strtrim(str);
    delete_additional_spaces(str);

    size_t len = strlen(str);
    if (len > 0 && str[strlen(str) - 1] == '&') {
        str[strlen(str) - 1] = '\0';
    }
}