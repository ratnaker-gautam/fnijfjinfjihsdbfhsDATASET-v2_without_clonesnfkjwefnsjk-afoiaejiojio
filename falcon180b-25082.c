//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char *string);
void cleanString(char *string);

int main() {
    char input[MAX_LENGTH];
    int length;

    printf("Enter a string to check if it's a palindrome:\n");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    cleanString(input);

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char *string) {
    int length = strlen(string);
    int i, j;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (tolower(string[i])!= tolower(string[j])) {
            return 0;
        }
    }

    return 1;
}

void cleanString(char *string) {
    int length = strlen(string);
    int i;

    for (i = 0; i < length; i++) {
        if (!isalnum(string[i])) {
            string[i] = '\0';
        }
    }
}