//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void clear_buffer();
void to_lowercase(char* str);
int is_palindrome(const char* str);
void get_input(char* buffer, int size);

int main() {
    // Allocate a buffer for user input
    char input[100]; // Set a limit for input length

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string to check if it's a palindrome:\n");

    // Get user input
    get_input(input, 100);

    // Check if the input is a palindrome
    if (is_palindrome(input)) {
        printf("The string '%s' is a palindrome!\n", input);
    } else {
        printf("The string '%s' is not a palindrome.\n", input);
    }

    return 0;
}

// Function to clear the input buffer
void clear_buffer() {
    while (getchar() != '\n') {
        // Clear the input buffer
    }
}

// Function to convert a string to lowercase
void to_lowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to determine if a string is a palindrome
int is_palindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Ignore non-alphanumeric characters
        while (left < right && !isalnum((unsigned char)str[left])) {
            left++;
        }
        while (left < right && !isalnum((unsigned char)str[right])) {
            right--;
        }

        // Compare characters
        if (tolower((unsigned char)str[left]) != tolower((unsigned char)str[right])) {
            return 0; // Not a palindrome
        }

        left++;
        right--;
    }

    return 1; // Is a palindrome
}

// Function to get user input safely
void get_input(char* buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        to_lowercase(buffer); // Convert to lowercase for uniformity
    } else {
        clear_buffer(); // Clear the buffer if input fails
        printf("Input error. Please try again.\n");
        get_input(buffer, size); // Recursive call on failure
    }
}