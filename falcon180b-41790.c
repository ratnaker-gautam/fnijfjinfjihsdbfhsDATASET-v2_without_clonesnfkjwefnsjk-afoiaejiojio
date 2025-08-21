//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: unmistakable
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int length = strlen(str);
    int i, j;

    // Convert string to lowercase and remove non-alphanumeric characters
    for (i = 0; i < length; i++) {
        if (!isalnum(str[i])) {
            str[i] = '\0';
            length--;
        } else {
            str[i] = tolower(str[i]);
        }
    }

    // Check if the string is a palindrome
    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    // Prompt the user to enter a string
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Check if the input is a palindrome
    if (isPalindrome(input)) {
        printf("The input is a palindrome.\n");
    } else {
        printf("The input is not a palindrome.\n");
    }

    return 0;
}