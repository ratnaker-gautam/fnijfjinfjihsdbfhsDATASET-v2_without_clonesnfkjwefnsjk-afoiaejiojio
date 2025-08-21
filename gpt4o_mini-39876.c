//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

// Function to check if a given string is a palindrome
int isPalindrome(char str[]) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Move left pointer towards right
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        // Move right pointer towards left
        while (left < right && !isalnum(str[right])) {
            right--;
        }
        // Compare characters in a case-insensitive manner
        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Function to get user input with the specified maximum length
void getInput(char str[], int maxLen) {
    printf("Enter a string (max %d characters): ", maxLen - 1);
    fgets(str, maxLen, stdin);
    // Remove the newline character if it's there
    str[strcspn(str, "\n")] = 0;
}

// Function to display the result
void displayResult(char str[], int result) {
    if (result) {
        printf("The string \"%s\" is a palindrome.\n", str);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", str);
    }
}

// Main function
int main() {
    char input[MAX_LEN];
    int result;

    printf("Welcome to the Palindrome Checker!\n");
    printf("-----------------------------------\n");

    // Loop until user decides to exit
    while (1) {
        getInput(input, MAX_LEN);
        
        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Palindrome Checker. Goodbye!\n");
            break;
        }

        // Check if the input is a palindrome
        result = isPalindrome(input);
        
        // Display the result
        displayResult(input, result);
        
        printf("\n");
    }

    return 0;
}