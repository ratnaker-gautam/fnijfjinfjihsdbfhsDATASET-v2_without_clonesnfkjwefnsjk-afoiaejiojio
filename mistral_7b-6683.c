//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 101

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

int is_palindrome(char *str) {
    int length = strlen(str);
    if (length < 2) {
        return 1;
    }

    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0;
        }
    }

    reverse_string(str, 0, length - 1);

    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char message[MAX_LENGTH];
    printf("Enter a message from Romeo to Juliet (max length %d): ", MAX_LENGTH - 1);
    fgets(message, MAX_LENGTH, stdin);

    if (is_palindrome(message)) {
        printf("The message '%s' is a palindrome.\n", message);
    } else {
        printf("The message '%s' is not a palindrome.\n", message);

        reverse_string(message, 0, strlen(message) - 1);

        printf("Romeo, your message '%s' is not the same as Juliet's.\n", message);
        printf("Perhaps you should try again?\n");
    }

    return 0;
}