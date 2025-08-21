//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to convert string to lowercase and remove non-alphanumeric characters
void cleanString(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            output[j++] = tolower(input[i]);
        }
    }
    output[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to display the result
void displayResult(const char *input, int result) {
    printf("\n------ 🎇 PALINDROME CHECKER 2099 🎇 ------\n");
    printf("Input String: \"%s\"\n", input);
    if (result) {
        printf("🌌 The input is a palindrome! 🌌\n");
    } else {
        printf("🚀 The input is not a palindrome. 🚀\n");
    }
    printf("-----------------------------------------\n");
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("✨ Welcome to the Palindrome Checker 2099! ✨\n");
    printf("🌈 Please enter the string to check: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character introduced by fgets
    input[strcspn(input, "\n")] = '\0';

    cleanString(input, cleaned);
    int result = isPalindrome(cleaned);
    displayResult(input, result);

    // Futuristic enhancements can be added in the future
    printf("🛠️ Enhancements coming soon! Stay tuned for the Galactic Update! 🛠️\n");

    return 0;
}