//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to clean and prepare the input string
void cleanString(char *str, char *cleaned) {
    int j = 0;

    // Traverse each character in the input string
    for (int i = 0; str[i] != '\0'; i++) {
        // Check if the character is alphanumeric
        if (isalnum(str[i])) {
            cleaned[j++] = tolower(str[i]);  // Convert to lowercase and store
        }
    }
    cleaned[j] = '\0';  // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int len = strlen(str);
    
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;  // Not a palindrome
        }
    }
    return 1;  // Is a palindrome
}

int main() {
    char input[256];
    char cleaned[256];

    // Gratefully taking user input
    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string to check if it's a palindrome: ");
    
    // Getting input from the user
    fgets(input, sizeof(input), stdin);
    
    // Clean the string for palindrome checking
    cleanString(input, cleaned);
    
    printf("Processing your input...\n");

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The string \"%s\" is a palindrome! 🌟\n", cleaned);
    } else {
        printf("The string \"%s\" is not a palindrome. 🤔\n", cleaned);
    }

    // A note of gratitude for using the program
    printf("Thank you for using the Palindrome Checker! Your time is appreciated. 😊\n");

    return 0;
}