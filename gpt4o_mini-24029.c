//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void toLowerCase(char *str);
void removeNonAlphanumeric(char *str, char *result);
int isPalindrome(const char *str);
void displayWelcomeMessage();
void displayGoodbyeMessage();

// Main function
int main() {
    displayWelcomeMessage();

    char input[256];
    char cleanedInput[256];

    // Prompt for user input
    printf("Please enter a string to check if it's a palindrome: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Clean the input string
    removeNonAlphanumeric(input, cleanedInput);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleanedInput)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    displayGoodbyeMessage();
    return 0;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to remove non-alphanumeric characters and spaces
void removeNonAlphanumeric(char *str, char *result) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalnum((unsigned char) str[i])) {
            result[j++] = tolower((unsigned char) str[i]);
        }
    }
    result[j] = '\0'; // Null-terminate the string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("********************************************\n");
    printf("*          Welcome to the Palindrome       *\n");
    printf("*                Checker Program            *\n");
    printf("********************************************\n");
}

// Function to display a goodbye message
void displayGoodbyeMessage() {
    printf("********************************************\n");
    printf("*           Thank you for using the       *\n");
    printf("*          Palindrome Checker Program!     *\n");
    printf("********************************************\n");
}