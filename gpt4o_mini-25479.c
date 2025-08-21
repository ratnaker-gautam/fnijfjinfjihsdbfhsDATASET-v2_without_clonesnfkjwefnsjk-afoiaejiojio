//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to convert a character to lowercase and handle non-alphanumeric characters
char toLowerAndClean(char ch) {
    if (isalnum(ch)) {
        return tolower(ch);
    }
    return '\0'; // Return null character for non-alphanumeric characters
}

// Function to check if a string is a palindrome 
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;
    
    while (left < right) {
        // Move left pointer to the next valid character
        while (left < right && toLowerAndClean(str[left]) == '\0') {
            left++;
        }
        
        // Move right pointer to the previous valid character
        while (left < right && toLowerAndClean(str[right]) == '\0') {
            right--;
        }
        
        // Compare characters at left and right pointers
        if (toLowerAndClean(str[left]) != toLowerAndClean(str[right])) {
            return 0; // Not a palindrome
        }
        
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Function to get user input from the terminal
void getInput(char *buffer, int maxLength) {
    printf("Enter a string: ");
    fgets(buffer, maxLength, stdin);
    
    // Remove newline character if present
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
}

// Main function
int main() {
    char inputString[MAX_LENGTH];
    
    getInput(inputString, MAX_LENGTH);
    
    // Check if the input string is a palindrome
    if (isPalindrome(inputString)) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}