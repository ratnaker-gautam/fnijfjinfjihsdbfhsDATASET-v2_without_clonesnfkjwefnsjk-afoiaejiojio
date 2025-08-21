//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int i, j, len;
    char clean_str[MAX_LENGTH];

    len = strlen(str);

    // Remove non-alphabetic characters and convert to lowercase
    for (i = 0, j = 0; i < len; i++) {
        if (isalpha(str[i])) {
            clean_str[j++] = tolower(str[i]);
        }
    }

    clean_str[j] = '\0';
    len = strlen(clean_str);

    // Check if the cleaned string is a palindrome
    for (i = 0; i < len / 2; i++) {
        if (clean_str[i]!= clean_str[len - i - 1]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char str[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Remove newline character from input
    str[strcspn(str, "\n")] = '\0';

    if (is_palindrome(str)) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    return 0;
}