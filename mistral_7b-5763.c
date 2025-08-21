//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 100

// Safe strcpy function that checks the length of the source string and the destination string before copying
void safe_strcpy(char *dest, const char *src) {
    int dest_len = strlen(dest);
    int src_len = strlen(src);

    if ((dest_len + src_len) > MAX_INPUT_LENGTH) {
        fprintf(stderr, "Error: Input size exceeds maximum allowed input size\n");
        exit(EXIT_FAILURE);
    }

    strcpy(dest, src);
}

// Safe fgets function that checks the length of the input string before reading
void safe_fgets(char *dest, int size, FILE *stream) {
    int chars_read = fgets(dest, size, stream);

    if (chars_read != NULL) {
        size--; // subtract 1 for the null terminator
        int len = strlen(dest);

        if (len >= size) {
            dest[size - 1] = '\0'; // replace the last character with null terminator
            fprintf(stderr, "Error: Input size exceeds the allocated size\n");
            exit(EXIT_FAILURE);
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char command[MAX_INPUT_LENGTH];

    printf("Enter a command: ");

    // Use safe_fgets to read user input into the input buffer
    safe_fgets(input, MAX_INPUT_LENGTH, stdin);

    // Use safe_strcpy to copy the input to the command buffer, after sanitizing it
    int input_len = strlen(input);

    if (input_len > 0 && input[input_len - 1] == '\n') { // remove newline character if present
        input[input_len - 1] = '\0';
    }

    // Sanitize the user input by removing any potential malicious characters
    for (int i = 0; i < input_len; i++) {
        if (input[i] < ' ' || input[i] > '~') {
            input[i] = '\0';
        }
    }

    safe_strcpy(command, input);

    // Perform some action based on the command
    if (strcmp(command, "echo") == 0) {
        printf("You entered: %s\n", command);
    } else if (strcmp(command, "exit") == 0) {
        exit(EXIT_SUCCESS);
    } else {
        printf("Invalid command: %s\n", command);
    }

    return 0;
}