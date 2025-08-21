//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_SANITIZED_SIZE 256
#define NUM_SAMPLES 10

// Function to sanitize the input string
void sanitize_input(const char *input, char *sanitized_output) {
    int index = 0;

    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0' && index < MAX_SANITIZED_SIZE - 1; i++) {
        char ch = input[i];

        // Check if the character is alphanumeric or a space
        if (isalnum(ch) || isspace(ch)) {
            sanitized_output[index++] = ch;
        }
    }

    // Null-terminate the sanitized output
    sanitized_output[index] = '\0';
}

// Function to generate random test samples
void generate_samples(char samples[NUM_SAMPLES][MAX_INPUT_SIZE]) {
    const char *sample_input[NUM_SAMPLES] = {
        "Hello, World!",
        "C programming is fun! #2023",
        "Clean Input @ 100%",
        "Valid input: 12345",
        "Invalid input! $&*()",
        "<script>alert('hack')</script>",
        "Normal string with spaces    ",
        "Gr33t1ngs from C! :)",
        "New_line:\n should be ignored.",
        "C&C: Command and Control?"
    };

    for (int i = 0; i < NUM_SAMPLES; i++) {
        strncpy(samples[i], sample_input[i], MAX_INPUT_SIZE);
        samples[i][MAX_INPUT_SIZE - 1] = '\0'; // Ensuring null termination
    }
}

// Main function
int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized_output[MAX_SANITIZED_SIZE];
    char samples[NUM_SAMPLES][MAX_INPUT_SIZE];

    // Generate test samples
    generate_samples(samples);

    printf("C Input Sanitizer\n");
    printf("===================\n\n");

    // Run the sanitizer on sample inputs
    for (int i = 0; i < NUM_SAMPLES; i++) {
        printf("Original Input: \"%s\"\n", samples[i]);
        sanitize_input(samples[i], sanitized_output);
        printf("Sanitized Output: \"%s\"\n", sanitized_output);
        printf("-------------------------\n");
    }

    // Take user input for sanitization
    printf("Enter a string to sanitize (max %d characters): ", MAX_INPUT_SIZE-1);
    if (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        // Remove trailing newline character if present
        input[strcspn(input, "\n")] = 0;
        
        // Sanitize the user input
        sanitize_input(input, sanitized_output);
        printf("Sanitized User Input: \"%s\"\n", sanitized_output);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}