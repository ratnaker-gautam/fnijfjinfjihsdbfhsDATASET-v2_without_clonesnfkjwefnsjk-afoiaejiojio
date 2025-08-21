//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int isPalindrome(char str[], int start, int end);
void cleanString(const char *original, char *cleaned);

int main() {
    char input[100]; // Input string array
    char cleaned[100]; // Cleaned string array for comparisons
    
    // Prompt the user for input
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, sizeof(input), stdin);
    
    // Clean the input: remove spaces, convert to lower case
    cleanString(input, cleaned);
    
    // Get the length of the cleaned string
    int length = strlen(cleaned);
    
    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned, 0, length - 1)) {
        printf("'%s' is a palindrome.\n", input);
    } else {
        printf("'%s' is not a palindrome.\n", input);
    }

    return 0;
}

// Recursive function to check if a string is a palindrome
int isPalindrome(char str[], int start, int end) {
    // Base condition
    if (start >= end) {
        return 1; // Base case: all characters checked, it's a palindrome
    }
    
    // Check for equality in a case-insensitive way
    if (str[start] != str[end]) {
        return 0; // Not a palindrome
    }
    
    // Recursive call with narrowed indices
    return isPalindrome(str, start + 1, end - 1);
}

// Function to clean the input string: remove spaces and convert to lower case
void cleanString(const char *original, char *cleaned) {
    int j = 0;
    
    // Traverse each character of the original string
    for (int i = 0; original[i] != '\0'; i++) {
        // Ignore spaces
        if (original[i] != ' ') {
            cleaned[j] = tolower(original[i]); // Lower case conversion
            j++;
        }
    }
    
    cleaned[j] = '\0'; // Properly terminate the cleaned string
}