//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void convertToLowercase(char str[]);
void trimWhitespace(char str[]);
int isPalindrome(char str[]);

int main() {
    char inputString[MAX_LENGTH];
    
    printf("Welcome to the Palindrome Checker\n");
    printf("Please enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(inputString, sizeof(inputString), stdin);

    // Remove the newline character from the input string, if present
    inputString[strcspn(inputString, "\n")] = '\0';

    // Preprocess input string
    trimWhitespace(inputString);
    convertToLowercase(inputString);

    if (isPalindrome(inputString)) {
        printf("The string '%s' is a palindrome.\n", inputString);
    } else {
        printf("The string '%s' is not a palindrome.\n", inputString);
    }

    return 0;
}

// Function to convert string to lowercase
void convertToLowercase(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to trim spaces and special characters
void trimWhitespace(char str[]) {
    char temp[MAX_LENGTH];
    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (isalnum(str[i])) {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0'; // Null-terminate the new string
    strcpy(str, temp); // Copy trimmed string back
}

// Function to check if the string is a palindrome
int isPalindrome(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}