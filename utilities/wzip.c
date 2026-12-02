#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stdout, "wzip: file1 [file2 ...]\n");
        exit(1);
    }

    char last_char;
    int len;

    for (int i = 1; i < argc; i ++) {
        int fd = open(argv[i], O_RDONLY);
        if (fd == -1) {
            fprintf(stdout, "wzip: cannot open file.\n");
            exit(1);
        }

        struct stat sb;
        if (fstat(fd, &sb) == -1) {
            perror("Error getting file size");
            close(fd);
            return EXIT_FAILURE;
        }


        char *file_in_memory = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
        if (file_in_memory == MAP_FAILED) {
            perror("Error mapping file");
            close(fd);
            return EXIT_FAILURE;
        }

        close(fd);

        if (i == 1) {
            last_char = file_in_memory[0];
            len = 0;
        }

        for (int j = 0; j < sb.st_size; j++) {
            len += (file_in_memory[j] == last_char);
            if (file_in_memory[j] != last_char) {
                fwrite(&len, 1, 4, stdout);
                printf("%c", last_char);
                len = 1;
                last_char = file_in_memory[j];
            }
        }

        if (munmap(file_in_memory, sb.st_size) == -1) {
            perror("munmap failed");
            return 1;
        }
    }

    fwrite(&len, 1, 4, stdout);
    printf("%c", last_char);


    return 0;
}