//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: surrealist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char *str);

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char *str) {
    int i, j;
    char cleanStr[MAX_LENGTH];
    char reversedStr[MAX_LENGTH];

    // Remove non-alphanumeric characters and convert to lowercase
    for (i = 0, j = 0; i < strlen(str); i++) {
        if (isalnum(str[i])) {
            cleanStr[j++] = tolower(str[i]);
        }
    }
    cleanStr[j] = '\0';

    // Reverse the string
    for (i = strlen(cleanStr) - 1, j = 0; i >= 0; i--, j++) {
        reversedStr[j] = cleanStr[i];
    }
    reversedStr[j] = '\0';

    // Compare the original and reversed strings
    if (strcmp(cleanStr, reversedStr) == 0) {
        return 1;
    } else {
        return 0;
    }
}