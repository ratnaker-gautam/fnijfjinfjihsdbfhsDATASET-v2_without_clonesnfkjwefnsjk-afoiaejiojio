//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void cleanInput(char *input, char *cleaned);
int isPalindrome(const char *str);
void toLowerCase(char *str);
void printResult(const char *original, int result);

// Main function to drive the program
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker, inspired by the great Don Knuth!\n");
    printf("Please enter a string (up to %d characters): ", MAX_LENGTH - 1);
    
    // Read input from the user
    if (fgets(input, MAX_LENGTH, stdin) != NULL) {
        cleanInput(input, cleaned);
        
        int palindromeStatus = isPalindrome(cleaned);
        
        // Print the result based on palindrome status
        printResult(input, palindromeStatus);
    } else {
        printf("Input error. Please try again.\n");
    }
    
    return 0;
}

// Function to clean the input string
void cleanInput(char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_LENGTH; i++) {
        char current = input[i];
        if (isalnum(current)) {
            cleaned[j++] = tolower(current); // Convert to lower case
        }
    }
    cleaned[j] = '\0'; // Null terminate the cleaned string
}

// Function to check if the string is a palindrome
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;
    
    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It's a palindrome
}

// Function to print the result of the palindrome check
void printResult(const char *original, int result) {
    if (result) {
        printf("\"%s\" is a palindrome!\n", original);
    } else {
        printf("\"%s\" is not a palindrome.\n", original);
    }
}