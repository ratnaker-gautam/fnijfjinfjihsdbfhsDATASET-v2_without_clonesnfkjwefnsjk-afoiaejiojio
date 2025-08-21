//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

bool isPalindrome(char* str);
void reverseString(char* str);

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

bool isPalindrome(char* str) {
    int length = strlen(str);
    int i, j;
    bool isPalindrome = true;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (tolower(str[i])!= tolower(str[j])) {
            isPalindrome = false;
            break;
        }
    }

    return isPalindrome;
}

void reverseString(char* str) {
    int length = strlen(str);
    char* temp = malloc(length * sizeof(char));
    int i, j;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        temp[i] = str[j];
        temp[j] = str[i];
    }

    strcpy(str, temp);
    free(temp);
}