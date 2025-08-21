//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024
#define KEY 3

int main(int argc, char **argv) {
    int fd_in, fd_out;
    char buffer[BUFFER_SIZE];
    char encrypted_buffer[BUFFER_SIZE];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }

    fd_in = open(argv[1], O_RDONLY);
    if (fd_in == -1) {
        perror("Error opening input file");
        exit(1);
    }

    fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_out == -1) {
        perror("Error opening or creating output file");
        close(fd_in);
        exit(1);
    }

    while (read(fd_in, buffer, BUFFER_SIZE) > 0) {
        for (int i = 0; i < BUFFER_SIZE; i++) {
            if (isalpha(buffer[i])) {
                if (islower(buffer[i])) {
                    encrypted_buffer[i] = (char)(((int)buffer[i] + KEY - 'a') % 26 + 'a');
                } else {
                    encrypted_buffer[i] = (char)(((int)buffer[i] + KEY - 'A' + 26) % 26 + 'A');
                }
            } else {
                encrypted_buffer[i] = buffer[i];
            }
        }

        write(fd_out, encrypted_buffer, BUFFER_SIZE);
    }

    close(fd_in);
    close(fd_out);

    return 0;
}

/* vim: set expandtab tabstop=4 shiftwidth=4 */