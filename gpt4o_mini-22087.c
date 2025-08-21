//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

// Function to convert a character to lowercase
char to_lowercase(char c) {
    return (c >= 'A' && c <= 'Z') ? c + 32 : c;
}

// Function to find the length of a string excluding non-alphanumeric characters
int cleaned_length(const char *str) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (is_alphanumeric(str[i])) {
            count++;
        }
    }
    return count;
}

// Function to fill the cleaned string with alphanumeric characters in lowercase
void clean_string(const char *input, char *cleaned) {
    int index = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (is_alphanumeric(input[i])) {
            cleaned[index++] = to_lowercase(input[i]);
        }
    }
    cleaned[index] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int is_palindrome(const char *cleaned) {
    int left = 0;
    int right = strlen(cleaned) - 1;
    
    while (left < right) {
        if (cleaned[left] != cleaned[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

int main() {
    char input[256]; // To hold the user input string
    char cleaned[256]; // To hold the cleaned string without non-alphanumeric characters

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string to check if it's a palindrome:\n");

    // Get user input
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // Clean the input string and calculate the cleaned length
    clean_string(input, cleaned);
    
    // Display the cleaned string
    printf("Cleaned string for palindrome check: \"%s\"\n", cleaned);
    
    // Check if the cleaned string is a palindrome
    if (is_palindrome(cleaned)) {
        printf("The given string is a palindrome!\n");
    } else {
        printf("The given string is NOT a palindrome.\n");
    }

    return 0;
}