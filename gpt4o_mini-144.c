//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to clean and process the input string
char* process_input(const char* input) {
    int length = strlen(input);
    char* processed = (char*)malloc((length + 1) * sizeof(char));
    if (!processed) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    int j = 0;

    for (int i = 0; i < length; i++) {
        // Convert to lowercase and check for alphabetic characters
        if (isalpha(input[i])) {
            processed[j++] = tolower(input[i]);
        }
    }

    processed[j] = '\0'; // Null-terminate the processed string
    return processed;
}

// Function to check if a string is a palindrome
int is_palindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Main function to drive the program
int main() {
    // Buffer to store user input
    char input[256];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (up to 255 characters):\n");

    // Get user input
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character added by fgets
    input[strcspn(input, "\n")] = '\0';

    // Process the input to ignore non-alphabetic characters and case
    char* processed_str = process_input(input);

    // Check for palindrome
    if (is_palindrome(processed_str)) {
        printf("\"%s\" is a palindrome.\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    // Free allocated memory
    free(processed_str);
    printf("Thank you for using the Palindrome Checker!\n");

    return 0;
}