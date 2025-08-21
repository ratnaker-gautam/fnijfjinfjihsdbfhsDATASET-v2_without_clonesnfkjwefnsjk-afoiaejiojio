//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_BUFFER_SIZE 1024
#define KEY 3

void encrypt_file(char *input_file, char *output_file) {
    int fd_input, fd_output;
    char buffer[MAX_BUFFER_SIZE];

    fd_input = open(input_file, O_RDONLY);
    fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd_input < 0 || fd_output < 0) {
        perror("Error opening files.");
        exit(1);
    }

    while (read(fd_input, buffer, MAX_BUFFER_SIZE)) {
        for (int i = 0; buffer[i]; i++) {
            if (isalpha(buffer[i])) {
                if (isupper(buffer[i])) {
                    buffer[i] = (char)(((int)buffer[i] + KEY - 65) % 26 + 65);
                } else {
                    buffer[i] = (char)(((int)buffer[i] + KEY - 97) % 26 + 97);
                }
            }
        }
        write(fd_output, buffer, strlen(buffer));
    }

    close(fd_input);
    close(fd_output);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    encrypt_file(argv[1], argv[2]);

    return 0;
}