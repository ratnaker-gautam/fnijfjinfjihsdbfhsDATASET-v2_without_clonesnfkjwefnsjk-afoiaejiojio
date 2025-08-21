//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to clean and prepare the input string for palindrome checking
void prepare_string(char* input, char* prepared) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Check if the character is an alphabetic character
        if (isalpha(input[i])) {
            // Convert to lowercase and store in prepared string
            prepared[j++] = tolower(input[i]);
        }
    }
    prepared[j] = '\0'; // Null-terminate the prepared string
}

// Function to check if a string is a palindrome
int is_palindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;
    
    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    
    return 1; // It is a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char prepared[MAX_LENGTH];
    
    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase: ");
    
    // Take input from the user
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;
    
    // Prepare the string for palindrome checking
    prepare_string(input, prepared);
    
    // Display the cleaned string
    printf("Prepared String: %s\n", prepared);
    
    // Check if the prepared string is a palindrome
    if (is_palindrome(prepared)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    printf("Thank you for using the Palindrome Checker!\n");
    
    // This message is to demonstrate the boundary of the program
    printf("Exiting the program. Have a great day!\n");
    
    return 0;
}