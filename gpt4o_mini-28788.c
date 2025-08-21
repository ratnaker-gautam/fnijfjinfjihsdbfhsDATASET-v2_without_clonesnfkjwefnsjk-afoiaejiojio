//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to convert a string to lowercase and remove non-alphanumeric characters
void preprocessString(const char *input, char *processed) {
    int j = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            processed[j++] = tolower(input[i]);
        }
    }
    processed[j] = '\0'; // Null-terminate the processed string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function to run the palindrome checker
int main() {
    char input[MAX_LENGTH];
    char processed[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (max %d characters):\n", MAX_LENGTH - 1);
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        // Process the input string
        preprocessString(input, processed);

        // Check if the processed string is a palindrome
        if (isPalindrome(processed)) {
            printf("The string \"%s\" is a palindrome!\n", input);
        } else {
            printf("The string \"%s\" is not a palindrome.\n", input);
        }
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}