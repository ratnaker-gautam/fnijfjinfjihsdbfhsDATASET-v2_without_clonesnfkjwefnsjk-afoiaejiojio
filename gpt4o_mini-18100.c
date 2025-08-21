//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to clean and process the input string
void cleanInput(const char *input, char *output) {
    int j = 0;
    for(int i = 0; input[i] != '\0'; i++) {
        // Check if the character is alphanumeric
        if (isalnum(input[i])) {
            // Convert to lowercase and store in output
            output[j++] = tolower(input[i]);
        }
    }
    output[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for(int i = 0; i < len / 2; i++) {
        if(str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("You can check if your favorite quotes or sentences are palindromes.\n");
    
    // Loop to allow multiple checks
    while (1) {
        printf("\nEnter a sentence (or type 'exit' to quit): ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Palindrome Checker. Goodbye!\n");
            break;
        }

        // Clean the input and process it
        cleanInput(input, cleaned);

        // Check if the cleaned string is a palindrome
        if (isPalindrome(cleaned)) {
            printf("\"%s\" is a palindrome!\n", input);
        } else {
            printf("\"%s\" is not a palindrome.\n", input);
        }
    }

    return 0;
}