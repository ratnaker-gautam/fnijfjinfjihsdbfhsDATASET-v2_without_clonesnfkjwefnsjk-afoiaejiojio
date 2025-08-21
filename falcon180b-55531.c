//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: introspective
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int isPalindrome(char *str);

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    if (isPalindrome(input)) {
        printf("Palindrome\n");
    } else {
        printf("Not a palindrome\n");
    }

    return 0;
}

/*
 * Checks if the given string is a palindrome.
 * Returns 1 if it is, 0 otherwise.
 */
int isPalindrome(char *str) {
    int i, j;
    char cleanStr[MAX_LENGTH];
    int cleanStrLength;

    // Remove non-alphanumeric characters and convert to lowercase
    cleanStrLength = 0;
    for (i = 0; i < strlen(str); i++) {
        if (isalnum(str[i])) {
            cleanStr[cleanStrLength++] = tolower(str[i]);
        }
    }
    cleanStr[cleanStrLength] = '\0';

    // Check if the cleaned string is equal to its reverse
    for (i = 0, j = cleanStrLength - 1; i < j; i++, j--) {
        if (cleanStr[i]!= cleanStr[j]) {
            return 0;
        }
    }

    return 1;
}