//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to clean and prepare the input string for checking
void prepareString(char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) { // Only consider alphanumeric characters
            cleaned[j++] = tolower(input[i]); // Convert to lower case
        }
    }
    cleaned[j] = '\0'; // Null terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    // Comparing characters from both ends towards the center
    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It's a palindrome!
}

// The friendly main function where our story unfolds
int main() {
    char input[256]; // Buffer for user input
    char cleaned[256]; // Buffer for cleaned-up string

    printf("Welcome to the Great Palindrome Checker!\n");
    printf("Enter a phrase or word to check if it is a palindrome:\n");

    // Get input from the user
    fgets(input, sizeof(input), stdin);

    // Prepare the string
    prepareString(input, cleaned);

    // Check and display the result
    if (isPalindrome(cleaned)) {
        printf("Hooray! '%s' is a palindrome!\n", cleaned);
    } else {
        printf("Oh no! '%s' is not a palindrome.\n", cleaned);
    }

    printf("Thank you for playing! Go out and find more palindromes!\n");
    return 0;
}