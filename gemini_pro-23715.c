//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    // Check if the string is NULL or empty
    if (str == NULL || strlen(str) == 0) {
        return 1;
    }

    // Get the length of the string
    size_t length = strlen(str);

    // Allocate memory for the reversed string
    char *reversed_str = malloc(length + 1);
    if (reversed_str == NULL) {
        return -1;
    }

    // Reverse the string
    for (size_t i = 0; i < length; i++) {
        reversed_str[length - i - 1] = str[i];
    }
    reversed_str[length] = '\0';

    // Compare the original string with the reversed string
    int result = strcmp(str, reversed_str);

    // Free the memory allocated for the reversed string
    free(reversed_str);

    // Return the result of the comparison
    return result == 0;
}

int main() {
    // Get the input string from the user
    char input[101];
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Remove all non-alphanumeric characters from the input string
    for (char *p = input; *p != '\0'; p++) {
        if (!isalnum(*p)) {
            *p = '\0';
        }
    }

    // Check if the input string is a palindrome
    int is_palindrome_result = is_palindrome(input);

    // Print the result
    if (is_palindrome_result == 1) {
        printf("The string is a palindrome.\n");
    } else if (is_palindrome_result == 0) {
        printf("The string is not a palindrome.\n");
    } else {
        printf("An error occurred while checking if the string is a palindrome.\n");
    }

    return 0;
}