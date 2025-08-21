//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

bool isPalindrome(char *string);
void cleanString(char *string);

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    cleanString(input);

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

bool isPalindrome(char *string) {
    int length = strlen(string);
    int i, j;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (tolower(string[i])!= tolower(string[j])) {
            return false;
        }
    }

    return true;
}

void cleanString(char *string) {
    int i, j;

    for (i = 0, j = strlen(string) - 1; i < j; i++, j--) {
        if (!isalnum(string[i])) {
            string[i] = '\0';
        } else if (!isalnum(string[j])) {
            string[j] = '\0';
        }
    }
}