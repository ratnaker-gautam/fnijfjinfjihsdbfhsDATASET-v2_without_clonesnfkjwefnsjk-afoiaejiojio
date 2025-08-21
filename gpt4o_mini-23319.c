//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove non-alphanumeric characters from a string
void cleanString(char *src, char *dest) {
    int j = 0;
    for (int i = 0; src[i]; i++) {
        if (isalnum(src[i])) {
            dest[j++] = src[i];
        }
    }
    dest[j] = '\0'; // Null terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function to execute the palindrome check
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    // Getting user input
    printf("Enter a phrase: ");
    fgets(input, MAX_LENGTH, stdin);

    // Clean and convert the input to lowercase
    toLowerCase(input);
    cleanString(input, cleaned);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The phrase is a palindrome.\n");
    } else {
        printf("The phrase is not a palindrome.\n");
    }

    return 0;
}