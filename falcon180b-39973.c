//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a string is palindrome
int isPalindrome(char* str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;

    // Remove non-alphanumeric characters and convert to lowercase
    char cleanStr[MAX_LENGTH];
    cleanStr[0] = '\0';
    while (i < length) {
        if (isalnum(str[i])) {
            strcpy(cleanStr, &str[i]);
            break;
        }
        i++;
    }

    while (j > i) {
        if (cleanStr[j]!= cleanStr[i]) {
            return 0;
        }
        j--;
        i++;
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    // Get input from user
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Check if input is palindrome
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}