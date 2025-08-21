//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void reverse(char *str, int start, int end) {
    char temp;

    // Iterate from the start and end indexes towards each other
    for (; start < end; start++, end--) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
    }
}

int is_palindrome(char *str) {
    int len = strlen(str);

    // Check if the string is empty or has only one character
    if (len <= 1)
        return 1;

    // Initialize start and end indexes
    int start = 0, end = len - 1;

    // Call reverse function to reverse the second half of the string
    reverse(str, start, end);

    // Compare characters at start and end indexes
    for (; start < len / 2; start++, end--) {
        if (tolower(str[start]) != tolower(str[end])) {
            return 0;
        }
    }

    // If we've reached the middle of the string, the string is a palindrome
    return 1;
}

int main() {
    char input[MAX_LEN];

    printf("Enter a string: ");
    fgets(input, MAX_LEN, stdin);

    // Remove the newline character added by fgets
    input[strcspn(input, "\n")] = '\0';

    if (is_palindrome(input))
        printf("The given string is a palindrome.\n");
    else
        printf("The given string is not a palindrome.\n");

    return 0;
}