//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
char *get_input_string();
char *filter_string(const char *input);
int is_palindrome(const char *filtered);
void clean_buffer();

int main() {
    printf("=== Palindrome Detection: Galactic Edition ===\n");
    char *input_string = get_input_string();

    if (input_string == NULL) {
        printf("Error retrieving input. Exiting...\n");
        return 1;
    }

    char *filtered_string = filter_string(input_string);
    free(input_string);

    if (filtered_string == NULL) {
        printf("Error filtering input. Exiting...\n");
        return 1;
    }

    if (is_palindrome(filtered_string)) {
        printf("The filtered string is a palindrome! 🚀\n");
    } else {
        printf("The filtered string is not a palindrome. 🌌\n");
    }

    free(filtered_string);
    return 0;
}

// Function to get input string from the user
char *get_input_string() {
    printf("Enter a string to check for palindromic properties: ");
    clean_buffer();

    char *input_buffer = malloc(256);
    if (input_buffer == NULL) {
        return NULL; // Memory allocation failed
    }

    fgets(input_buffer, 256, stdin);
    input_buffer[strcspn(input_buffer, "\n")] = '\0'; // Remove newline character

    return input_buffer;
}

// Function to filter string by removing non-alphanumeric characters and converting to lowercase
char *filter_string(const char *input) {
    size_t length = strlen(input);
    char *filtered = malloc(length + 1); // Allocating maximum length of the filtered string

    if (filtered == NULL) {
        return NULL; // Memory allocation failed
    }

    size_t j = 0;
    for (size_t i = 0; i < length; i++) {
        if (isalnum((unsigned char)input[i])) { // Check if character is alphanumeric
            filtered[j++] = tolower((unsigned char)input[i]); // Convert to lowercase
        }
    }
    filtered[j] = '\0'; // Null-terminate the filtered string

    return filtered;
}

// Function to check if a string is a palindrome
int is_palindrome(const char *filtered) {
    size_t length = strlen(filtered);
    for (size_t i = 0; i < length / 2; i++) {
        if (filtered[i] != filtered[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to clear the input buffer
void clean_buffer() {
    while (getchar() != '\n'); // Discard till end-of-line
}