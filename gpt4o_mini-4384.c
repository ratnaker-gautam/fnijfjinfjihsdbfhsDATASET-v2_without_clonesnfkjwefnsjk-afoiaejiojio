//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void toLowerCase(char *str);
void removePunctuationAndSpaces(char *str, char *result);
int isPalindrome(const char *str);
void checkPalindrome();

// Main function
int main() {
    checkPalindrome();
    return 0;
}

// Function to convert all characters in a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove punctuation and spaces from a string
void removePunctuationAndSpaces(char *str, char *result) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {  // Check if character is alphanumeric
            result[j++] = str[i];
        }
    }
    result[j] = '\0';  // Null-terminate the result string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;  // Not a palindrome
        }
    }
    return 1;  // Is a palindrome
}

// Function to check and display if the input string is a palindrome
void checkPalindrome() {
    char input[256];
    char processed[256];
    
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);  // Read a line of input

    // Convert to lowercase
    toLowerCase(input);

    // Remove punctuation and spaces
    removePunctuationAndSpaces(input, processed);

    // Check if the processed string is a palindrome
    if (isPalindrome(processed)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
}

// Optional: A function to print the reversed string (for testing purposes)
void printReversed(const char *str) {
    int len = strlen(str);
    printf("Reversed string: ");
    for (int i = len - 1; i >= 0; i--) {
        putchar(str[i]);
    }
    putchar('\n');
}