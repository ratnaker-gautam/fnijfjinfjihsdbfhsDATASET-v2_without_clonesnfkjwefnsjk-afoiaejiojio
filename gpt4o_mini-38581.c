//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function declarations
void convertToLower(char *str);
int isPalindrome(const char *str);
void printPalindromeCheckResult(const char *str, int result);

// The main function that serves as the entry point of the program
int main() {
    char inputString[256]; // Array to store user input

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (up to 255 characters): ");
    
    // Reading the string from user input
    fgets(inputString, sizeof(inputString), stdin);
    
    // Remove the newline character if it exists
    inputString[strcspn(inputString, "\n")] = 0;

    // Convert the string to lower case to ensure the check is case insensitive
    convertToLower(inputString);
    
    // Check if the string is a palindrome
    int result = isPalindrome(inputString);
    
    // Print the results
    printPalindromeCheckResult(inputString, result);

    return 0; // Successful execution
}

// Function to convert the string to lowercase
void convertToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]); // Use tolower for case insensitivity
    }
    printf("Converted to lowercase: %s\n", str);
}

// Function that checks if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    int left = 0, right = len - 1;

    while (left < right) {
        // Skip non-alphanumeric characters
        while (left < right && !isalnum((unsigned char)str[left])) {
            left++;
        }

        while (left < right && !isalnum((unsigned char)str[right])) {
            right--;
        }

        // If characters do not match, it's not a palindrome
        if (str[left] != str[right]) {
            printf("Mismatch found: %c != %c\n", str[left], str[right]);
            return 0; // Not a palindrome
        }

        left++;
        right--;
    }

    return 1; // It is a palindrome
}

// Function to print the result of the palindrome check
void printPalindromeCheckResult(const char *str, int result) {
    if (result) {
        printf("\"%s\" is a palindrome!\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}