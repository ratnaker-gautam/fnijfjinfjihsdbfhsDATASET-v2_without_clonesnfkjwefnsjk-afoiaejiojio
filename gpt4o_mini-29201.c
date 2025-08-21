//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256
#define SANITIZED_BUFFER_SIZE 128

// Function to sanitize user input
void sanitize_input(const char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < SANITIZED_BUFFER_SIZE - 1; i++) {
        // Only allow alphanumeric characters and a limited set of special characters
        if (isalnum((unsigned char)input[i]) || input[i] == '_' || input[i] == '-') {
            sanitized[j++] = input[i];
        }
        // Prevent buffer overflow
        if (j >= SANITIZED_BUFFER_SIZE - 1) {
            break;
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

int main() {
    char input[BUFFER_SIZE];
    char sanitized[SANITIZED_BUFFER_SIZE];

    printf("Welcome to the Input Sanitizer!\n");
    printf("Please enter a string (up to %d characters): ", BUFFER_SIZE - 1);
    
    // Getting user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character if it's there
        input[strcspn(input, "\n")] = '\0';

        // Sanitize the input
        sanitize_input(input, sanitized);

        // Display the results
        printf("Original Input: %s\n", input);
        printf("Sanitized Input: %s\n", sanitized);
    } else {
        fprintf(stderr, "Error reading input!\n");
        return EXIT_FAILURE;
    }

    // Additional Demonstration: Safely using the sanitized input
    printf("\nDemonstration of using the sanitized input in a controlled manner:\n");
    printf("Your sanitized input can safely be used as a filename, user identifier, etc.\n");

    // For a practical example, let's create a file with the sanitized name
    char filename[SANITIZED_BUFFER_SIZE + 10]; // Additional space for the file extension
    snprintf(filename, sizeof(filename), "%s.txt", sanitized);

    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        fprintf(file, "This file was created using sanitized input: %s\n", sanitized);
        fclose(file);
        printf("File '%s' created successfully!\n", filename);
    } else {
        fprintf(stderr, "Error creating file '%s'\n", filename);
    }

    printf("Thank you for using the Input Sanitizer!\n");
    return EXIT_SUCCESS;
}