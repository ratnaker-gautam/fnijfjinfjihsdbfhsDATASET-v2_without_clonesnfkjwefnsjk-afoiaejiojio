//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: surprised
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
bool isPalindrome(char* str) {
    int length = strlen(str);

    // Check if the string is empty
    if (length == 0) {
        return true;
    }

    // Remove all non-alphanumeric characters and convert to lowercase
    char cleanedStr[MAX_LENGTH];
    int cleanedLength = 0;
    for (int i = 0; i < length; i++) {
        if (isalnum(str[i])) {
            cleanedStr[cleanedLength++] = tolower(str[i]);
        }
    }
    cleanedStr[cleanedLength] = '\0';

    // Check if the cleaned string is a palindrome
    for (int i = 0; i < cleanedLength / 2; i++) {
        if (cleanedStr[i]!= cleanedStr[cleanedLength - 1 - i]) {
            return false;
        }
    }

    return true;
}

int main() {
    char input[MAX_LENGTH];

    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Check if the input is a palindrome
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}