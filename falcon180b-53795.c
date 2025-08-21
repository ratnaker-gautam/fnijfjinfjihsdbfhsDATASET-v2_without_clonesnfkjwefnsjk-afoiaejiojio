//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);
void removeWhiteSpace(char* str);
void reverseString(char* str);

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    removeWhiteSpace(input);

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char* str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }
    return 1;
}

void removeWhiteSpace(char* str) {
    int i, j;
    for (i = 0, j = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

void reverseString(char* str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}