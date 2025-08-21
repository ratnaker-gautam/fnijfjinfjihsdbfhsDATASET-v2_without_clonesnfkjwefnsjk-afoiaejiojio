//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

// Function to remove non-alphanumeric characters and convert to lower case
void preprocessString(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            output[j++] = tolower(input[i]); // Add character after conversion
        }
    }
    output[j] = '\0'; // Null-terminate the processed string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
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

// Function to display result
void displayResult(const char *input) {
    char processed[MAX_LEN];
    preprocessString(input, processed);
    
    if (isPalindrome(processed)) {
        printf("The phrase '%s' is a palindrome.\n", input);
    } else {
        printf("The phrase '%s' is not a palindrome.\n", input);
    }
}

// Main function to drive the program
int main() {
    char input[MAX_LEN];
    
    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string or phrase (max %d characters):\n", MAX_LEN - 1);
    
    // Read input from user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove trailing newline
        displayResult(input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}