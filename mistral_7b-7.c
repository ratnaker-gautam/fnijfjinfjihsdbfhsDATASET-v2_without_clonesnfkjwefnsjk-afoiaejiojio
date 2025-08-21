//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 101

void reverse_string(char *str, int length) {
    int i;
    char temp;

    for (i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int is_palindrome(char *str) {
    int length = strlen(str);

    if (length <= 1) {
        return 1;
    }

    reverse_string(str, length);

    for (int i = 0; i < length / 2; i++) {
        if (tolower(str[i]) != tolower(str[length - i - 1])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a word to check for palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    input[strcspn(input, "\n")] = '\0';

    if (is_palindrome(input)) {
        printf("Thou art a palindrome!\n");
    } else {
        printf("Thou art not a palindrome.\n");
    }

    return 0;
}