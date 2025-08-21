//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: excited
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function that checks if a string is a palindrome
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Skip non-alphanumeric characters
        while (left < right && !isalnum(str[left])) left++;
        while (left < right && !isalnum(str[right])) right--;

        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // it's not a palindrome
        }
        left++;
        right--;
    }
    return 1; // it's a palindrome
}

// Function to clear the input buffer
void clearInputBuffer() {
    while (getchar() != '\n'); // clear until the newline character
}

// Fun function to greet users and introduce the program
void greetUser() {
    printf("🎉 Welcome to the Ultimate Palindrome Checker! 🎉\n");
    printf("This program checks if your input is a palindrome! 🤗\n");
    printf("A palindrome is a word, phrase, number, or other sequences of characters which reads the same backward as forward.\n");
    printf("Let's get started! 🚀\n\n");
}

// Function for getting input from the user
void getUserInput(char *input, int size) {
    printf("Please enter a string (max %d characters): ", size - 1);
    fgets(input, size, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
}

// Function to display the result
void displayResult(int result) {
    if (result) {
        printf("✨ Hooray! The string is a palindrome! ✨\n");
    } else {
        printf("❌ Ups! The string is NOT a palindrome! ❌\n");
    }
}

// Main function
int main() {
    greetUser();

    // Define size for user input
    const int maxSize = 256; 
    char input[maxSize];

    while (1) {
        getUserInput(input, maxSize);
        int result = isPalindrome(input);

        displayResult(result);

        // Ask user if they want to continue
        printf("\nDo you want to check another string? (y/n): ");
        char choice;
        choice = getchar();
        clearInputBuffer(); // Clear the input buffer
        if (choice != 'y' && choice != 'Y') {
            printf("Thank you for using the Ultimate Palindrome Checker! 🎊 Goodbye! 👋\n");
            break;
        }
    }

    return 0;
}