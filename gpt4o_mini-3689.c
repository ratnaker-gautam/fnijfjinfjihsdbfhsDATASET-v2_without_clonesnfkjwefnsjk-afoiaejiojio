//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void clearBuffer();
int isPalindrome(const char *str);
void toLowerCaseString(char *str);
void removeWhitespace(char *str);
void displayResult(const char *str, int result);

// Main function: Entry point of the program
int main() {
    char inputString[256]; // Buffer to hold the user's input with a reasonable limit

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string to check if it's a palindrome:\n");

    // Read user input using fgets, which is safer than gets
    if (fgets(inputString, sizeof(inputString), stdin) != NULL) {
        clearBuffer(); // Clear the input buffer of stray characters

        // Clean the input string for spaces and convert to lowercase
        char cleanedString[256];
        strcpy(cleanedString, inputString);
        removeWhitespace(cleanedString);
        toLowerCaseString(cleanedString);

        // Check if the processed string is a palindrome
        int result = isPalindrome(cleanedString);
        displayResult(cleanedString, result);
    } else {
        printf("Input reading failed!\n");
    }

    return 0; // Indicate that the program finished successfully
}

// Function to clear the input buffer (if needed)
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Discard characters until newline or EOF
}

// Function to determine if a string is a palindrome
int isPalindrome(const char *str) {
    int left = 0; // Starting index for comparison
    int right = strlen(str) - 1; // Ending index for comparison

    // Compare characters from both ends toward the center
    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Function to convert a string to lowercase
void toLowerCaseString(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]); // Use tolower function
    }
}

// Function to remove whitespace from a string
void removeWhitespace(char *str) {
    char temp[256]; // Temporary array to hold the non-whitespace characters
    int j = 0; // Index for temp array
    
    for (int i = 0; str[i]; i++) {
        if (!isspace((unsigned char)str[i])) { // Check if the character is not whitespace
            temp[j++] = str[i]; // Copy non-whitespace characters
        }
    }
    temp[j] = '\0'; // Null-terminate the temporary array
    strcpy(str, temp); // Copy the cleaned string back to the original
}

// Function to display the result of the palindrome check
void displayResult(const char *str, int result) {
    if (result) {
        printf("The processed string '%s' is a palindrome!\n", str);
    } else {
        printf("The processed string '%s' is not a palindrome.\n", str);
    }
}