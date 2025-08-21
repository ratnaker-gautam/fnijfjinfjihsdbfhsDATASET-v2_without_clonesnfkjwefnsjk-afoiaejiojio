//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000 // Maximum length of input string

// Function to check if a character is alphanumeric
int isAlphanumeric(char c) {
    if (isalnum(c)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to remove non-alphanumeric characters from a string
void removeNonAlphanumeric(char* str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (isAlphanumeric(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        if (str[i]!= str[j]) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove non-alphanumeric characters and convert to lowercase
    removeNonAlphanumeric(input);

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}