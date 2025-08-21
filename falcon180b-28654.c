//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: happy
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    int length = strlen(str);
    int i, j;
    char cleanStr[MAX_LENGTH];
    int cleanLength = 0;

    // Remove non-alphabetic characters and convert to lowercase
    for (i = 0; i < length; i++) {
        if (isalpha(str[i])) {
            str[i] = tolower(str[i]);
            strcat(cleanStr, &str[i]);
            cleanLength++;
        }
    }

    // Compare the cleaned string with its reverse
    for (i = 0, j = cleanLength - 1; i < j; i++, j--) {
        if (cleanStr[i]!= cleanStr[j]) {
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

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Check if input is a palindrome
    if (isPalindrome(input)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    return 0;
}