//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to remove non-alphanumeric characters and convert to lowercase
void cleanString(char *src, char *dest) {
    int j = 0;
    for (int i = 0; src[i] != '\0'; i++) {
        if (isalnum((unsigned char)src[i])) {
            dest[j++] = tolower((unsigned char)src[i]);
        }
    }
    dest[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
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

// Main function to drive the program
int main() {
    char input[256]; // Buffer for user input
    char cleaned[256]; // Buffer for cleaned string

    printf("Welcome to the Peaceful Palindrome Checker!\n");
    printf("I invite you to enter a serene phrase or word,\n");
    printf("And I shall find out if it reads the same backward.\n\n");

    // Loop until the user decides to quit
    while (1) {
        printf("Please enter a string to check (or type 'exit' to leave):\n");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0; 
        
        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for visiting the Peaceful Palindrome Checker!\n");
            printf("May you carry tranquility and harmony in your thoughts.\n");
            break;
        }

        // Clean the input string
        cleanString(input, cleaned);

        // Check if the cleaned string is a palindrome
        if (isPalindrome(cleaned)) {
            printf("Hooray! Your input is a palindrome.\n");
        } else {
            printf("Ah, alas! Your input is not a palindrome.\n");
        }
        
        printf("\nThank you for sharing your words with me.\n");
        printf("Let’s explore another phrase, shall we?\n");
    }

    return 0;
}