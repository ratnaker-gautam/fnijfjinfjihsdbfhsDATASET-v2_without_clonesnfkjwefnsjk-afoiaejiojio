//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to process the input string by removing unwanted characters
void preprocessString(const char *input, char *output) {
    int j = 0; // Index for output string
    for (int i = 0; input[i] != '\0'; i++) {
        // Convert to lowercase and check if it's an alphabetic character or a numeric digit
        if (isalnum(input[i])) {
            output[j++] = tolower(input[i]);
        }
    }
    output[j] = '\0'; // Null terminate the processed string
}

// Function to check if a string is a palindrome
bool isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return false; // Not a palindrome
        }
    }
    return true; // Is a palindrome
}

// Function to display the result
void displayResult(const char *input, bool result) {
    if (result) {
        printf("\"%s\" is a palindrome.\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }
}

// Main function
int main() {
    char input[256];     // To store the input string
    char processed[256]; // To store the processed string

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin); // Read a line of input

    // Remove newline character from the input if present
    input[strcspn(input, "\n")] = '\0';

    // Process the string
    preprocessString(input, processed);

    // Check if the processed string is a palindrome
    bool result = isPalindrome(processed);

    // Display the result
    displayResult(input, result);

    return 0; // Return success
}