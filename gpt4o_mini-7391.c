//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Constants
#define MAX_INPUT_SIZE 256

// Function prototypes
void sanitize_input(char *input, char *cleaned);
bool is_safe_character(char c);

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    // Greet the user with a whimsical tone
    printf("Ahoy, brave traveler of the digital realm!\n");
    printf("Your mission, should you choose to accept it, is to enter a string that befits a noble quest.\n");
    printf("But beware, for malice lurks in the shadows of the unsanitized input!\n\n");

    // Prompt user for input
    printf("Enter your string here (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets(user_input, MAX_INPUT_SIZE, stdin);
    
    // Remove newline character from fgets
    user_input[strcspn(user_input, "\n")] = 0;

    // Sanitize the input
    sanitize_input(user_input, sanitized_input);

    // Display the sanitized input
    printf("\nBehold! The armor of cleanliness has embraced your input:\n");
    printf("%s\n", sanitized_input);

    return 0;
}

// Function to sanitize input, removing unsafe characters
void sanitize_input(char *input, char *cleaned) {
    int index = 0;
    
    // Iterate through each character in the input
    while (*input) {
        // Check if the character is safe
        if (is_safe_character(*input)) {
            cleaned[index++] = *input; // Add to cleaned string
        } else {
            // Logging the evildoer character
            printf("Warning: '0x%02x' is banished for being unsafe!\n", (unsigned char)*input);
        }
        input++;
    }
    
    cleaned[index] = '\0'; // Null-terminate the cleaned string
}

// Function to determine if a character is safe
bool is_safe_character(char c) {
    // Allow only alphanumeric characters and a few safe symbols
    return (isalnum(c) || c == ' ' || c == '.' || c == ',' || c == '_');
}