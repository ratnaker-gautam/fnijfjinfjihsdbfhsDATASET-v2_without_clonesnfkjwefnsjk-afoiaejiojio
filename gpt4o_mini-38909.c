//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function prototype
void check_palindrome(char *str);
void to_lower_case(char *str);
void remove_punctuations(char *str);

int main() {
    char input[MAX_LENGTH];

    printf("Sherlock Holmes: Enter a word or phrase, and I shall determine if it is a palindrome:\n");
    
    // Get the user's input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Call the function to check for palindrome
        check_palindrome(input);
    } else {
        printf("Alas, something went awry with the input.\n");
    }

    return 0;
}

// This function checks if the given string is a palindrome
void check_palindrome(char *str) {
    // Preprocessing: remove punctuations and convert to lower case
    remove_punctuations(str);
    to_lower_case(str);
    
    int length = strlen(str);
    int is_palindrome = 1; // Assume it is a palindrome

    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            is_palindrome = 0; // Not a palindrome
            break;
        }
    }

    if (is_palindrome) {
        printf("By Jove! The phrase \"%s\" is indeed a palindrome!\n", str);
    } else {
        printf("Oh dear! The phrase \"%s\" is not a palindrome.\n", str);
    }
}

// Converts all characters in the string to lower case
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Removes punctuations from the string
void remove_punctuations(char *str) {
    int i, j = 0;
    int length = strlen(str);
    char temp[MAX_LENGTH];

    // Iterate over the string
    for (i = 0; i < length; i++) {
        // Check if the character is alphanumeric
        if (isalnum((unsigned char)str[i])) {
            temp[j++] = str[i]; // If alphanumeric, copy to temp
        }
    }
    temp[j] = '\0'; // Null-terminate the temp string
    strcpy(str, temp); // Copy temp back to original string
}