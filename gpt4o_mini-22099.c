//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to clean the string by removing non-alphanumeric characters and converting to lowercase
void cleanString(const char* input, char* cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(const char* str) {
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

int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a sentence or a word to check (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = '\0';

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Palindrome Checker! Goodbye!\n");
            break;
        }

        // Clean the input string
        cleanString(input, cleaned);

        // Check if the cleaned string is a palindrome
        if (isPalindrome(cleaned)) {
            printf("'%s' is a palindrome!\n\n", input);
        } else {
            printf("'%s' is not a palindrome.\n\n", input);
        }
    }

    return 0;
}