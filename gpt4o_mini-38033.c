//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (isalnum(c) != 0);
}

// Function to convert a character to lower case
char to_lower_case(char c) {
    return tolower(c);
}

// Function to evaluate whether a string is a palindrome
int is_palindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Increment left index if current character is not alphanumeric
        while (left < right && !is_alphanumeric(str[left])) {
            left++;
        }
        // Decrement right index if current character is not alphanumeric
        while (left < right && !is_alphanumeric(str[right])) {
            right--;
        }

        // Compare the characters and move on towards the center
        if (to_lower_case(str[left]) != to_lower_case(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Function to display a colorful message
void display_message(int result) {
    if (result) {
        printf("\033[1;32mWoohoo! It's a palindrome! 🎉\033[0m\n");
    } else {
        printf("\033[1;31mOops! Not a palindrome! 😔\033[0m\n");
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("\033[1;34mWelcome to the Palindrome Checker! 🚀\033[0m\n");
    printf("Enter a string (up to %d characters): \n", MAX_LENGTH);
    
    // Take user input
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = '\0';

    // Check if the input string is a palindrome and display the result
    int result = is_palindrome(input);
    display_message(result);

    // Further engagement: ask the user for another input
    char another[3];
    printf("Do you want to check another string? (yes/no): ");
    fgets(another, sizeof(another), stdin);
    
    // Convert to lowercase for case-insensitive comparison
    another[strcspn(another, "\n")] = '\0';
    if (tolower(another[0]) == 'y') {
        main(); // Recall main for another checking session (This can lead to excessive recursion but makes it lively!)
    } else {
        printf("\033[1;35mThank you for using the Palindrome Checker! Goodbye! 👋\033[0m\n");
    }

    return 0;
}