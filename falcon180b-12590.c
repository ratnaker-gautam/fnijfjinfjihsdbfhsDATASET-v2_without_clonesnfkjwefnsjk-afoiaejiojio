//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: single-threaded
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);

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
    char* reversed = malloc(length + 1);

    strcpy(reversed, str);
    reverse(reversed);

    if (strcmp(str, reversed) == 0) {
        free(reversed);
        return 1;
    } else {
        free(reversed);
        return 0;
    }
}

void reverse(char* str) {
    int length = strlen(str);
    char* start = str;
    char* end = str + length - 1;

    while (start < end) {
        char temp = *start;
        *start++ = *end;
        *end-- = temp;
    }
}