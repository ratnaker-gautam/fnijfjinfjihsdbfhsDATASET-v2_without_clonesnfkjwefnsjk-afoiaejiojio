//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to preprocess the string
void preprocess(const char *original, char *processed) {
    int j = 0;
    
    for (int i = 0; original[i] != '\0'; i++) {
        // Convert to lowercase and ignore non-alphabetic characters
        if (isalpha(original[i])) {
            processed[j++] = tolower(original[i]);
        }
    }
    processed[j] = '\0'; // Null-terminate the processed string
}

// Function to check if the given string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// A little story to engage the user
void tell_story() {
    printf("Once upon a time in a land of code, there lived a curious programmer.\n");
    printf("One day, they stumbled upon a peculiar quest: to check if a string was a palindrome.\n");
    printf("Off they went on their journey to solve this mystery!\n\n");
}

int main() {
    char original[256]; // Input string from the user
    char processed[256]; // Processed string to check for palindrome

    tell_story(); // Engage the user with a story

    // Asking for the user's input
    printf("Enter a string: ");
    fgets(original, sizeof(original), stdin);
    
    // Removing the newline character if present
    original[strcspn(original, "\n")] = 0;

    // Preprocessing the string
    preprocess(original, processed);

    // Check if the processed string is a palindrome
    if (is_palindrome(processed)) {
        printf("The string \"%s\" is a palindrome!\n", original);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", original);
    }

    // Adding a whimsical ending to the story
    printf("And so, the programmer learned that every word has a story, some of which are told forwards and backwards.\n");
    printf("Remember, in the world of strings, even the smallest ones can hold the deepest secrets.\n");
    
    return 0; // Return success
}