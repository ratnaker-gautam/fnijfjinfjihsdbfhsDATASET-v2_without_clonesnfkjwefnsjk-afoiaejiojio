//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function prototypes
void toLowercase(char str[]);
void stripNonAlphanumeric(char source[], char destination[]);
int isPalindrome(char str[]);
void getInput(char str[]);

// Main function
int main() {
    char input[MAX_SIZE];

    printf("Welcome to the C Palindrome Checker!\n");
    printf("Please enter a phrase or word (max %d characters):\n", MAX_SIZE - 1);
    
    getInput(input);
    
    if (isPalindrome(input)) {
        printf("The input is a palindrome!\n");
    } else {
        printf("The input is not a palindrome.\n");
    }
    
    return 0;
}

// Function to convert a string to lowercase
void toLowercase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to strip non-alphanumeric characters from a string
void stripNonAlphanumeric(char source[], char destination[]) {
    int j = 0;
    for (int i = 0; source[i]; i++) {
        if (isalnum((unsigned char) source[i])) {
            destination[j++] = source[i];
        }
    }
    destination[j] = '\0'; // Null terminator for the destination string
}

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    char stripped[MAX_SIZE];
    stripNonAlphanumeric(str, stripped); // Clean the input string
    toLowercase(stripped); // Convert to lowercase
    
    int len = strlen(stripped);
    for (int i = 0; i < len / 2; i++) {
        if (stripped[i] != stripped[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

// Function to get input from the user
void getInput(char str[]) {
    fgets(str, MAX_SIZE, stdin); // Read a line of input
    str[strcspn(str, "\n")] = 0; // Remove the newline character at the end
}