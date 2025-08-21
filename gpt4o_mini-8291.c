//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

void toLowerString(char *str);
void removeNonAlpha(char *str);
int isPalindrome(char *str);
void getInput(char *str);
void displayResult(char *str, int result);

int main() {
    char input[MAX_LENGTH];
    int palindromeResult;

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a phrase or word (max %d characters): ", MAX_LENGTH - 1);
    
    getInput(input);
    
    // Process the string
    removeNonAlpha(input);
    toLowerString(input);
    
    // Check if the string is a palindrome
    palindromeResult = isPalindrome(input);
    
    // Display the result
    displayResult(input, palindromeResult);
    
    return 0;
}

void toLowerString(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void removeNonAlpha(char *str) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0'; // Null terminate the string after modifying it
}

int isPalindrome(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

void getInput(char *str) {
    fgets(str, MAX_LENGTH, stdin);
    strtok(str, "\n"); // Remove trailing newline if present
}

void displayResult(char *str, int result) {
    if (result) {
        printf("The processed string \"%s\" is a palindrome!\n", str);
    } else {
        printf("The processed string \"%s\" is not a palindrome.\n", str);
    }
}