//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int isPalindrome(char *str) {
    int i, j, len;
    char cleanStr[MAX_LENGTH];
    int isClean;

    len = strlen(str);
    strcpy(cleanStr, str);
    isClean = 0;

    // Remove non-alphanumeric characters and convert to lowercase
    for (i = 0; i < len; i++) {
        if (isalnum(cleanStr[i])) {
            cleanStr[i] = tolower(cleanStr[i]);
        } else {
            cleanStr[i] = '\0';
        }
    }

    // Check if the cleaned string is a palindrome
    for (i = 0, j = strlen(cleanStr) - 1; i < j; i++, j--) {
        if (cleanStr[i]!= cleanStr[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    if (isPalindrome(input)) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}