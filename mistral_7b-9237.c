//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 1000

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

bool isPalindrome(char *str) {
    int len = strlen(str);

    if (len <= 1)
        return true;

    reverse(str, 0, len - 1);

    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return false;
        }
    }

    return true;
}

void generatePalindrome(char *str) {
    int len = strlen(str);

    if (len % 2 == 0) {
        str[len / 2] = '\0';
        strcat(str, str + len / 2);
    } else {
        str[len / 2 + 1] = str[len / 2];
        str[len] = '\0';
        strcat(str, str + len);
    }
}

int main() {
    char str[MAX_SIZE];

    printf("Enter a string: ");
    fgets(str, MAX_SIZE, stdin);

    str[strcspn(str, "\n")] = '\0';

    if (isPalindrome(str))
        printf("%s is a palindrome.\n", str);
    else {
        generatePalindrome(str);
        printf("%s is a palindrome after generating its palindrome.\n", str);
    }

    return 0;
}