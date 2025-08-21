//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void lowercase(char *str, int length) {
    for (int i = 0; i < length; ++i) {
        str[i] = tolower(str[i]);
    }
}

int is_alphanumeric(char c) {
    return (isalpha(c) || isdigit(c));
}

int check_palindrome(char *str, int length) {
    int left = 0, right = length - 1;
    lowercase(str, length);
    while (left < right) {
        if (str[left] != str[right]) {
            return 0;
        }
        ++left;
        --right;
    }
    return 1;
}

int main() {
    char str[MAX_LENGTH];
    int length;

    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    length = strlen(str);
    if (length > MAX_LENGTH - 1) {
        printf("String too long.\n");
        return 1;
    }

    str[length] = '\0';

    if (check_palindrome(str, length)) {
        printf("Palindrome.\n");
    } else {
        printf("Not a palindrome.\n");
    }

    return 0;
}