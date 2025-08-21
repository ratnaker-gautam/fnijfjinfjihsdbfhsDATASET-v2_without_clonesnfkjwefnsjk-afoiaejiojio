//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize the user input
void sanitize_input(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Check if the character is alphanumeric or a space
        if (isalnum(input[i]) || isspace(input[i])) {
            output[j++] = input[i];
        } else {
            // If it's not a safe character, replace with a question mark
            output[j++] = '?';
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    printf("🎉 Welcome to the Surprising User Input Sanitizer! 🎉\n");
    printf("Please enter a string (max %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Get user input
    if (fgets(user_input, MAX_INPUT_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error reading input!\n");
        return EXIT_FAILURE;
    }

    // Remove newline character if present
    size_t len = strlen(user_input);
    if (len > 0 && user_input[len - 1] == '\n') {
        user_input[len - 1] = '\0';
    }

    printf("You entered: '%s'\n", user_input);

    // Sanitize the input
    sanitize_input(user_input, sanitized_input);
    
    // Display the sanitized input
    printf("🌟 Sanitized input: '%s'\n", sanitized_input);

    // Wow! Let's pretend we save it to a "database"
    FILE *file = fopen("sanitized_input.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file to write!\n");
        return EXIT_FAILURE;
    }
    
    fprintf(file, "%s\n", sanitized_input);
    fclose(file);
    
    printf("🎈 Your sanitized input has been saved to 'sanitized_input.txt'! 🎈\n");

    return EXIT_SUCCESS;
}