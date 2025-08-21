//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to clean the input string
void cleanString(char *input, char *cleaned) {
    int j = 0; // Index for cleaned string
    for (int i = 0; i < strlen(input); i++) {
        char ch = input[i];
        // Check if the character is alphanumeric
        if (isalnum(ch)) {
            // Convert to lowercase and append to cleaned string
            cleaned[j++] = tolower(ch);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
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

// Main function
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("You can check if a word or phrase is a palindrome.\n");
    printf("Please enter a word or phrase (Type 'exit' to quit): \n");

    while (1) {
        // Get user input
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove trailing newline
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Check for exit condition
        if (strcasecmp(input, "exit") == 0) {
            printf("Thank you for using the Palindrome Checker!\n");
            break;
        }

        // Clean the input string
        cleanString(input, cleaned);
        printf("Cleaned string for checking: %s\n", cleaned);

        // Check if it's a palindrome
        if (isPalindrome(cleaned)) {
            printf("\"%s\" is a palindrome! 🎉\n", input);
        } else {
            printf("\"%s\" is NOT a palindrome. 😞\n", input);
        }
        printf("\n");
    }

    return 0;
}