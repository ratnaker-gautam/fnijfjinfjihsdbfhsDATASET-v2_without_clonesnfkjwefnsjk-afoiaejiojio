//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void clearBuffer() {
    while (getchar() != '\n'); // Clear input buffer
}

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void removeNonAlphanumeric(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

int isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

void displayResult(const char *str, int palindromeCheck) {
    if (palindromeCheck) {
        printf("\"%s\" is a palindrome! 🎉\n", str);
    } else {
        printf("\"%s\" is not a palindrome. 😔\n", str);
    }
}

int main() {
    char input[MAX_LENGTH];
    char playAgain;

    printf("Welcome to the Palindrome Checker! 🌟\n");
    printf("Enter a word or phrase, and I'll tell you if it's a palindrome!\n");

    do {
        printf("\nPlease enter your text (max %d characters): ", MAX_LENGTH - 1);
        fgets(input, MAX_LENGTH, stdin);
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Convert to lowercase
        toLowercase(input);
        // Remove non-alphanumeric characters
        removeNonAlphanumeric(input);
        
        // Check if string is palindrome
        int palindromeCheck = isPalindrome(input);
        
        // Display the result
        displayResult(input, palindromeCheck);
        
        printf("Would you like to test another string? (y/n): ");
        clearBuffer(); // Clear the input buffer
        playAgain = getchar();
    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thank you for using the Palindrome Checker! Goodbye! 👋\n");
    return 0;
}