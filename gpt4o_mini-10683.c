//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isPalindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Skip non-alphanumeric characters
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        while (left < right && !isalnum(str[right])) {
            right--;
        }

        // Check characters
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    
    return 1; // It is a palindrome
}

void freeResources(char *str) {
    if (str != NULL) {
        free(str);
    }
}

int main() {
    char *inputString = NULL;
    size_t bufferSize = 0;
    
    printf("Welcome to the C Palindrome Checker!\n");
    printf("Enter a string to check if it is a palindrome:\n");
    
    // Dynamically allocate memory for input
    inputString = (char *)malloc(256 * sizeof(char));
    if (inputString == NULL) {
        printf("Memory allocation failed!\n");
        return 1; // Exit if memory allocation fails
    }
    
    if (fgets(inputString, 256, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(inputString);
        if (len > 0 && inputString[len - 1] == '\n') {
            inputString[len - 1] = '\0';
        }
        
        // Convert input to lowercase
        toLowercase(inputString);
        
        // Check if the input string is a palindrome
        if (isPalindrome(inputString)) {
            printf("The string \"%s\" is a palindrome!\n", inputString);
        } else {
            printf("The string \"%s\" is not a palindrome.\n", inputString);
        }
    } else {
        printf("Error reading input!\n");
    }
    
    // Free allocated memory
    freeResources(inputString);
    
    printf("Thank you for using the C Palindrome Checker. Goodbye!\n");
    return 0;
}