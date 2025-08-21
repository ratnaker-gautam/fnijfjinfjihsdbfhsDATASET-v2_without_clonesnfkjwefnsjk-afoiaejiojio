//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100

// Function to remove all non-alphabetic characters from a string
void removeNonAlphabetic(char* str) {
    int i = 0;
    while (str[i]) {
        if (!isalpha(str[i])) {
            str[i] = '\0';
        } else {
            i++;
        }
    }
}

// Function to check if a string is a palindrome
bool isPalindrome(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        if (str[i]!= str[j]) {
            return false;
        }
        i++;
        j--;
    }
    return true;
}

// Function to convert a string to lowercase
void toLowerCase(char* str) {
    int i = 0;
    while (str[i]) {
        str[i] = tolower(str[i]);
        i++;
    }
}

// Function to check if a string is a palindrome, ignoring non-alphabetic characters and case
bool isPalindromeIgnoreCase(char* str) {
    removeNonAlphabetic(str);
    toLowerCase(str);
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        if (str[i]!= str[j]) {
            return false;
        }
        i++;
        j--;
    }
    return true;
}

int main() {
    char input[MAX_WORD_LENGTH];
    printf("Enter a word or phrase to check if it is a palindrome: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    if (isPalindromeIgnoreCase(input)) {
        printf("The input is a palindrome.\n");
    } else {
        printf("The input is not a palindrome.\n");
    }

    return 0;
}