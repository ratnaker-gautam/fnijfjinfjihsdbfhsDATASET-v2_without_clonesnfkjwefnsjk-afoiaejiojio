//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

bool isPalindrome(char *str) {
    int i, j;
    char cleanStr[MAX_LENGTH];
    strcpy(cleanStr, str);

    // Remove spaces and punctuation
    for (i = 0; i < strlen(cleanStr); i++) {
        if (!isalnum(cleanStr[i])) {
            cleanStr[i] = '\0';
        }
    }

    // Convert to lowercase
    for (i = 0; i < strlen(cleanStr); i++) {
        cleanStr[i] = tolower(cleanStr[i]);
    }

    // Check if palindrome
    for (i = 0, j = strlen(cleanStr) - 1; i < j; i++, j--) {
        if (cleanStr[i]!= cleanStr[j]) {
            return false;
        }
    }

    return true;
}

int main() {
    char inputStr[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(inputStr, MAX_LENGTH, stdin);

    // Remove newline character
    inputStr[strcspn(inputStr, "\n")] = '\0';

    if (isPalindrome(inputStr)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}