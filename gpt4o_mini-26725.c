//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function prototypes
void sanitize_input(char *input);
void strip_whitespace(char *input);
void to_lowercase(char *input);
void print_sanitized_result(const char *input);

// A chill little program to sanitize user input
int main() {
    char user_input[MAX_INPUT_SIZE];

    printf("Hey there! Welcome to the Input Sanitizer. 😄\n");
    printf("Please enter some text, and we'll clean it up for you!\n");

    // Getting user input
    printf("Your input: ");
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove the newline character at the end of the input if it's there
        user_input[strcspn(user_input, "\n")] = '\0';

        // Sanitize the input
        sanitize_input(user_input);
    } else {
        printf("Oops! Something went wrong while getting your input. Please try again.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to sanitize the user input
void sanitize_input(char *input) {
    printf("Sanitizing your input... 🧼\n");
    
    // Stripping whitespaces
    strip_whitespace(input);
    
    // Converting to lowercase
    to_lowercase(input);

    // Print the result
    print_sanitized_result(input);
}

// Function to remove unnecessary whitespace
void strip_whitespace(char *input) {
    char *src = input, *dst = input;

    while (*src) {
        // Only copy non-whitespace characters
        if (!isspace((unsigned char)*src)) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0'; // Null-terminate the string
}

// Function to convert string to lowercase
void to_lowercase(char *input) {
    for (int i = 0; input[i]; i++) {
        input[i] = tolower((unsigned char)input[i]);
    }
}

// Function to print the sanitized result
void print_sanitized_result(const char *input) {
    printf("Here's your sanitized input: \"%s\"\n", input);
    printf("Thanks for playing! Have a great day! ✌️\n");
}