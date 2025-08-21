//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 1000

int is_palindrome(const char* str);
int is_palindrome_ignore_spaces(const char* str);
int is_palindrome_ignore_spaces_and_punctuation(const char* str);

int main() {
    char input_str[MAX_INPUT_SIZE];
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input_str, MAX_INPUT_SIZE, stdin);
    if (is_palindrome(input_str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    return 0;
}

int is_palindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i]!= str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

int is_palindrome_ignore_spaces(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (!isspace(str[i]) &&!isspace(str[len - i - 1]) && str[i]!= str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

int is_palindrome_ignore_spaces_and_punctuation(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (!isspace(str[i]) &&!ispunct(str[i]) &&!isspace(str[len - i - 1]) &&!ispunct(str[len - i - 1]) && str[i]!= str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}