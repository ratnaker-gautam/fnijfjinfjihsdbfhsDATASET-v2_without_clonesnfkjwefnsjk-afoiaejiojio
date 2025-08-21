//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototype for the recursive palindrome checker
int isPalindrome(char str[], int start, int end);

// Function to clean the string by removing non-alphanumeric characters
void cleanString(char original[], char cleaned[]) {
    int j = 0;
    for (int i = 0; original[i] != '\0'; i++) {
        if (isalnum(original[i])) {
            cleaned[j++] = tolower(original[i]);
        }
    }
    cleaned[j] = '\0'; // Ensure the cleaned string is null-terminated
}

// Main function
int main() {
    char input[256];
    char cleanedInput[256];

    printf("Enter a string: ");
    fgets(input, 256, stdin);

    // Clean the input string
    cleanString(input, cleanedInput);

    // Calculate the length of the cleaned string
    int length = strlen(cleanedInput);

    // Run the palindrome checker
    if (isPalindrome(cleanedInput, 0, length - 1)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

// Recursive function to check if a string is a palindrome
int isPalindrome(char str[], int start, int end) {
    // Base case: if the start index is greater than or equal to the end index
    if (start >= end) {
        return 1; // It's a palindrome
    }

    // Compare characters at start and end
    if (str[start] != str[end]) {
        return 0; // Not a palindrome
    }

    // Recursive call moving towards the center of the string
    return isPalindrome(str, start + 1, end - 1);
}