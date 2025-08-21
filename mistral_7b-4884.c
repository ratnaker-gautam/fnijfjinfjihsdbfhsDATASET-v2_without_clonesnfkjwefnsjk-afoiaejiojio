//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: secure
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int is_valid_input(char *input, int max_length) {
    int i = 0;
    int length = 0;

    // Check input length
    while (input[i] != '\0' && length < max_length) {
        length++;
        i++;
    }

    if (length > max_length) {
        return 0;
    }

    // Check input characters
    while (input[i] != '\0') {
        if (isalnum(input[i]) || input[i] == '_') {
            i++;
            continue;
        }

        // Special characters are not allowed
        if (!isspace(input[i]) && !isdigit(input[i]) && !isalpha(input[i]) && input[i] != '_') {
            return 0;
        }

        i++;
    }

    return 1;
}

int main() {
    char input[101];

    printf("Enter input (max 100 characters): ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from fgets input
    input[strcspn(input, "\n")] = '\0';

    if (is_valid_input(input, 100)) {
        printf("Input is valid.\n");
    } else {
        printf("Input is invalid.\n");
    }

    return 0;
}