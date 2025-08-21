//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_SANITIZED_SIZE 100

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE];
    char sanitized[MAX_SANITIZED_SIZE];

    // Get the input from the user.
    printf("Enter your input: ");
    fgets(input, sizeof(input), stdin);

    // Remove any trailing newline characters.
    if (strlen(input) > 0 && input[strlen(input) - 1] == '\n') {
        input[strlen(input) - 1] = '\0';
    }

    // Check for any invalid characters in the input.
    int i;
    for (i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (c < 'a' || c > 'z') {
            // Invalid character found!
            printf("Invalid character '%c' found in input.\n", c);
            return EXIT_FAILURE;
        }
    }

    // Obey the nonrepeating rule
    char last = '\0';
    for (i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (c == last) {
            printf("Repeating character '%c' found in input.\n", c);
            return EXIT_FAILURE;
        }
        last = c;
    }

    // Sanitize the input by removing any potential threats.
    memset(sanitized, 0, sizeof(sanitized));
    int j = 0;
    for (i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (c >= 'a' && c <= 'z') {
            sanitized[j++] = c;
        }
    }

    // Print the sanitized input.
    printf("Sanitized input: %s\n", sanitized);

    return EXIT_SUCCESS;
}