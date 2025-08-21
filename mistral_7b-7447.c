//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_INPUT_SIZE 1024
#define SANITIZED_FILE "sanitized.txt"

void sanitize_input(char *input) {
    int i, len = strlen(input);
    for (i = 0; i < len; i++) {
        if ((input[i] < ' ' || input[i] > '~') && input[i] != ':' && input[i] != '.' && input[i] != '/') {
            input[i] = '_';
        }
    }
    input[len] = '\0';
}

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE];
    int fd_input, fd_output, len;

    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    fd_input = open(argv[1], O_RDONLY);
    if (fd_input == -1) {
        perror("Error opening input file");
        exit(1);
    }

    memset(input, 0, MAX_INPUT_SIZE);
    len = read(fd_input, input, MAX_INPUT_SIZE - 1);
    close(fd_input);

    if (len < 0) {
        perror("Error reading from input file");
        exit(1);
    }

    sanitize_input(input);

    fd_output = open(SANITIZED_FILE, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_output == -1) {
        perror("Error creating output file");
        exit(1);
    }

    len = write(fd_output, input, strlen(input));
    if (len < 0) {
        perror("Error writing to output file");
        exit(1);
    }

    close(fd_output);

    printf("Input sanitized and saved to %s\n", SANITIZED_FILE);

    return 0;
}