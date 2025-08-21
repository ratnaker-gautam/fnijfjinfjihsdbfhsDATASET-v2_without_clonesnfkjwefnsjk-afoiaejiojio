//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to convert a string to lowercase and remove non-alphanumeric characters
void prepare_string(char *str, char *prepared) {
    int j = 0;
    for(int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {
            prepared[j++] = tolower(str[i]);
        }
    }
    prepared[j] = '\0'; // Null-terminate the string
}

// Function to check if a given string is a palindrome
bool is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return false;
        }
    }
    return true;
}

// Function to handle user input and check for palindrome
void palindrome_checker() {
    char input[MAX_LENGTH];
    char prepared[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string (up to %d characters): ", MAX_LENGTH - 1);
    
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character from fgets
    input[strcspn(input, "\n")] = '\0';

    // Prepare the string
    prepare_string(input, prepared);

    // Check if the prepared string is a palindrome
    if (is_palindrome(prepared)) {
        printf("The string '%s' is a palindrome.\n", input);
    } else {
        printf("The string '%s' is not a palindrome.\n", input);
    }
}

// Function to run the palindrome checker multiple times
void run_checker_multiple_times() {
    char choice;

    do {
        palindrome_checker();
        printf("Do you want to check another string? (y/n): ");
        choice = getchar();
        while(getchar() != '\n'); // Clear input buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Palindrome Checker! Goodbye!\n");
}

// Main function to drive the program
int main() {
    run_checker_multiple_times();
    return 0;
}