//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BLOCK_SIZE 512
#define FILE_IN "input.txt"
#define FILE_OUT "output.txt"

int main() {
    int fd_in, fd_out, i, j;
    char in_buf[BLOCK_SIZE], out_buf[BLOCK_SIZE];
    char *magic = "Ken Thompson's File Magic";
    struct stat file_stat;

    fd_in = open(FILE_IN, O_RDONLY);
    if (fd_in == -1) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    fd_out = open(FILE_OUT, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_out == -1) {
        perror("Error opening output file");
        close(fd_in);
        exit(EXIT_FAILURE);
    }

    fstat(fd_in, &file_stat);

    while (read(fd_in, in_buf, BLOCK_SIZE) > 0) {
        for (i = 0; i < BLOCK_SIZE; i++) {
            if (i >= file_stat.st_size)
                break;
            if (in_buf[i] == 'a') {
                for (j = 0; j < strlen(magic); j++)
                    out_buf[i] ^= magic[j];
            }
            out_buf[i] = in_buf[i];
        }

        write(fd_out, out_buf, BLOCK_SIZE);
    }

    close(fd_in);
    close(fd_out);

    printf("File processing completed.\n");
    return EXIT_SUCCESS;
}