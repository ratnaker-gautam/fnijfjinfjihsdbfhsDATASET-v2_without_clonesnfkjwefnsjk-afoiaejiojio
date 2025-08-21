//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <string.h>
#define MAX_LENGTH 50

void reverse(char *str, int start, int end) {
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;

        start++;
        end--;
    }
}

int main() {
    char str[MAX_LENGTH + 1];
    int length;

    printf("Enter a string (max length: %d): ", MAX_LENGTH);
    fgets(str, MAX_LENGTH + 1, stdin);

    // Remove the newline character added by fgets
    length = strlen(str);
    if (length > MAX_LENGTH || length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }

    // Check if the string is a palindrome
    if (strlen(str) % 2 == 0) {
        int mid = length / 2;
        reverse(str, 0, mid - 1);
        reverse(str, mid, length - 1);

        for (int i = 0; i < length / 2; i++) {
            if (str[i] != str[length - i - 1]) {
                printf("Not a palindrome.\n");
                return 0;
            }
        }

        printf("Palindrome!\n");
    } else {
        int mid = length / 2;
        reverse(str, 0, mid);

        if (str[mid] != str[mid + 1]) {
            printf("Not a palindrome.\n");
            return 0;
        }
    }

    return 0;
}