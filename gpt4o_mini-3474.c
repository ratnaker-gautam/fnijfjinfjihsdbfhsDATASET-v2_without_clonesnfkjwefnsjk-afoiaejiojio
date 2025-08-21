//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_SANITIZED_LENGTH 256

// Function declarations
void to_lowercase(char *str);
int is_valid_char(char ch);
void sanitize_input(const char *input, char *sanitized_output);
void investigate(const char *input);

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_output[MAX_SANITIZED_LENGTH];

    printf("Ah, my dear Watson! We have a case to crack.\n");
    printf("Please provide the input for our investigation: ");
    
    // Get user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character if present
        user_input[strcspn(user_input, "\n")] = '\0';

        // Sanitize the input and investigate
        sanitize_input(user_input, sanitized_output);
        investigate(sanitized_output);
    } else {
        printf("Alas, I could not gather the information from you!\n");
    }

    return 0;
}

// Convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Check if a character is valid (alphanumeric or space)
int is_valid_char(char ch) {
    return isalnum((unsigned char)ch) || isspace((unsigned char)ch);
}

// Sanitize the user input
void sanitize_input(const char *input, char *sanitized_output) {
    size_t j = 0;

    // Iterate over each character in the input
    for (size_t i = 0; i < strlen(input) && j < MAX_SANITIZED_LENGTH - 1; i++) {
        if (is_valid_char(input[i])) {
            sanitized_output[j++] = input[i];
        }
    }
    
    sanitized_output[j] = '\0';  // Null-terminate the sanitized output
}

// Investigate the sanitized input
void investigate(const char *input) {
    printf("Aha! We have sanitized your input: \"%s\"\n", input);

    // Just a simple analysis for demonstration
    int char_count[26] = {0};  // Count of each letter

    // Count occurrences of each letter
    for (size_t i = 0; input[i]; i++) {
        if (isalpha((unsigned char)input[i])) {
            char_count[tolower((unsigned char)input[i]) - 'a']++;
        }
    }

    // Displaying the letter analysis results
    printf("Let us delve into the depths of this analysis:\n");
    printf("Letter Frequencies:\n");

    for (int i = 0; i < 26; i++) {
        if (char_count[i] > 0) {
            printf("Letter '%c': %d\n", i + 'a', char_count[i]);
        }
    }

    printf("Indeed, Watson! We have gleaned much from seemingly trivial input!\n");
}