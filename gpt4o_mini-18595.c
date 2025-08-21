//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"

void sanitize_input(const char *input, char *output) {
    int j = 0; // Index for output string

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_SIZE - 1; i++) {
        if (strchr(ALLOWED_CHARS, input[i]) != NULL) {
            // Copy allowed character to output
            output[j++] = input[i];
        }
    }

    output[j] = '\0'; // Null-terminate the sanitized string
}

void prompt_for_input(char *buffer, size_t size) {
    printf("Enter your input (Max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        printf("Error reading input!\n");
        exit(EXIT_FAILURE);
    }
}

void input_loop() {
    char raw_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    printf("Welcome to the Friendly Input Sanitizer!\n");
    printf("We ensure your input is squeaky clean! 🌟\n");

    while (1) {
        prompt_for_input(raw_input, sizeof(raw_input));

        if (strcmp(raw_input, "exit") == 0) {
            printf("Exiting the Friendly Input Sanitizer. Goodbye! ✌️\n");
            break;
        }

        sanitize_input(raw_input, sanitized_input);
        printf("Sanitized Input: %s\n", sanitized_input);
    }
}

int main() {
    input_loop();
    return 0;
}