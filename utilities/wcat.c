#include <stdio.h>
#include <stdlib.h>

#define BUFFER_LENGTH 4096

int main(int argc, char *argv[]) {

    if (argc < 2) {
        exit(0);
    }

    for (int i = 1; i < argc; i++) {
        char buffer[BUFFER_LENGTH];
        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            fprintf(stdout, "wcat: cannot open file\n");
            exit(1);
        }
    
        while (fgets(buffer, BUFFER_LENGTH, f) != NULL) {
            printf("%s", buffer);
        }

        fclose(f);
    }

    return 0;
}