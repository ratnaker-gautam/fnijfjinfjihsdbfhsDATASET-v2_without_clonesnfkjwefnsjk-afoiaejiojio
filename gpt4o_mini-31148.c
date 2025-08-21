//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    int left = 0;                // Start pointer
    int right = strlen(str) - 1; // End pointer

    // Check characters from both ends
    while (left < right) {
        // Move left pointer to the next valid character
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        // Move right pointer to the previous valid character
        while (left < right && !isalnum(str[right])) {
            right--;
        }
        // Convert to lower case for case-insensitivity
        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }
        left++;   // Move towards the center from left
        right--;  // Move towards the center from right
    }

    return 1; // Is a palindrome
}

// Function to clear the standard input buffer
void clearInputBuffer() {
    while (getchar() != '\n');
}

// Main function
int main() {
    char input[256]; // Declare a buffer for the input string
    char choice;     // Variable to store user's choice for continuation

    // Title of the program
    printf("***********************************\n");
    printf("*         Palindrome Checker      *\n");
    printf("***********************************\n");

    do {
        // Prompt user for input
        printf("Enter a string: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = 0; 

        // Check if the string is a palindrome
        if (isPalindrome(input)) {
            printf("\"%s\" is a palindrome.\n", input);
        } else {
            printf("\"%s\" is not a palindrome.\n", input);
        }

        // Ask user if they want to check another string
        printf("Do you want to check another string? (y/n): ");
        choice = getchar();
        clearInputBuffer();  // Clear the input buffer before next input

    } while (choice == 'y' || choice == 'Y');

    // Farewell message
    printf("Thank you for using the Palindrome Checker!\n");
    return 0;
}