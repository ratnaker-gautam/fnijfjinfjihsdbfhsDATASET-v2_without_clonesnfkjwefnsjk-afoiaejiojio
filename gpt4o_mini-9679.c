//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void get_input(char *str, int max_length);
int is_palindrome_recursive(const char *str, int left, int right);
int is_valid_char(char c);
void preprocess_string(const char *input, char *output);

int main() {
    char input[256];
    char processed[256];
    
    // Get input from the user
    get_input(input, sizeof(input));
    
    // Preprocess the string (remove invalid characters and convert to lowercase)
    preprocess_string(input, processed);
    
    // Check if the processed string is a palindrome
    int length = strlen(processed);
    if (length == 0) {
        printf("The input is empty or contains no valid characters.\n");
    } else {
        if (is_palindrome_recursive(processed, 0, length - 1)) {
            printf("The string is a palindrome.\n");
        } else {
            printf("The string is not a palindrome.\n");
        }
    }

    return 0;
}

// Function to get user input
void get_input(char *str, int max_length) {
    printf("Enter a string: ");
    fgets(str, max_length, stdin);
    str[strcspn(str, "\n")] = 0; // Remove the newline character
}

// Recursive function to check if a string is a palindrome
int is_palindrome_recursive(const char *str, int left, int right) {
    // Base case: if left index is greater than or equal to right index
    if (left >= right) {
        return 1; // It's a palindrome
    }
    // Check if the characters at the current indices are equal
    if (str[left] != str[right]) {
        return 0; // Not a palindrome
    }
    // Move towards the center of the string
    return is_palindrome_recursive(str, left + 1, right - 1);
}

// Function to check if a character is valid (alphanumeric)
int is_valid_char(char c) {
    return isalnum(c); // Returns true if c is alphanumeric
}

// Function to preprocess the string (filter and normalize it)
void preprocess_string(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (is_valid_char(input[i])) {
            output[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    output[j] = '\0'; // Terminate the processed string
}