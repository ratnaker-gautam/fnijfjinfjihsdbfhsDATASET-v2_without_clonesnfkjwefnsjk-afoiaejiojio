//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000  // Maximum input string length

// Function to convert string to lower case and remove non-alphanumeric characters
void sanitize_string(const char* input, char* output) {
    while (*input) {
        if (isalnum((unsigned char)*input)) {
            *output++ = tolower((unsigned char)*input);
        }
        input++;
    }
    *output = '\0';  // Null terminate the sanitized string
}

// Function to check if a string is a palindrome
int is_palindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0;  // Not a palindrome
        }
        left++;
        right--;
    }
    return 1;  // Is a palindrome
}

// Function to get user input safely
void get_input(char* buffer, size_t size) {
    printf("Enter a string to check for palindrome: ");
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';  // Remove newline character
    } else {
        buffer[0] = '\0';  // If input fails, set the buffer to empty
    }
}

int main() {
    char input[MAX_LENGTH];
    char sanitized[MAX_LENGTH];

    // Get input from the user
    get_input(input, sizeof(input));

    // Sanitize input string
    sanitize_string(input, sanitized);

    // Check if the sanitized string is a palindrome
    if (is_palindrome(sanitized)) {
        printf("The input \"%s\" is a palindrome.\n", input);
    } else {
        printf("The input \"%s\" is not a palindrome.\n", input);
    }

    return 0;
}