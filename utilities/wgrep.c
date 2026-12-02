#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void grep_stream(FILE *f, const char *term) {
    char *lineptr = NULL;
    size_t line_length = 0;

    while (getline(&lineptr, &line_length, f) != -1) {
        if (strstr(lineptr, term) != NULL) {
            printf("%s", lineptr);
        }
    }

    free(lineptr);
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stdout, "wgrep: searchterm [file ...]\n");
        exit(1);
    }

    const char *search_term = argv[1];
    if (argc == 2) {
        grep_stream(stdin, search_term);
        exit(0);
    }

    for (int i = 2; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            fprintf(stdout, "wgrep: cannot open file\n");
            exit(1);
        }

        grep_stream(f, search_term);
        fclose(f);
    }

    return 0;
}