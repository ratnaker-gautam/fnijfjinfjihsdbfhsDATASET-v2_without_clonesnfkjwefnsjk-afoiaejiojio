//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to convert a string to lowercase and filter out non-alphanumeric characters
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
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
    char cleaned[MAX_LENGTH];

    printf("Welcome to the Grateful Palindrome Checker!\n");
    printf("Please enter a string to check if it is a palindrome:\n");

    // Taking input from the user
    if (fgets(input, MAX_LENGTH, stdin) == NULL) {
        printf("An error occurred while reading your input. Please try again!\n");
        return 1;
    }

    // Remove the newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Clean the input to handle cases sensitively and ignore non-alphanumeric characters
    cleanString(input, cleaned);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The string '%s' is a palindrome! Thank you for sharing it with us!\n", input);
    } else {
        printf("The string '%s' is not a palindrome, but we appreciate your participation!\n", input);
    }

    // Gracious closure
    printf("We are grateful for your time! Have a wonderful day!\n");
    return 0;
}