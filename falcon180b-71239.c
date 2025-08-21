//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: ultraprecise
#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX_LENGTH 1000 // Maximum length of input string

int main() {
    char input[MAX_LENGTH]; // Input string
    int length; // Length of input string
    int i, j; // Loop variables
    char reversed_input[MAX_LENGTH]; // Reversed input string

    // Prompt user for input
    printf("Enter a string: ");

    // Read input from user
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Remove leading and trailing spaces from input
    length = strlen(input);
    for (i = 0; i < length; i++) {
        if (!isspace(input[i])) {
            strcpy(input, &input[i]);
            break;
        }
    }
    for (j = length - 1; j >= 0; j--) {
        if (!isspace(input[j])) {
            input[j + 1] = '\0';
            break;
        }
    }

    // Reverse input string
    for (i = 0, j = strlen(input) - 1; i < j; i++, j--) {
        reversed_input[i] = input[j];
        reversed_input[j] = input[i];
    }

    // Compare input and reversed_input strings
    if (strcmp(input, reversed_input) == 0) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}