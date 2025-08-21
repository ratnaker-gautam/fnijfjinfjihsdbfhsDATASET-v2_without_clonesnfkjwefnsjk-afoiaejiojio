//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LEN 1000

// Function to check if a string is a palindrome
bool is_palindrome(char* str) {
    int len = strlen(str);
    if (len <= 1) {
        return true;
    }

    // Remove non-alphanumeric characters and convert to lowercase
    char clean_str[MAX_LEN];
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (isalnum(str[i])) {
            clean_str[j++] = tolower(str[i]);
        }
    }
    clean_str[j] = '\0';

    // Check if the cleaned string is equal to its reverse
    int start = 0;
    int end = j - 1;
    while (start < end) {
        if (clean_str[start]!= clean_str[end]) {
            return false;
        }
        start++;
        end--;
    }

    return true;
}

int main() {
    char input[MAX_LEN];
    printf("Enter a string: ");
    fgets(input, MAX_LEN, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    if (is_palindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}