//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

// Function to clean the input string
void cleanString(char *str, char *cleaned) {
    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (isalnum(str[i])) {  // Check if the character is alphanumeric
            cleaned[j++] = tolower(str[i]);  // Convert to lowercase
        }
    }
    cleaned[j] = '\0';  // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(char *cleaned) {
    int len = strlen(cleaned);
    for (int i = 0; i < len / 2; i++) {
        if (cleaned[i] != cleaned[len - 1 - i]) {
            return 0;  // Not a palindrome
        }
    }
    return 1;  // Is a palindrome
}

// Function to display the result
void displayResult(int result) {
    if (result) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
}

// Main function to get user input and run the palindrome checker
int main() {
    char input[MAX_LEN];
    char cleaned[MAX_LEN];

    printf("Enter a string to check if it's a palindrome: ");
    if (fgets(input, MAX_LEN, stdin) != NULL) {
        // Remove newline character from input if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        cleanString(input, cleaned);  // Clean the input
        int result = isPalindrome(cleaned);  // Check for palindrome
        displayResult(result);  // Display the result
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}