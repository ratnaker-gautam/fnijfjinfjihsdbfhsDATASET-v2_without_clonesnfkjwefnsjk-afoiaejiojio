//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int main(void) {
    char input[MAX_LENGTH];
    int length;

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (int i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Check if input is a palindrome
    if (isPalindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char* str) {
    int length = strlen(str);

    // Check if string is empty or has only one character
    if (length <= 1) {
        return 1;
    }

    // Remove non-alphanumeric characters
    char cleanStr[MAX_LENGTH];
    int cleanLength = 0;
    for (int i = 0; i < length; i++) {
        if (isalnum(str[i])) {
            cleanStr[cleanLength++] = str[i];
        }
    }
    cleanStr[cleanLength] = '\0';

    // Compare clean string with its reverse
    char reverseStr[MAX_LENGTH];
    int reverseLength = 0;
    for (int i = cleanLength - 1; i >= 0; i--) {
        reverseStr[reverseLength++] = cleanStr[i];
    }
    reverseStr[reverseLength] = '\0';

    if (strcmp(cleanStr, reverseStr) == 0) {
        return 1;
    } else {
        return 0;
    }
}