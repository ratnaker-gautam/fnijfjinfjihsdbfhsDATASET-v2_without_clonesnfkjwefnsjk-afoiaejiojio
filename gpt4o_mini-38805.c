//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a given string is a palindrome
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Ignore non-alphanumeric characters
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        while (left < right && !isalnum(str[right])) {
            right--;
        }

        // Convert characters to lowercase for case insensitive comparison
        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }
        
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Function to read user input
void readInput(char *buffer, int maxSize) {
    printf("Enter a string to check if it is a palindrome: ");
    fgets(buffer, maxSize, stdin);
    
    // Remove trailing newline character potentially left by fgets
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
}

// Function to display result
void displayResult(const char *str, int result) {
    if (result) {
        printf("\"%s\" is a palindrome.\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

// Main function
int main() {
    const int maxInputSize = 256; // Maximum size of input string
    char input[maxInputSize];

    readInput(input, maxInputSize);
    int result = isPalindrome(input);
    displayResult(input, result);

    // Additional Feature: Count the number of palindromic phrases
    int palindromicCount = 0;
    char *phrase = strtok(input, " ");
    while (phrase != NULL) {
        if (isPalindrome(phrase)) {
            palindromicCount++;
        }
        phrase = strtok(NULL, " ");
    }

    printf("Found %d palindromic phrase(s) in the input string.\n", palindromicCount);

    // Bonus: Check the longest palindromic substring
    int longestLength = 0;
    char longestPalindrome[maxInputSize];

    for (int i = 0; i < strlen(input); i++) {
        for (int j = i + 1; j < strlen(input); j++) {
            char substr[maxInputSize];
            strncpy(substr, input + i, j - i + 1);
            substr[j - i + 1] = '\0';

            if (isPalindrome(substr) && (j - i + 1) > longestLength) {
                longestLength = j - i + 1;
                strcpy(longestPalindrome, substr);
            }
        }
    }

    if (longestLength > 0) {
        printf("The longest palindromic substring is: \"%s\"\n", longestPalindrome);
    } else {
        printf("No palindrome substring found.\n");
    }

    return 0;
}