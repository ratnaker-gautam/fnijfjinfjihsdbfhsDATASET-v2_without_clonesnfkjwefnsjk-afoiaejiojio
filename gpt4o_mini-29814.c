//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

// Function to remove non-alphanumeric characters and convert to lowercase
void cleanString(char *str, char *cleanedStr) {
    int index = 0;
    for (int i = 0; str[i]; i++) {
        if (isalnum((unsigned char)str[i])) {
            cleanedStr[index++] = tolower((unsigned char)str[i]);
        }
    }
    cleanedStr[index] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a given string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to display a message based on the palindrome check
void displayResult(int result) {
    if (result) {
        printf("🎉🎊 Hooray! This is a PALINDROME! 🎊🎉\n");
    } else {
        printf("😢 Oh no! This is NOT a palindrome! 😢\n");
    }
}

// The main function to drive the palindrome checker program
int main() {
    char str[MAX_LEN];          // Input string for the user
    char cleanedStr[MAX_LEN];  // String after cleaning (non-alpha and lowercase)

    // Introduce the program
    printf("🎉 Welcome to the Exciting Palindrome Checker! 🎉\n");
    printf("🚀 Ready to find out if your input is a palindrome? Let's go! 🚀\n\n");

    // Loop to allow multiple checks until user wants to quit
    do {
        printf("🔍 Please enter a string (or type 'exit' to quit): ");
        fgets(str, sizeof(str), stdin); // Get user input
        str[strcspn(str, "\n")] = 0; // Remove new line character

        // Check for exit condition
        if (strcasecmp(str, "exit") == 0) {
            printf("👋 Thank you for using the Palindrome Checker! Goodbye! 👋\n");
            break; // Exit the loop
        }

        // Clean the string
        cleanString(str, cleanedStr);
        printf("📖 Cleaned Input: '%s'\n", cleanedStr);

        // Check if cleaned string is a palindrome
        int result = isPalindrome(cleanedStr);
        displayResult(result);

        // Line break and prompt for another input
        printf("\n-----------------------------------\n\n");

    } while (1); // Infinite loop until the user types 'exit'

    return 0; // Program finished successfully
}