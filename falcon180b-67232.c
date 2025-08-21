//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int length = strlen(str);
    char reversedStr[MAX_LENGTH]; // Buffer to store the reversed string
    int j = 0; // Index for the reversed string
    
    // Reverse the input string
    for (int i = length - 1; i >= 0; i--) {
        char c = tolower(str[i]); // Convert to lowercase
        if (isalpha(c)) { // Check if the character is a letter
            reversedStr[j++] = c; // Add the character to the reversed string
        }
    }
    
    // Compare the input string with the reversed string
    for (int i = 0; i < length; i++) {
        char c1 = tolower(str[i]); // Convert to lowercase
        char c2 = tolower(reversedStr[i]); // Convert to lowercase
        if (c1!= c2) { // Compare the characters
            return 0; // Not a palindrome
        }
    }
    
    return 1; // Palindrome
}

int main() {
    char input[MAX_LENGTH]; // Buffer to store the input string
    
    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the newline character from the input string
    input[strcspn(input, "\n")] = '\0';
    
    // Check if the input string is a palindrome
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    
    return 0;
}