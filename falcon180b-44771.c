//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000 // Maximum length of input string

// Function to check if a string is a palindrome
bool isPalindrome(char* str) {
    int i, j;
    int len = strlen(str);

    // Remove spaces and punctuation marks from the string
    for (i = 0; i < len; i++) {
        if (!isalnum(str[i])) {
            str[i] = '\0';
        }
    }

    // Convert string to lowercase
    for (i = 0; i < len; i++) {
        str[i] = tolower(str[i]);
    }

    // Check if the string is a palindrome
    for (i = 0, j = len - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return false;
        }
    }

    return true;
}

int main() {
    char input[MAX_LENGTH];

    // Prompt user to enter a string
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Check if string is a palindrome
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}