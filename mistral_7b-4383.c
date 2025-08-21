//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: protected
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SIZE 101
#define IS_ALPHANUM(x) (isalnum(x) || isspace(x))

typedef struct _string {
    char data[MAX_SIZE];
    size_t len;
} String;

String string_init() {
    String str;
    str.len = 0;
    return str;
}

void string_push(String *str, char c) {
    if (str->len < MAX_SIZE - 1) {
        str->data[str->len++] = c;
        str->data[str->len] = '\0';
    }
}

bool is_palindrome(String str) {
    int start = 0;
    int end = str.len - 1;

    while (start < end) {
        if (IS_ALPHANUM(str.data[start]) && IS_ALPHANUM(str.data[end])) {
            if (tolower(str.data[start]) != tolower(str.data[end])) {
                return false;
            }
        }

        start++;
        end--;
    }

    return true;
}

int main() {
#ifdef DEBUG
    freopen("input.txt", "r", stdin);
#endif

    String input = string_init();

    printf("Enter a string: ");
    char c;
    while ((c = getchar()) != '\n') {
        string_push(&input, c);
    }

    bool result = is_palindrome(input);
    String reversed = string_init();

    if (result) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");

        for (int i = input.len - 1; i >= 0; i--) {
            string_push(&reversed, input.data[i]);
        }

        printf("Reversed string: %s\n", reversed.data);

        if (strstr(input.data, reversed.data) != NULL) {
            printf("The string is a palindrome after ignoring spaces and case.\n");
        } else {
            printf("The string is not a palindrome after ignoring spaces and case.\n");
        }
    }

    return 0;
}