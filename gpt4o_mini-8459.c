//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to convert string to lowercase
void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to remove non-alphanumeric characters
void sanitizeString(char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if (isalnum((unsigned char)input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; 
}

// Function to check if the sanitized string is palindrome
int isPalindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char sanitized[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Removing newline character from fgets
    input[strcspn(input, "\n")] = '\0';

    toLowerCase(input);
    sanitizeString(input, sanitized);

    if (isPalindrome(sanitized)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}