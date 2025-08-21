//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to clean the input string
void cleanString(char *str, char *cleaned) {
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (isalnum(str[i])) { // Checking if the character is alphanumeric
            cleaned[j++] = tolower(str[i]); // Convert to lowercase
        }
    }
    cleaned[j] = '\0'; // Terminate cleaned string
}

// Function to check if the string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

int main() {
    // Welcome message
    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string, and I'll tell you if it's a palindrome! (type 'exit' to quit)\n");

    char input[256];
    char cleaned[256]; // To store the cleaned string

    while (1) {
        printf("Your string: ");
        fgets(input, sizeof(input), stdin); // Get input from user
        input[strcspn(input, "\n")] = 0; // Remove newline character if present

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Remember, life is a palindrome! \n");
            break; // Exit the loop
        }

        // Clean the input
        cleanString(input, cleaned);

        // Check if it's a palindrome
        if (isPalindrome(cleaned)) {
            printf("Hooray! \"%s\" is a palindrome! 🎉\n", input);
        } else {
            printf("Oops! \"%s\" is not a palindrome. 😢\n", input);
        }
    }

    return 0; // Program completed successfully
}