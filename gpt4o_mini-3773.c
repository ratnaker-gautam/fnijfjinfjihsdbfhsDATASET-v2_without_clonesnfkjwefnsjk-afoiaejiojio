//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function prototypes
void convertToLowercase(char *str);
void removeSpaces(char *str);
int isPalindrome(const char *str);
void getInput(char *input, int size);
void displayResult(int result);

int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("You can check if a string is a palindrome.\n\n");

    while (1) {
        getInput(input, MAX_LENGTH);

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Palindrome Checker! Goodbye!\n");
            break;
        }

        // Call the palindrome checking function
        int result = isPalindrome(input);

        // Display the result
        displayResult(result);
        printf("\nEnter another string or type 'exit' to quit:\n");
    }

    return 0;
}

// Function to convert a string to lowercase
void convertToLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to remove spaces from a string
void removeSpaces(char *str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (str[i] != ' ') {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}

// Function to check if a given string is a palindrome
int isPalindrome(const char *str) {
    char cleanedStr[MAX_LENGTH];
    strncpy(cleanedStr, str, MAX_LENGTH);
    
    // Convert the string to lowercase and remove spaces
    convertToLowercase(cleanedStr);
    removeSpaces(cleanedStr);

    int len = strlen(cleanedStr);
    for (int i = 0; i < len / 2; i++) {
        if (cleanedStr[i] != cleanedStr[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to get input from the user
void getInput(char *input, int size) {
    printf("Please enter a string (type 'exit' to quit): ");
    fgets(input, size, stdin);
    
    // Remove the trailing newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

// Function to display the result of palindrome checking
void displayResult(int result) {
    if (result) {
        printf("The given string is a palindrome.\n");
    } else {
        printf("The given string is not a palindrome.\n");
    }
}