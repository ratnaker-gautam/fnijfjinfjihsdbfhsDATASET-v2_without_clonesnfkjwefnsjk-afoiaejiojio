//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to remove non-alphanumeric characters from a string
void clean(char *str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

// Function to check if a given string is a palindrome
int isPalindrome(char *str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }
    return 1;
}

// Main function
int main() {
    char input[MAX_LENGTH];
    int length;

    // Prompt user to enter a string
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    // Clean the input string
    clean(input);

    // Check if the input string is a palindrome
    if (isPalindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}