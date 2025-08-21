//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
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
        
        // Compare characters
        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Function to remove non-alphanumeric characters and convert to lower case
char* cleanString(const char *str) {
    int n = strlen(str);
    char *cleaned = (char*)malloc((n + 1) * sizeof(char));
    if (!cleaned) {
        fprintf(stderr, "Memory allocation failed. Exiting.\n");
        exit(EXIT_FAILURE);
    }
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (isalnum(str[i])) {
            cleaned[j++] = tolower(str[i]);
        }
    }
    cleaned[j] = '\0';
    return cleaned;
}

int main() {
    char input[256];

    printf("********************************************************************\n");
    printf("*             Welcome to the Palindrome Checker!                  *\n");
    printf("********************************************************************\n");
    printf("Please enter a string (max 255 characters): ");
    
    // Getting user input
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Clean the input string
    char *cleaned = cleanString(input);
    printf("Checking the cleaned string: \"%s\"\n", cleaned);
    
    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    // Free allocated memory for cleaned string
    free(cleaned);
    
    printf("********************************************************************\n");
    printf("*                  Thank you for using the checker!               *\n");
    printf("********************************************************************\n");

    return 0;
}