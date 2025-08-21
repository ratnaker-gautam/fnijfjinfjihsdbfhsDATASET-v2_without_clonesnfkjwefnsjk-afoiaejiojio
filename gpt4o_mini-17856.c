//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to clean the input string
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Function to display the result
void displayResult(const char *original, int result) {
    if (result) {
        printf("\"%s\" is a palindrome.\n", original);
    } else {
        printf("\"%s\" is not a palindrome.\n", original);
    }
}

int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the newline character from input if it exists
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    cleanString(input, cleaned);
    int palindromeResult = isPalindrome(cleaned);
    
    displayResult(input, palindromeResult);
    
    return 0;
}