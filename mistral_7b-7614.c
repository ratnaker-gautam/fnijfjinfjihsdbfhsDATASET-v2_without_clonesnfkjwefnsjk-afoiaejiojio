//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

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
    if (len < 2) return 1;

    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i]) != tolower(str[len - i - 1])) {
            return 0;
        }
    }

    return 1;
}

void print_palindrome(const char *str) {
    if (is_palindrome(str)) {
        printf("'%s' is a palindrome.\n", str);
    } else {
        int len = strlen(str);
        char mid = str[len / 2];

        if (len % 2 == 1) {
            mid = str[len / 2 - 1];
            len++;
        }

        char temp[MAX_SIZE];
        strncpy(temp, str, len);
        temp[len] = '\0';

        reverse_string(temp, 0, len - 1);

        int i = 0;
        for (; i < len; i++) {
            if (str[i] != temp[len - i - 1]) {
                break;
            }
        }

        if (i == len) {
            printf("'%s' is a palindrome.\n", str);
        } else {
            printf("'%s' is not a palindrome.\n", str);
        }
    }
}

int main() {
    char input[MAX_SIZE];

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    print_palindrome(input);

    return 0;
}