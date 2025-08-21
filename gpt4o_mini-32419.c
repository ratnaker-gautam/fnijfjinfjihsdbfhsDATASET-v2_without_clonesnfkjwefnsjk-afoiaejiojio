//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function Prototypes
void to_lowercase(char *str);
void normalize_string(const char *input, char *output);
int is_palindrome(const char *str);
void get_input(char *buffer, size_t size);

int main() {
    char input[MAX_LENGTH];
    char normalized[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string to check if it's a palindrome:\n");

    get_input(input, sizeof(input));
    normalize_string(input, normalized);

    if (is_palindrome(normalized)) {
        printf("The input string is a palindrome!\n");
    } else {
        printf("The input string is NOT a palindrome!\n");
    }

    return 0;
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to normalize the string: Remove spaces and punctuation
void normalize_string(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if (isalnum((unsigned char)input[i])) {
            output[j++] = tolower((unsigned char)input[i]);
        }
    }
    output[j] = '\0'; // Null-terminate the normalized string
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to safely get input from users
void get_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
    
    // Remove the newline character if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}