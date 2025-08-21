//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: romantic
#include <stdio.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

void reverse_string(char *str, int length) {
    int i, j;
    char temp;

    for (i = 0, j = length - 1; i < length / 2; ++i, --j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int is_palindrome(const char *str) {
    int length = strlen(str);
    if (length <= 1) {
        return 1;
    }

    char str_copy[MAX_STRING_LENGTH];
    strcpy(str_copy, str);

    reverse_string(str_copy, length);

    for (int i = 0; i < length; ++i) {
        if (str[i] != str_copy[length - i - 1]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_STRING_LENGTH];

    printf("My beloved,\n");
    printf("Enter a string for me to check if it's a palindrome:\n");
    fgets(input, MAX_STRING_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    if (is_palindrome(input)) {
        printf("My dearest,\n");
        printf("The string you entered is a palindrome.\n");
    } else {
        printf("My dear one,\n");
        printf("The string you entered is not a palindrome.\n");
    }

    return 0;
}