//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100 // Maximum input length
#define NUM_TRIES 3    // Number of allowed attempts

// Function declarations
void toLowerCase(char *str);
void removeNonAlphabets(char *str);
int isPalindrome(const char *str);
void getInput(char *input);
void displayResult(int result, const char *original);

int main() {
    char input[MAX_LENGTH];
    int tries = 0;
    int isPalin;

    printf("Welcome to the Palindrome Checker!\n");
    printf("You have %d attempts to check if a string is a palindrome.\n", NUM_TRIES);

    while (tries < NUM_TRIES) {
        getInput(input);
        isPalin = isPalindrome(input);
        displayResult(isPalin, input);
        tries++;

        if (tries < NUM_TRIES) {
            printf("Would you like to check another string? (yes/no): ");
            char choice[4];
            scanf("%3s", choice);
            if (strcmp(choice, "no") == 0) {
                printf("Thank you for using the Palindrome Checker! Goodbye!\n");
                break;
            }
        }
    }

    if (tries == NUM_TRIES) {
        printf("Maximum attempts reached. Thank you for using the Palindrome Checker!\n");
    }

    return 0;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove non-alphabetic characters from a string
void removeNonAlphabets(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0'; // Null-terminate the temp string
    strcpy(str, temp); // Copy the cleaned string back
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    char cleanString[MAX_LENGTH];
    strcpy(cleanString, str);
    toLowerCase(cleanString);
    removeNonAlphabets(cleanString);

    int len = strlen(cleanString);
    for (int i = 0; i < len / 2; i++) {
        if (cleanString[i] != cleanString[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

// Function to get input from the user
void getInput(char *input) {
    printf("Please enter a string: ");
    getchar(); // Clear newline from previous input
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character from the end of the input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

// Function to display the result of the palindrome check
void displayResult(int result, const char *original) {
    if (result) {
        printf("\"%s\" is a palindrome!\n", original);
    } else {
        printf("\"%s\" is not a palindrome.\n", original);
    }
}