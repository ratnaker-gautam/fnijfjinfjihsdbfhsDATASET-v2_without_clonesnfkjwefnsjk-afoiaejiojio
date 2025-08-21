//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Function to normalize the string by removing non-alphanumeric characters
// and converting it to lowercase.
void normalizeString(const char* input, char* normalized) {
    int index = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum((unsigned char)input[i])) {
            normalized[index++] = tolower((unsigned char)input[i]);
        }
    } 
    normalized[index] = '\0'; // Null-terminate the normalized string
}

// Function to check if a string is a palindrome
bool isPalindrome(const char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return false; // Mismatch found
        }
    }
    return true; // No mismatches, thus it is a palindrome
}

// Function to report the result of the palindrome check
void palindromeResult(const char* original, const char* normalized) {
    if (isPalindrome(normalized)) {
        printf("\"%s\" is a palindrome.\n", original);
    } else {
        printf("\"%s\" is not a palindrome.\n", original);
    }
}

int main() {
    char input[256]; // Array to hold the user input
    char normalized[256]; // Array to hold the normalized string
  
    printf("Enter a string to check if it is a palindrome:\n");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from fgets
    input[strcspn(input, "\n")] = 0; 
   
    // Normalize the input string
    normalizeString(input, normalized);
    
    // Check palindrome and display the result
    palindromeResult(input, normalized);
    
    return 0;
}