//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void clearBuffer() {
    while (getchar() != '\n');  // Clearing the input buffer
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);  // Convert to lowercase for comparison
    }
}

void removeSpaces(char *str) {
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isspace(str[i])) {    // Skip spaces
            str[j++] = str[i];
        }
    }
    str[j] = '\0';                // Null terminate the string
}

int isPalindrome(const char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        if (str[start] != str[end]) {
            return 0;  // Not a palindrome
        }
        start++;
        end--;
    }
    return 1;  // It's a palindrome!
}

void promptUserForInput() {
    char input[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase or word (or type 'exit' to quit): ");
    
    while (1) {
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Palindrome Checker! Goodbye!\n");
            break;
        }

        char processedInput[MAX_LENGTH];
        strcpy(processedInput, input);  // Copy input to another string for processing

        removeSpaces(processedInput);  // Remove spaces
        toLowerCase(processedInput);    // Convert to lowercase

        // Check if the processed string is a palindrome
        if (isPalindrome(processedInput)) {
            printf("Hooray! The string '%s' is a palindrome!\n", input);
        } else {
            printf("Oops! The string '%s' is NOT a palindrome.\n", input);
        }

        printf("\nPlease enter another phrase or word (or type 'exit' to quit): ");
    }
}

int main() {
    promptUserForInput();  // Start the palindrome checker
    return 0;             // Exit the program
}