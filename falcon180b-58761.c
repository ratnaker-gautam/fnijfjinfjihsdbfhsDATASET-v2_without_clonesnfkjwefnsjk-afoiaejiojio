//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: genious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

/* Function to check if a string is a palindrome */
int is_palindrome(char* str) {
    int i, j;
    int len = strlen(str);
    char clean_str[MAX_LENGTH];
    int clean_len;

    /* Remove non-alphanumeric characters and convert to lowercase */
    clean_len = 0;
    for (i = 0; i < len; i++) {
        if (isalnum(str[i])) {
            clean_str[clean_len++] = tolower(str[i]);
        }
    }
    clean_str[clean_len] = '\0';

    /* Check if the cleaned string is equal to its reverse */
    for (i = 0, j = clean_len - 1; i < j; i++, j--) {
        if (clean_str[i]!= clean_str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input_str[MAX_LENGTH];

    /* Get input string from user */
    printf("Enter a string: ");
    fgets(input_str, MAX_LENGTH, stdin);

    /* Remove trailing newline character */
    input_str[strcspn(input_str, "\n")] = '\0';

    /* Check if the input string is a palindrome */
    if (is_palindrome(input_str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}