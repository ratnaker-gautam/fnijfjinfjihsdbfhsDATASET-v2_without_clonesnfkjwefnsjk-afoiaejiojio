//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Ignore non-alphanumeric characters
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        while (left < right && !isalnum(str[right])) {
            right--;
        }

        // Convert to lowercase for case insensitive comparison
        if (tolower(str[left]) != tolower(str[right])) {
            return 0;
        }
        left++;
        right--;
    }

    return 1;
}

// Function to trim new line characters from the input
void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main() {
    char *input = NULL;
    size_t size = 0;
    int continueChecking = 1;

    printf("Welcome to the C Palindrome Checker!\n");

    // Main loop for user interaction
    while (continueChecking) {
        printf("\nPlease enter a string (or type 'exit' to quit): ");
        
        fgets(input, size, stdin);
        
        // Check for memory allocation
        if (!input) {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }
        
        trimNewline(input); // Remove newline character

        // Check if user wants to exit
        if (strcmp(input, "exit") == 0) {
            continueChecking = 0;
            continue;
        }

        // Check if the string is a palindrome
        if (isPalindrome(input)) {
            printf("\"%s\" is a palindrome.\n", input);
        } else {
            printf("\"%s\" is not a palindrome.\n", input);
        }
        
        // Reallocate memory for next input
        input = NULL;  // Reset input for reallocation
        size = 256;    // Set a reasonable size to start with
        input = (char *)malloc(size * sizeof(char));
        if (!input) {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }
    }

    // Free allocated memory
    free(input);
    printf("Thank you for using the Palindrome Checker. Goodbye!\n");
    return 0;
}