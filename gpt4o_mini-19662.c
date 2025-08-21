//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to convert a string to lowercase and remove non-alphanumeric characters
void preprocessString(char *str, char *processed) {
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        // Convert to lowercase and keep only alphanumeric characters
        if (isalnum((unsigned char)str[i])) {
            processed[j++] = tolower((unsigned char)str[i]);
        }
    }
    processed[j] = '\0'; // Null-terminate the processed string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

// Function to display a retro-style title
void displayTitle() {
    printf("****************************************\n");
    printf("*             PALINDROME CHECKER      *\n");
    printf("*               By: Your Name         *\n");
    printf("****************************************\n\n");
}

// Function to get input string from user
void getInput(char *input, size_t size) {
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, size, stdin);
    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;
}

int main() {
    char original[MAX_LENGTH];
    char processed[MAX_LENGTH];

    displayTitle();
    
    // Get input from the user
    getInput(original, sizeof(original));
    
    // Preprocess the string to ignore cases and non-alphanumeric characters
    preprocessString(original, processed);

    // Check if the processed string is a palindrome
    if (isPalindrome(processed)) {
        printf("The string \"%s\" is a palindrome!\n", original);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", original);
    }

    // Show retro-style closing message
    printf("\n****************************************\n");
    printf("*          THANK YOU FOR CHECKING!    *\n");
    printf("****************************************\n");
    
    return 0;
}