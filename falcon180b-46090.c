//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

int main() {
    char input[MAX_INPUT_LENGTH];

    // Prompt user for input
    printf("Enter some text: ");

    // Read user input
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Sanitize input
    sanitize(input);

    // Print sanitized input
    printf("Sanitized input: %s\n", input);

    return 0;
}

// Function to sanitize user input
void sanitize(char* input) {
    int i = 0;
    int j = 0;

    // Remove leading and trailing whitespace
    while (isspace(input[i])) {
        i++;
    }
    while (isspace(input[strlen(input) - 1])) {
        input[strlen(input) - 1] = '\0';
    }

    // Remove non-alphanumeric characters
    while (input[i]) {
        if (isalnum(input[i])) {
            input[j] = input[i];
            j++;
        }
        i++;
    }
    input[j] = '\0';
}