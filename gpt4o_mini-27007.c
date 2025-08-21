//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function to clean and prepare the string for palindrome checking
void clean_string(char *original, char *cleaned) {
    int j = 0; // index for cleaned string
    for (int i = 0; original[i] != '\0'; i++) {
        if (isalnum(original[i])) {
            cleaned[j++] = tolower(original[i]); // convert to lower case
        }
    }
    cleaned[j] = '\0'; // null terminate the cleaned string
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to visualize the process of palindrome verification
void visualize_verification(const char *original, const char *cleaned, int palin) {
    printf("\nVerifying if the original string \"%s\" is a palindrome...\n", original);
    printf("Cleaned string for comparison: \"%s\"\n", cleaned);
    
    if (palin) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome!\n");
    }
}

// Main function to execute the palindrome check
int main() {
    char original[MAX_SIZE];
    char cleaned[MAX_SIZE];
    
    printf("Welcome to the Palindrome Checker by Claude Shannon!\n");
    printf("Enter a string to check if it is a palindrome: ");
    
    // Getting input from the user
    if (fgets(original, sizeof(original), stdin) != NULL) {
        original[strcspn(original, "\n")] = 0; // Remove the newline character
        
        // Clean the original string
        clean_string(original, cleaned);
        
        // Check if the cleaned string is a palindrome
        int palindrome = is_palindrome(cleaned);
        
        // Visualize the verification process
        visualize_verification(original, cleaned, palindrome);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS; // Successful execution
}