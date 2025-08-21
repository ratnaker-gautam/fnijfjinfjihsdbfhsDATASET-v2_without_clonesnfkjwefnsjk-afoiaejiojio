//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 10000 // Maximum length of string to be checked

// Function to check if a string is a palindrome
bool isPalindrome(char *str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;

    // Ignore spaces and non-alphanumeric characters
    while (i < j &&!isalnum(str[i])) {
        i++;
    }
    while (i < j &&!isalnum(str[j])) {
        j--;
    }

    // Compare characters from both ends
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return false;
        }
        i++;
        j--;
    }

    return true;
}

int main() {
    char inputString[MAX_LENGTH];

    // Prompt user to enter a string
    printf("Enter a string to check if it is a palindrome: ");
    fgets(inputString, MAX_LENGTH, stdin);

    // Remove newline character from the end of the string
    inputString[strcspn(inputString, "\n")] = '\0';

    // Check if the string is a palindrome
    if (isPalindrome(inputString)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}