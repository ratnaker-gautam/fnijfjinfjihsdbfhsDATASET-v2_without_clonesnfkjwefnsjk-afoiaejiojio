//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to check if a string is palindrome
int isPalindrome(char str[]) {
    int left = 0;
    int right = strlen(str) - 1;
    
    while (left < right) {
        // Move the left index forward if the character is not alphanumeric
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        // Move the right index backward if the character is not alphanumeric
        while (left < right && !isalnum(str[right])) {
            right--;
        }

        // Compare the characters, ignoring case
        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }

        // Move towards the center
        left++;
        right--;
    }
    return 1; // It's a palindrome
}

// Function to clean the input string to remove non-alphanumeric characters
void cleanInput(char input[], char output[]) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            output[j++] = tolower(input[i]);
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

// Main function to interact with the user
int main() {
    char str[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("You can type a phrase or a word, and I will check if it's a palindrome.\n");
    
    printf("Please enter your string (up to %d characters): ", MAX_LENGTH - 1);
    fgets(str, sizeof(str), stdin);
    
    // Remove the newline character from fgets
    str[strcspn(str, "\n")] = 0;

    cleanInput(str, cleaned);
    
    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("'%s' is a palindrome!\n", str);
    } else {
        printf("'%s' is not a palindrome.\n", str);
    }

    return 0;
}