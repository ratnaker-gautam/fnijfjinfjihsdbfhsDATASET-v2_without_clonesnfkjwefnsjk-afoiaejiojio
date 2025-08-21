//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

int is_palindrome(char str[], int start, int end);
void reverse_string(char str[], int start, int end);

int main() {
    char input[MAX_SIZE];
    int len;

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    len = strlen(input);

    if (len & 1) {
        printf("Your string isn't palindromic.\n");
    } else {
        if (is_palindrome(input, 0, len / 2)) {
            printf("Your string is a palindrome.\n");
        } else {
            printf("Your string isn't a palindrome.\n");
        }
    }

    return 0;
}

int is_palindrome(char str[], int start, int end) {
    if (start >= end) {
        return 1;
    }

    if (str[start] != str[end]) {
        return 0;
    }

    reverse_string(str, start + 1, end - 1);

    return is_palindrome(str, start + 1, end - 1);
}

void reverse_string(char str[], int start, int end) {
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;

        start++;
        end--;
    }
}