//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

// Function to convert a character to lowercase
char to_lowercase(char c) {
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// Function to clean the input string
void clean_string(const char *input, char *result) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if (is_alphanumeric(input[i])) {
            result[j++] = to_lowercase(input[i]);
        }
    }
    result[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int is_palindrome(const char *str) {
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

// Function to display the result
void display_result(int result, const char *input) {
    if (result) {
        printf("\"%s\" is a palindrome.\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }
}

// Main function to handle user input and run the palindrome check
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Welcome to the C Palindrome Checker!\n");
    printf("Enter a string to check (max %d characters): ", MAX_LENGTH - 1);
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character
        input[strcspn(input, "\n")] = 0;

        // Clean the input string
        clean_string(input, cleaned);

        // Check if the cleaned string is a palindrome
        int result = is_palindrome(cleaned);

        // Display the result
        display_result(result, input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}