//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function prototypes
void getString(char *str, int maxLength);
bool isPalindrome(char *str);
void toLowercase(char *str);
void removeNonAlphanumeric(char *str);

// Main function
int main() {
    char input[100]; // Buffer to store user input
    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (up to 99 characters): ");
    
    getString(input, sizeof(input)); // Get user input
    
    // Check if the entered string is a palindrome
    if(isPalindrome(input)) {
        printf("The string \"%s\" is a palindrome!\n", input);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", input);
    }

    return 0; // Exit program
}

// Function to read a string from user input
void getString(char *str, int maxLength) {
    if (fgets(str, maxLength, stdin) != NULL) {
        str[strcspn(str, "\n")] = 0; // Remove the newline character if present
    }
}

// Function to check if the input string is a palindrome
bool isPalindrome(char *str) {
    char cleanStr[100]; // String to hold cleaned version
    removeNonAlphanumeric(str); // Clean the string
    toLowercase(str); // Convert to lowercase

    strcpy(cleanStr, str); // Copy cleaned string to cleanStr

    int len = strlen(cleanStr);
    for (int i = 0; i < len / 2; i++) {
        if (cleanStr[i] != cleanStr[len - 1 - i]) {
            return false; // If characters do not match, not a palindrome
        }
    }
    return true; // The string is a palindrome
}

// Function to convert characters to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to remove non-alphanumeric characters from a string
void removeNonAlphanumeric(char *str) {
    char temp[100]; // Temporary array to hold cleaned characters
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalnum((unsigned char)str[i])) { // Check if char is alphanumeric
            temp[j++] = str[i]; // Copy if it is
        }
    }
    temp[j] = '\0'; // Null-terminate the cleaned string
    strcpy(str, temp); // Copy back to original string
}