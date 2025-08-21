//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256  // Define maximum length for input

// Function to check if a character is alphanumeric
int isAlphaNumeric(char c) {
    return (isalnum(c));
}

// Function to convert a character to lower case
char toLowerCase(char c) {
    return tolower(c);
}

// Function to read input and sanitize it
void readInput(char *input, int max_length) {
    printf("Enter a string: ");
    fgets(input, max_length, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline
}

// Function to check if the string is a palindrome
int isPalindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Skip non-alphanumeric characters
        while (left < right && !isAlphaNumeric(str[left])) {
            left++;
        }
        while (left < right && !isAlphaNumeric(str[right])) {
            right--;
        }

        // Compare characters
        if (toLowerCase(str[left]) != toLowerCase(str[right])) {
            return 0;  // Not a palindrome
        }
        left++;
        right--;
    }
    return 1;  // It is a palindrome
}

// Main function to execute the palindrome checker
int main() {
    char input[MAX_LENGTH];

    // Read input from the user
    readInput(input, MAX_LENGTH);

    // Check for palindrome and output result
    if (isPalindrome(input)) {
        printf("The string \"%s\" is a palindrome.\n", input);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", input);
    }

    // Optional: Further explore palindromes
    printf("\nFun Fact: Some palindromic phrases include:\n");
    printf("1. A man, a plan, a canal, Panama!\n");
    printf("2. Was it a car or a cat I saw?\n");
    printf("3. Able was I, I saw Elba.\n");
    printf("4. Madam, in Eden, I'm Adam.\n");

    return 0;
}