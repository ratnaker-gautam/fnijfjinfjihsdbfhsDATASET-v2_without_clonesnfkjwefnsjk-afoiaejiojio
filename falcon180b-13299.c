//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: romantic
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to remove non-alphanumeric characters and convert to lowercase
void cleanString(char* str) {
    int i = 0;
    int j = 0;

    while (str[i]) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

// Function to check if a string is a palindrome
bool isPalindrome(char* str) {
    int i = 0;
    int j = strlen(str) - 1;

    while (i < j) {
        if (str[i]!= str[j]) {
            return false;
        }
        i++;
        j--;
    }

    return true;
}

int main() {
    char input[1000];

    // Prompt user for input
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, sizeof(input), stdin);

    // Clean the input string
    cleanString(input);

    // Check if the input string is a palindrome
    if (isPalindrome(input)) {
        printf("The string '%s' is a palindrome.\n", input);
    } else {
        printf("The string '%s' is not a palindrome.\n", input);
    }

    return 0;
}