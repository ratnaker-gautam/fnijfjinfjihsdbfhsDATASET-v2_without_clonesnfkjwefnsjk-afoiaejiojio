//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void toLowerAndRemoveSpaces(char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] != ' ') {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

void printInstructions() {
    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase or string to check if it is a palindrome.\n");
    printf("Spaces will be ignored and the comparison is case-insensitive.\n\n");
}

int main() {
    char input[MAX_LEN];
    char cleaned[MAX_LEN]; // Used to hold the cleaned version of the input

    printInstructions();
    
    printf("Enter your string: ");
    fgets(input, MAX_LEN, stdin);
    
    // Remove the newline character if present at the end of the string
    input[strcspn(input, "\n")] = 0;

    toLowerAndRemoveSpaces(input, cleaned);

    printf("Cleaned input for checking: '%s'\n", cleaned);
    
    if (isPalindrome(cleaned)) {
        printf("Result: The input string is a palindrome!\n");
    } else {
        printf("Result: The input string is not a palindrome.\n");
    }

    return 0;
}