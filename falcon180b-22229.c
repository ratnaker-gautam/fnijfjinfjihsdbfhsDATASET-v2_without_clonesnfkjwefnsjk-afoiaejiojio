//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_INPUT_SIZE 1024

int main() {
    char input[MAX_INPUT_SIZE];
    int i, j;
    int is_valid_input = 0;

    printf("Enter a string: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Check for empty input
    if (input[0] == '\0') {
        printf("Error: Input cannot be empty.\n");
        return 1;
    }

    // Remove leading and trailing whitespaces
    for (i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            if (i == 0) {
                memmove(input, input + 1, strlen(input));
            } else if (i == strlen(input) - 1) {
                input[i] = '\0';
            } else {
                memmove(input + i, input + i + 1, strlen(input) - i - 1);
            }
        }
    }

    // Check for valid input
    for (i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i])) {
            printf("Error: Input contains invalid characters.\n");
            return 1;
        }
    }

    // Check for maximum input size
    if (strlen(input) > MAX_INPUT_SIZE - 1) {
        printf("Error: Input exceeds maximum size.\n");
        return 1;
    }

    printf("Input is valid.\n");
    return 0;
}