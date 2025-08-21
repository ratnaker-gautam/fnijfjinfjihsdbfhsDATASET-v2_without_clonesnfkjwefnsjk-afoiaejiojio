//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define SANITIZED_BUFFER_SIZE 256

char sanitized_buffer[SANITIZED_BUFFER_SIZE];

int get_input_with_sanitization(char *input) {
    int i = 0;
    char c;

    printf("Enter your input (max %d characters): ", MAX_LINE_LENGTH);

    for (i = 0; i < SANITIZED_BUFFER_SIZE - 1; i++) {
        c = getchar();

        if (c == '\n') {
            input[i] = '\0';
            break;
        }

        if (i > 0 && (isspace(c) || isalnum(c) || c == '.' || c == '_' || c == '-')) {
            input[i] = c;
        } else if (i == 0 && c != '\n') {
            ungetc(c, stdin);
            printf("Invalid character. Please enter a valid character.\n");
            return 0;
        }
    }

    strncpy(sanitized_buffer, input, SANITIZED_BUFFER_SIZE - 1);
    sanitized_buffer[SANITIZED_BUFFER_SIZE - 1] = '\0';

    return 1;
}

int main(int argc, char **argv) {
    char input[MAX_LINE_LENGTH];
    int is_valid_input = 0;

    while (!is_valid_input) {
        is_valid_input = get_input_with_sanitization(input);

        if (is_valid_input) {
            int fd = open(sanitized_buffer, O_RDONLY);

            if (fd < 0) {
                perror("Error opening file");
                printf("Invalid file name. Please enter a valid file name.\n");
                is_valid_input = 0;
            } else {
                close(fd);
                printf("File %s opened successfully.\n", sanitized_buffer);
            }
        }
    }

    return 0;
}