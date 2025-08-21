//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int is_palindrome(char *str, int start, int end) {
    if (start >= end) {
        return 1;
    }

    if (tolower(str[start]) != tolower(str[end])) {
        return 0;
    }

    return is_palindrome(str, start + 1, end - 1);
}

void reverse_string(char *str, int start, int end) {
    char temp;

    if (start >= end) {
        return;
    }

    temp = str[start];
    str[start] = str[end];
    str[end] = temp;

    reverse_string(str, start + 1, end - 1);
}

void print_palindrome(char *str) {
    int length = strlen(str);

    if (is_palindrome(str, 0, length - 1)) {
        printf("'%s' is a palindrome.\n", str);

        reverse_string(str, 0, length - 1);
        printf("Reversed version: '%s'\n", str);
    } else {
        printf("'%s' is not a palindrome.\n", str);
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    print_palindrome(input);

    return 0;
}