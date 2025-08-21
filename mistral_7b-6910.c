//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void reverse_string(char *str, int len) {
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int is_palindrome(const char *str) {
    int len = strlen(str);
    if (len <= 1) return 1;

    reverse_string(str, len);

    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i]) != tolower(str[len - i - 1])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LEN];

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    if (is_palindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        reverse_string(input, strlen(input));
        printf("The reversed string is: %s\n", input);
        if (is_palindrome(input)) {
            printf("The string is a palindrome.\n");
        } else {
            printf("The string is not a palindrome.\n");
        }
    }

    return 0;
}