//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int main(int argc, char *argv[]) {
    char input[MAX_LENGTH];
    int length, i;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    // Remove leading and trailing whitespace
    for (i = 0; i < length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
        }
    }

    // Check if the input is a palindrome
    if (isPalindrome(input)) {
        printf("The input is a palindrome.\n");
    } else {
        printf("The input is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char *input) {
    int length, i;
    char cleaned[MAX_LENGTH];

    // Remove all non-alphanumeric characters
    length = strlen(input);
    for (i = 0; i < length; i++) {
        if (isalnum(input[i])) {
            cleaned[i] = input[i];
        } else {
            cleaned[i] = '\0';
        }
    }

    // Check if the cleaned input is a palindrome
    for (i = 0; i < strlen(cleaned); i++) {
        if (cleaned[i]!= cleaned[strlen(cleaned) - i - 1]) {
            return 0;
        }
    }

    return 1;
}