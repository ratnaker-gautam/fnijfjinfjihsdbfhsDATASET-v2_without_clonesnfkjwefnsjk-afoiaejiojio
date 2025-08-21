//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is alphanumeric
int isAlphanumeric(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

// Function to convert a character to lowercase
char toLower(char c) {
    return (c >= 'A' && c <= 'Z') ? c + 32 : c;
}

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Move left pointer to the right if it's not alphanumeric
        while (left < right && !isAlphanumeric(str[left])) {
            left++;
        }

        // Move right pointer to the left if it's not alphanumeric
        while (left < right && !isAlphanumeric(str[right])) {
            right--;
        }

        // Compare characters in lowercase
        if (toLower(str[left]) != toLower(str[right])) {
            return 0; // Not a palindrome
        }

        left++;
        right--;
    }
    return 1; // It's a palindrome!
}

// Main function
int main() {
    char input[256]; // Buffer for user input

    printf("🎉 Welcome to the Palindrome Checker! 🎉\n");
    printf("Please enter a string (or type 'exit' to leave): ");

    while (1) {
        // Read user input
        fgets(input, sizeof(input), stdin);

        // Remove the newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("👋 Thank you for playing! Have a fantastic day! 🌈\n");
            break;
        }

        // Check if the input string is a palindrome
        if (isPalindrome(input)) {
            printf("🎊 Hooray! \"%s\" is a palindrome! 🎊\n", input);
        } else {
            printf("😞 Oh no! \"%s\" is not a palindrome. Better luck next time! 😄\n", input);
        }

        // Prompt again
        printf("\nPlease enter another string (or type 'exit' to leave): ");
    }

    return 0;
}