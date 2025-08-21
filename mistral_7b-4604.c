//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int is_palindrome(char *str, int start, int end) {
    while (start < end) {
        if (tolower(str[start]) != tolower(str[end])) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

int main() {
    char input[MAX_LENGTH];
    int length;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    length = strlen(input);

    if (length <= 1) {
        printf("'%s' is a palindrome.\n", input);
        return 0;
    }

    if (is_palindrome(input, 0, length - 1)) {
        printf("'%s' is a palindrome.\n", input);
    } else {
        printf("'%s' is not a palindrome.\n", input);
    }

    return 0;
}

void reverse_string(char *str, int start, int end) {
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int check_palindrome_recursively(char *str, int start) {
    if (start >= strlen(str) / 2) {
        return 1;
    }

    if (tolower(str[start]) != tolower(str[strlen(str) - start - 1])) {
        return 0;
    }

    return check_palindrome_recursively(str, start + 1);
}