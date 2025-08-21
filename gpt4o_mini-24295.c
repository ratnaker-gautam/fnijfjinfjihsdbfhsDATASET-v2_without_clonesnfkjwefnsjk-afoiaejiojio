//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define SAFE_STRING_LENGTH 128

// Function to remove potential injection characters
void sanitize_input(const char *input, char *output) {
    size_t j = 0;
    for (size_t i = 0; i < strlen(input) && j < SAFE_STRING_LENGTH - 1; i++) {
        if (isalnum(input[i]) || isspace(input[i]) || strchr("_-.", input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';
}

// Futuristic UI for input collection
void futuristic_ui() {
    printf("Welcome to the Quantum Input Sanitizer 3000\n");
    printf("--------------------------------------------------\n");
    printf("Please enter your data (max %d characters): \n", MAX_INPUT_LENGTH);
}

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_output[SAFE_STRING_LENGTH];

    futuristic_ui();

    // Capture user input
    if (fgets(user_input, sizeof(user_input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character from the end of user input
    user_input[strcspn(user_input, "\n")] = 0;

    // Sanitize the input
    sanitize_input(user_input, sanitized_output);

    // Output the sanitized result
    printf("Sanitized output: \"%s\"\n", sanitized_output);
    
    // Additional log section: futuristic log analysis
    printf("--------------------------------------------------\n");
    printf("Log Summary:\n");
    printf("Original Input Length: %lu\n", strlen(user_input));
    printf("Sanitized Output Length: %lu\n", strlen(sanitized_output));
    
    if (strcmp(user_input, sanitized_output) != 0) {
        printf("Notice: Input contained unsafe characters and was sanitized.\n");
    } else {
        printf("All characters of input were deemed safe.\n");
    }
    
    printf("--------------------------------------------------\n");
    printf("Thank you for using the Quantum Input Sanitizer 3000. \n");
    return EXIT_SUCCESS;
}