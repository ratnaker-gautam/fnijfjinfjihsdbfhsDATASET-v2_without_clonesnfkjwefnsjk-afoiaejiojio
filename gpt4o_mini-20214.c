//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is alphanumeric
int is_alnum(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

// Function to convert character to lowercase
char to_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

// Function to check if the given string is a palindrome
int is_palindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;
    
    while (left < right) {
        while (left < right && !is_alnum(str[left])) left++;
        while (left < right && !is_alnum(str[right])) right--;
        
        if (to_lower(str[left]) != to_lower(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Function to read user input
void read_input(char* buffer, int size) {
    printf("Enter a string to check if it's a palindrome: ");
    
    // Use fgets to safely read input and avoid buffer overflow
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

// Main function
int main() {
    const int BUFFER_SIZE = 256; // Buffer size for input
    char input[BUFFER_SIZE];      // Input buffer

    read_input(input, BUFFER_SIZE); // Read input

    // Check if the input is a palindrome
    if (is_palindrome(input)) {
        printf("'%s' is a palindrome.\n", input);
    } else {
        printf("'%s' is not a palindrome.\n", input);
    }

    // Additional interaction: Ask user for another input
    char choice;
    do {
        printf("Do you want to check another string? (y/n): ");
        choice = getchar();  // Read the next character
        getchar(); // To consume the newline character
        
        if (choice == 'y' || choice == 'Y') {
            read_input(input, BUFFER_SIZE);
            if (is_palindrome(input)) {
                printf("'%s' is a palindrome.\n", input);
            } else {
                printf("'%s' is not a palindrome.\n", input);
            }
        } else if (choice == 'n' || choice == 'N') {
            printf("Thank you for using the Palindrome Checker! Goodbye.\n");
        } else {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }

    } while (choice != 'n' && choice != 'N'); // Loop until the user decides to exit

    return 0; // Successful execution
}