//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to clean and prepare the string for palindrome check
void cleanString(char* original, char* processed) {
    int j = 0;
    for(int i = 0; original[i]; i++) {
        if(isalnum(original[i])) { // Only consider alphanumeric characters
            processed[j++] = tolower(original[i]); // Convert to lowercase
        }
    }
    processed[j] = '\0'; // Null terminate the cleaned string
}

// Function to check if the string is palindrome
int isPalindrome(char* str) {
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

int main() {
    char original[MAX_LENGTH];
    char processed[MAX_LENGTH];

    printf("Welcome to the C Palindrome Checker!\n");
    printf("Please enter a string (up to %d characters): ", MAX_LENGTH - 1);
    
    if (fgets(original, sizeof(original), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(original);
        if (len > 0 && original[len - 1] == '\n') {
            original[len - 1] = '\0'; 
        }

        // Clean the string for palindrome check
        cleanString(original, processed);

        // Check and respond with the result
        if (isPalindrome(processed)) {
            printf("The entered string is a palindrome!\n");
        } else {
            printf("The entered string is not a palindrome.\n");
        }
    } else {
        printf("Error reading input!\n");
    }

    return 0;
}