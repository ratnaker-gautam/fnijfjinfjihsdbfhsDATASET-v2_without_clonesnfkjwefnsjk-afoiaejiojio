//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);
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

int isPalindrome(char* str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;

    while (i < j) {
        while (!isalnum(str[i]) && i < j) {
            i++;
        }
        while (!isalnum(str[j]) && i < j) {
            j--;
        }

        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }

        i++;
        j--;
    }

    return 1;
}

void reverseString(char* str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;

    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;

        i++;
        j--;
    }
}