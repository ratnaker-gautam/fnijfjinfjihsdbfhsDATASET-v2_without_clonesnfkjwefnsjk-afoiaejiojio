//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function prototypes
void toLowerCase(char str[]);
void removeSpaces(char str[]);
int isPalindrome(char str[]);

int main() {
    char input[MAX_LENGTH];

    printf("=============================================\n");
    printf("    WELCOME TO THE PALINDROME CHECKER!      \n");
    printf("=============================================\n");
    printf("Enter a phrase (max %d characters): \n", MAX_LENGTH - 1);
    
    // Get user input
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character from the input if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    // Check if the input phrase is a palindrome
    if (isPalindrome(input)) {
        printf("\n\"%s\" is a palindrome!\n", input);
    } else {
        printf("\n\"%s\" is not a palindrome.\n", input);
    }
    
    printf("=============================================\n");
    printf(" Thank you for using the checker! Goodbye!  \n");
    printf("=============================================\n");
    
    return 0;
}

// Function to convert a string to lower case
void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove spaces and special characters from the string
void removeSpaces(char str[]) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        // Include only alphanumeric characters
        if (isalnum(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0'; // null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    // Convert to lower case
    toLowerCase(str);
    // Remove spaces and special characters
    removeSpaces(str);
    
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}