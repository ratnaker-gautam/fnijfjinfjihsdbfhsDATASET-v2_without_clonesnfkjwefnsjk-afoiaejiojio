//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is alphanumeric
int is_alnum(char c) {
    return (isalnum(c) || isspace(c) || ispunct(c));
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int start = 0;
    int end = strlen(str) - 1;

    // Loop until start and end pointers meet in the middle
    while (start < end) {
        // If characters do not match, return false
        if (tolower(str[start]) != tolower(str[end])) {
            return 0;
        }

        // Increment start pointer and decrement end pointer
        start++;
        end--;
    }

    // If loop completes, all characters matched, return true
    return 1;
}

// Function to remove whitespaces and punctuations from a string
void remove_whitespaces_and_punctuations(char* str) {
    int i = 0, j = 0;

    // Loop through each character in the string
    while (str[i] != '\0') {
        // If character is alphanumeric, copy it to the new string
        if (is_alnum(str[i])) {
            str[j++] = str[i];
        }

        i++;
    }

    // Set null terminator for the new string
    str[j] = '\0';
}

int main() {
    char str[100];

    // Read input string from user
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Remove whitespaces and punctuations from the string
    remove_whitespaces_and_punctuations(str);

    // Check if the modified string is a palindrome
    if (is_palindrome(str)) {
        printf("The given string is a palindrome.\n");
    } else {
        printf("The given string is not a palindrome.\n");
    }

    return 0;
}