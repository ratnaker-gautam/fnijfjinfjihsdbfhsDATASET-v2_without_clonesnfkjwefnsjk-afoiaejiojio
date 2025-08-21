//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>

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

int is_palindrome(const char *str) {
    int len = strlen(str);

    if (len < 2) {
        return 1;
    }

    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i]) != tolower(str[len - i - 1])) {
            return 0;
        }
    }

    reverse_string(str, 0, len - 1);

    if (strlen(str) > len) {
        return 0;
    }

    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i]) != tolower(str[len - i - 1])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[101];

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    if (is_palindrome(input)) {
        printf("The given string is a palindrome!\n");
    } else {
        printf("Sorry, the given string is not a palindrome.\n");
    }

    return 0;
}