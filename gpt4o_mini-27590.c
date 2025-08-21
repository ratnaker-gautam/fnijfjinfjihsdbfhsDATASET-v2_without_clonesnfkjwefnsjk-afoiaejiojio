//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100 // Maximum length for our curious palindrome

// Function prototypes
void getInput(char *str);
void cleanString(char *str, char *cleaned);
int isPalindrome(const char *str);
void displayResult(int result);

int main() {
    char original[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    // Let's dive into the whimsical journey of palindrome checking
    printf("Welcome to the Curious Palindrome Checker!\n");
    printf("Enter a string (up to %d characters): ", MAX_LENGTH - 1);
    getInput(original);

    // Clean the string by removing spaces and punctuation, and converting to lower case
    cleanString(original, cleaned);

    // Check if the cleaned string is a palindrome
    int result = isPalindrome(cleaned);
    
    // Display the result in an enchanting manner!
    displayResult(result);

    return 0; // The end of our curious tale
}

// Function to get input from the user
void getInput(char *str) {
    fgets(str, MAX_LENGTH, stdin);
    str[strcspn(str, "\n")] = 0; // Remove the newline character from the string
}

// Function to clean the string by removing non-alphanumeric characters
void cleanString(char *str, char *cleaned) {
    int index = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (isalnum((unsigned char)str[i])) {
            cleaned[index++] = tolower((unsigned char)str[i]);
        }
    }
    cleaned[index] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the string is a palindrome
int isPalindrome(const char *str) {
    int left = 0; // Start from the beginning
    int right = strlen(str) - 1; // Start from the end

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not equal, so it's not a palindrome
        }
        left++;
        right--;
    }
    return 1; // If we successfully checked all characters, it is a palindrome
}

// Function to display the result in an artistic way
void displayResult(int result) {
    if (result) {
        printf("Hooray! Your string is a palindrome!\n");
    } else {
        printf("Alas! Your string is not a palindrome!\n");
    }
}