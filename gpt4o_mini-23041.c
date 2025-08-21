//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to clean the input string: removing non-alphanumeric characters and converting to lowercase
void cleanString(char *input, char *cleaned) {
    int j = 0;  // Index for cleaned string
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {  // Check if character is alphanumeric
            cleaned[j++] = tolower(input[i]);  // Convert to lowercase and add to cleaned
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;  // Not a palindrome
        }
    }
    return 1;  // Is a palindrome
}

// Main function
int main() {
    char input[256];      // Input string from user
    char cleaned[256];    // String after cleaning

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase or word: ");
    fgets(input, sizeof(input), stdin);  // Get user input
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline

    cleanString(input, cleaned);  // Clean the input string

    // Display cleaned string
    printf("Cleaned string for palindrome check: \"%s\"\n", cleaned);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    // Additional checks for different string inputs
    const char *testStrings[] = {
        "A man, a plan, a canal, Panama!",
        "Was it a car or a cat I saw?",
        "No lemon, no melon",
        "Hello, World!",
        "Racecar",
        "Not a palindrome!"
    };

    printf("\nTesting additional strings:\n");
    for (int i = 0; i < sizeof(testStrings) / sizeof(testStrings[0]); i++) {
        cleanString(testStrings[i], cleaned); // Clean each test string
        if (isPalindrome(cleaned)) {
            printf("\"%s\" is a palindrome!\n", testStrings[i]);
        } else {
            printf("\"%s\" is not a palindrome.\n", testStrings[i]);
        }
    }

    return 0;  // Return success
}