//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int isPalindrome(const char *str);
void toLowercase(char *str);
void removeNonAlphanumeric(char *str);

int main() {
    char str[100];

    // Introduction message
    printf("Welcome to the Palindrome Checker!\n");
    printf("A palindrome is a word, phrase, number, or other sequences of characters that reads the same forward and backward (ignoring spaces, punctuation, and capitalization).\n");
    
    // Getting the input from user
    printf("Please enter a string to check if it's a palindrome: ");
    fgets(str, sizeof(str), stdin);
    
    // Remove the newline character added by fgets
    str[strcspn(str, "\n")] = 0;

    // Process the string: convert to lowercase and remove non-alphanumeric chars
    removeNonAlphanumeric(str);
    toLowercase(str);

    // Check if the modified string is a palindrome
    if (isPalindrome(str)) {
        printf("\"%s\" is a palindrome!\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }

    return 0;
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    int i;

    for (i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;  // Not a palindrome
        }
    }
    return 1;  // It is a palindrome
}

// Function to convert a string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to remove non-alphanumeric characters from a string
void removeNonAlphanumeric(char *str) {
    char temp[100];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalnum((unsigned char)str[i])) {  // Check if the character is alphanumeric
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0';  // Null-terminate the new string
    strcpy(str, temp);  // Copy the filtered string back to the original
}