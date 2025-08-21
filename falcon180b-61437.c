//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);
void reverseString(char* str);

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

int isPalindrome(char* str) {
    int i, j;
    char cleanStr[MAX_LENGTH];
    int cleanStrLen;

    cleanStrLen = 0;
    for (i = 0; i < strlen(str); i++) {
        if (isalnum(str[i])) {
            cleanStr[cleanStrLen++] = tolower(str[i]);
        }
    }
    cleanStr[cleanStrLen] = '\0';

    for (i = 0, j = strlen(cleanStr) - 1; i < j; i++, j--) {
        if (cleanStr[i]!= cleanStr[j]) {
            return 0;
        }
    }

    return 1;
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