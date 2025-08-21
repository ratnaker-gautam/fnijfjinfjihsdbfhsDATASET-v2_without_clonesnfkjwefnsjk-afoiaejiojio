//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

int main() {
    char input[MAX_INPUT_SIZE];
    int i, j;

    printf("Welcome to the C User Input Sanitizer!\n");
    printf("Please enter your input:\n");

    // Read input from user
    if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
        printf("Error: Input too long.\n");
        exit(1);
    }

    // Remove leading/trailing whitespace
    for (i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
        }
    }

    // Remove non-alphanumeric characters
    for (i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i])) {
            input[i] = '\0';
        }
    }

    // Remove consecutive spaces
    for (i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            j = i + 1;
            while (j < strlen(input) && isspace(input[j])) {
                j++;
            }
            strcpy(input + i, input + j);
            i--;
        }
    }

    // Output sanitized input
    printf("Sanitized input: %s\n", input);

    return 0;
}