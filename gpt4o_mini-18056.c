//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100 // Maximum length for the input string

// Function prototypes
void clearInputBuffer();
void getInputString(char *input);
void preprocessString(const char *input, char *processed);
int isPalindrome(const char *processed);

int main() {
    char input[MAX_LENGTH];
    char processed[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a word or phrase (max %d characters): \n", MAX_LENGTH - 1);

    getInputString(input); // Get the user input

    // Processing the input string to make it suitable for palindrome checking
    preprocessString(input, processed);

    // Checking if the processed string is a palindrome
    if (isPalindrome(processed)) {
        printf("The input '%s' is a palindrome!\n", input);
    } else {
        printf("The input '%s' is NOT a palindrome.\n", input);
    }

    return 0;
}

// Function to clear the input buffer
void clearInputBuffer() {
    while (getchar() != '\n'); // Clear the input buffer by reading until a newline
}

// Function to get the input string from the user
void getInputString(char *input) {
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove the trailing newline character
}

// Function to preprocess the string: remove non-alphanumeric characters and convert to lowercase
void preprocessString(const char *input, char *processed) {
    int j = 0; // Index for the processed string
    for (int i = 0; input[i]; i++) {
        if (isalnum((unsigned char)input[i])) { // Check if the character is alphanumeric
            processed[j++] = tolower((unsigned char)input[i]); // Convert to lowercase and add to processed
        }
    }
    processed[j] = '\0'; // Null terminate the processed string
}

// Function to check if the string is a palindrome
int isPalindrome(const char *processed) {
    int left = 0; // Start pointer
    int right = strlen(processed) - 1; // End pointer

    while (left < right) {
        if (processed[left] != processed[right]) { // Compare characters
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It's a palindrome
}