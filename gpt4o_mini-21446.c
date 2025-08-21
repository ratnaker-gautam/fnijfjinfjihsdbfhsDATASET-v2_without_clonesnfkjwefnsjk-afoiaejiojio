//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to preprocess the string: convert to lowercase and remove non-alphanumeric characters
void preprocess_string(char *input, char *output) {
    int j = 0;  // Output index
    for (int i = 0; input[i] != '\0'; i++) {
        char current_char = tolower(input[i]);
        // Check if character is alphanumeric
        if (isalnum(current_char)) {
            output[j++] = current_char;  // Add to output if alphanumeric
        }
    }
    output[j] = '\0';  // Null terminate the string
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {  // Compare characters from both ends
            return 0;  // Not a palindrome
        }
    }
    return 1;  // It is a palindrome
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char processed[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase or word to check if it's a palindrome:\n");

    // Read user input
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Strip newline character

    // Preprocess the input
    preprocess_string(input, processed);

    // Check if the processed string is a palindrome
    if (is_palindrome(processed)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    // Bonus: Check if the input is a numeric palindrome
    char numeric[MAX_LENGTH];
    char processed_numeric[MAX_LENGTH];
    int numeric_flag = 1;

    // Filter digits only
    for (int i = 0, j = 0; input[i] != '\0'; i++) {
        if (isdigit(input[i])) {
            numeric[j++] = input[i];  // Add digit to numeric string
        }
    }
    numeric[strcspn(numeric, "\0")] = '\0';  // Null terminate the numeric string

    if (strlen(numeric) > 0) {
        preprocess_string(numeric, processed_numeric);
        if (is_palindrome(processed_numeric)) {
            printf("The numeric part of your input \"%s\" is a palindrome too!\n", numeric);
        } else {
            printf("The numeric part of your input \"%s\" is not a palindrome.\n", numeric);
        }
    } else {
        printf("There were no numeric characters found in your input.\n");
    }

    return 0;
}