#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stdout, "wunzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {

        FILE *f = fopen(argv[i], "r");
        if (f == NULL) {
            fprintf(stdout, "wunzip: cannot open file.\n");
            exit(1);
        }

        int len;
        char ch;

        while (fread(&len, sizeof(int), 1, f) == 1) {
            if (fread(&ch, 1, 1, f) != 1) {
                fprintf(stderr, "wunzip: error");
                exit(1);
            }

            for (int j = 0; j < len; j++) {
                printf("%c", ch);
            }
        }

        fclose(f);
    }

    return 0;
}