//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: peaceful
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int i, j, len;
    char clean_str[MAX_LENGTH];

    // Remove non-alphanumeric characters and convert to lowercase
    len = strlen(str);
    j = 0;
    for (i = 0; i < len; i++) {
        if (isalnum(str[i])) {
            clean_str[j++] = tolower(str[i]);
        }
    }
    clean_str[j] = '\0';

    // Compare the cleaned string with its reverse
    for (i = 0, j = strlen(clean_str) - 1; i < j; i++, j--) {
        if (clean_str[i]!= clean_str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is a palindrome
    if (is_palindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}