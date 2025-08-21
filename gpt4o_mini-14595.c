//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is alphanumeric
int is_alphanumeric(char ch) {
    return (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9');
}

// Function to convert a character to lowercase
char to_lowercase(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return ch + ('a' - 'A');
    }
    return ch;
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Move left index to the next alphanumeric character
        while (left < right && !is_alphanumeric(str[left])) {
            left++;
        }
        // Move right index to the previous alphanumeric character
        while (left < right && !is_alphanumeric(str[right])) {
            right--;
        }

        // Compare characters in a case-insensitive manner
        if (to_lowercase(str[left]) != to_lowercase(str[right])) {
            return 0; // Not a palindrome
        }

        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Function to read input from the user
void read_input(char *buffer, int size) {
    printf("Enter a string to check if it's a palindrome: ");
    fgets(buffer, size, stdin);

    // Remove newline character if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Function to display the result
void display_result(const char *str, int result) {
    if (result) {
        printf("\"%s\" is a palindrome.\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

int main() {
    // Create a buffer to hold user input
    char input[256];

    // Loop to allow multiple checks
    while (1) {
        // Read input from the user
        read_input(input, sizeof(input));

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the palindrome checker. Goodbye!\n");
            break;
        }

        // Check if the input string is a palindrome
        int result = is_palindrome(input);

        // Display the result of the check
        display_result(input, result);
    }

    return 0;
}