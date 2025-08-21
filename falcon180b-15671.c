//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;

    // Remove all non-alphanumeric characters and convert to lowercase
    char cleanedStr[MAX_LENGTH];
    cleanedStr[0] = '\0';
    while (i < length) {
        if (isalnum(str[i])) {
            cleanedStr[i] = tolower(str[i]);
            i++;
        } else {
            i++;
        }
    }

    // Compare the cleaned string to its reverse
    while (i < j) {
        if (cleanedStr[i]!= cleanedStr[j]) {
            return 0;
        }
        i++;
        j--;
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Check if string is a palindrome
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}