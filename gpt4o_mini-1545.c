//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to sanitize user input by removing unintended characters
void sanitize_input(char *input) {
    char sanitized[MAX_LENGTH];
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_LENGTH; i++) {
        // Accept only printable characters and avoid control characters
        if (isprint(input[i]) && !isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized string back to input
}

// Function to transform a string into a specific shape
void shape_shift(char *input) {
    int len = strlen(input);
    for (int i = 0; i < len; i++) {
        if (i % 2 == 0) {
            input[i] = toupper(input[i]); // Convert to uppercase
        } else {
            input[i] = tolower(input[i]); // Convert to lowercase
        }
    }
}

// Convert the text into a decorative border format
void print_decorative_border(const char *input) {
    int len = strlen(input);
    printf("\n+");
    for (int i = 0; i < len; i++) {
        printf("-");
    }
    printf("+\n| %s |\n+", input);
    for (int i = 0; i < len; i++) {
        printf("-");
    }
    printf("+\n");
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, sizeof(input), stdin); // Read user input

    // Sanitize input
    sanitize_input(input);
    printf("Sanitized Input: %s\n", input);

    // Shape shift the sanitized input
    shape_shift(input);
    printf("Shape Shifter Output: %s\n", input);

    // Print decorative border format around the transformed string
    print_decorative_border(input);

    // Exit program gracefully
    return 0;
}