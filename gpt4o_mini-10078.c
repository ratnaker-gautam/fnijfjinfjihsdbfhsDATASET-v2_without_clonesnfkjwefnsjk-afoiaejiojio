//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// A whimsical journey through the land of Palindromes
void welcomeMessage() {
    printf("********************************************\n");
    printf("*        Welcome to the Palindrome        *\n");
    printf("*                 Checker!                 *\n");
    printf("********************************************\n\n");
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    // Set pointers for the start and end of the string
    int left = 0; 
    int right = strlen(str) - 1;

    // While the two pointers do not cross
    while (left < right) {
        // Ignore non-alphanumeric characters
        while (left < right && !isalnum((unsigned char)str[left])) left++;
        while (left < right && !isalnum((unsigned char)str[right])) right--;

        // Compare the characters
        if (tolower((unsigned char)str[left]) != tolower((unsigned char)str[right])) {
            return 0;  // Not a palindrome
        }

        // Move towards the middle
        left++;
        right--;
    }
    return 1;  // It's a palindrome
}

int main() {
    char input[256];  // Array to hold user input

    // Display welcome message
    welcomeMessage();

    // Prompt user for input
    printf("Enter a string (type 'exit' to leave): ");
    while (fgets(input, sizeof(input), stdin)) {
        // Remove trailing newline character if present
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Farewell, brave palindrome seeker!\n");
            break;
        }

        // Call the palindrome checking function
        if (isPalindrome(input)) {
            printf("✨ Huzzah! The string '%s' is a palindrome! ✨\n", input);
        } else {
            printf("😞 Alas! The string '%s' is not a palindrome. 😞\n", input);
        }

        // Prompt for new input
        printf("\nEnter another string (type 'exit' to leave): ");
    }
    
    return 0;  // End of the journey
}