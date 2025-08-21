//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define MAX_FILENAME_LENGTH 50

// Function to sanitize user input
void sanitize_input(char *input) {
    int length = strlen(input);
    if (length > MAX_INPUT_LENGTH) {
        printf("Input too long. Please enter a shorter input.\n");
        exit(1);
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(input[i]) &&!isdigit(input[i]) && input[i]!= '_') {
            printf("Invalid characters found in input. Please enter a valid input.\n");
            exit(1);
        }
    }
}

// Function to sanitize filename input
void sanitize_filename(char *filename) {
    int length = strlen(filename);
    if (length > MAX_FILENAME_LENGTH) {
        printf("Filename too long. Please enter a shorter filename.\n");
        exit(1);
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(filename[i]) &&!isdigit(filename[i]) && filename[i]!= '_') {
            printf("Invalid characters found in filename. Please enter a valid filename.\n");
            exit(1);
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char filename[MAX_FILENAME_LENGTH];

    // Prompt user for input
    printf("Enter some input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Sanitize input
    sanitize_input(input);

    // Prompt user for filename
    printf("Enter a filename: ");
    fgets(filename, MAX_FILENAME_LENGTH, stdin);

    // Sanitize filename
    sanitize_filename(filename);

    // Print sanitized input and filename
    printf("Sanitized input: %s\n", input);
    printf("Sanitized filename: %s\n", filename);

    return 0;
}