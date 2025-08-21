//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_SIZE 1024
#define USER_INPUT_SIZE 128

void sanitize_input(char *input) {
    int i, j;
    for (i = 0; i < strlen(input); i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            continue;
        } else if (input[i] >= 'a' && input[i] <= 'z') {
            continue;
        } else if (input[i] >= '0' && input[i] <= '9') {
            continue;
        } else if (input[i] == ' ' || input[i] == '\t') {
            continue;
        } else if (input[i] == '_') {
            continue;
        } else if (input[i] == '.') {
            continue;
        } else if (input[i] == '-') {
            continue;
        } else if (input[i] == '+') {
            continue;
        } else {
            for (j = 0; j < strlen(input); j++) {
                if (input[i] == input[j] && i != j) {
                    input[i] = '\0';
                    printf("Error: Input contains duplicate characters.\n");
                    exit(EXIT_FAILURE);
                }
            }
            input[i] = '\0';
            printf("Error: Input contains invalid character '%c'.\n", input[i]);
            exit(EXIT_FAILURE);
        }
    }
}

int main() {
    char user_input[USER_INPUT_SIZE];
    char filename[MAX_SIZE];
    int fd;

    printf("Enter a filename: ");
    fgets(user_input, USER_INPUT_SIZE, stdin);
    sanitize_input(user_input);
    strcpy(filename, "./");
    strcat(filename, user_input);

    if ((fd = open(filename, O_RDONLY)) == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, MAX_SIZE)) > 0) {
        write(STDOUT_FILENO, buffer, bytes_read);
    }

    close(fd);
    return EXIT_SUCCESS;
}