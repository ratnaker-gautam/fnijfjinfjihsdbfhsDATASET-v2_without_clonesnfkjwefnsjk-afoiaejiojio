//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256 // Define a maximum length for input strings

// Function to convert the string to lowercase and remove non-alphabetic characters.
char* preprocess_input(const char* input) {
    char* clean_input = (char*)malloc(MAX_LENGTH * sizeof(char));
    if (!clean_input) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    int j = 0; // Index for clean_input
    for (int i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) { // Check for alphabetic characters
            clean_input[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    clean_input[j] = '\0'; // Null terminate the cleaned input
    return clean_input; // Return the cleaned input string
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
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to check if it is a palindrome:\n");
    
    // Read input safely
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character from fgets, if present
    input[strcspn(input, "\n")] = 0;

    // Preprocess the input
    char* clean_input = preprocess_input(input);
    
    // Check if the processed input is a palindrome
    if (is_palindrome(clean_input)) {
        printf("\"%s\" is a palindrome.\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    // Free allocated memory
    free(clean_input);
    return EXIT_SUCCESS;
}