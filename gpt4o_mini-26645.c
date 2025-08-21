//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function Declarations
void clearBuffer();
void toLowerAndTrim(char *str, char *result);
int isPalindrome(const char *str);
void displayResult(const char *original, int result);

int main() {
    char input[MAX_LENGTH];
    char cleanedInput[MAX_LENGTH];
    
    printf("🎉 Welcome to the Energetic Palindrome Checker! 🎉\n");
    printf("Let's check if your word or phrase is a palindrome.\n");
    
    printf("Input your word or phrase (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove trailing newline character from fgets
    input[strcspn(input, "\n")] = '\0';

    toLowerAndTrim(input, cleanedInput);
    
    int isPalin = isPalindrome(cleanedInput);
    displayResult(input, isPalin);
    
    printf("🔥 Thanks for using the Energetic Palindrome Checker! Come back soon! 🔥\n");
    
    return 0;
}

// Function to clean the input: lowercases and remove non-alphabetical characters
void toLowerAndTrim(char *str, char *result) {
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (isalpha((unsigned char)str[i])) { // Check if character is an alphabet
            result[j++] = tolower((unsigned char)str[i]); // Convert to lowercase
        }
    }
    result[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to display whether the original input is a palindrome
void displayResult(const char *original, int result) {
    if (result) {
        printf("🎊 The phrase \"%s\" is a palindrome! 🎊\n", original);
    } else {
        printf("💥 The phrase \"%s\" is NOT a palindrome. 💥\n", original);
    }
}

// Function to clear the input buffer (not used currently)
void clearBuffer() {
    while (getchar() != '\n'); // Clear buffer
}