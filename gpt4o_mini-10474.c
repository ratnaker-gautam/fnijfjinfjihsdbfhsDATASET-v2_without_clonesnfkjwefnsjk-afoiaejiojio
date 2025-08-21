//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to strip unwanted characters and convert to lower case
char* clean_input(const char* input) {
    int length = strlen(input);
    char* cleaned = (char*)malloc(MAX_LENGTH * sizeof(char));
    if (!cleaned) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    int index = 0;
    for (int i = 0; i < length; i++) {
        if (isalnum(input[i])) { // Check for alphanumeric characters
            cleaned[index++] = tolower(input[i]); // Convert to lower case
        }
    }
    cleaned[index] = '\0'; // Null-terminate the string
    return cleaned;
}

// Function to check if a string is a palindrome
int is_palindrome(const char* str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        if (str[start] != str[end]) {
            return 0; // Not a palindrome
        }
        start++;
        end--;
    }
    return 1; // It's a palindrome
}

// Function to read a line of input from the user
void read_input(char* buffer, size_t size) {
    printf("Enter text to check if it's a palindrome: ");
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }

    // Remove newline character from input
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
}

// Main function
int main() {
    char input[MAX_LENGTH];
    
    // Read user input
    read_input(input, MAX_LENGTH);
    
    // Clean the input
    char* cleaned_input = clean_input(input);
    
    // Check if cleaned input is a palindrome
    if (is_palindrome(cleaned_input)) {
        printf("'%s' is a palindrome.\n", input);
    } else {
        printf("'%s' is not a palindrome.\n", input);
    }
    
    // Free allocated memory
    free(cleaned_input);
    
    return 0;
}