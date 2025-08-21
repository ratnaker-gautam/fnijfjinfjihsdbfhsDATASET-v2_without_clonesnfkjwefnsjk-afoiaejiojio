//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void toLowerCase(char *str);
void removeNonAlphanumeric(char *str);
int isPalindrome(const char *str);
void checkPalindrome(const char *input);

int main() {
    char input[256];

    // The main driving mathematical theorem of our program 
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, sizeof(input), stdin);
    
    // Clean and check for palindrome status
    checkPalindrome(input);

    return 0;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove non-alphanumeric characters from a string
void removeNonAlphanumeric(char *str) {
    char temp[256];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0'; // Null-terminate the string
    strcpy(str, temp); // Copy the filtered string back
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to check if the cleaned string is a palindrome
void checkPalindrome(const char *input) {
    char cleaned[256];
    strcpy(cleaned, input);
    
    // Step 1: Lowercase transformation
    toLowerCase(cleaned);

    // Step 2: Remove non-alphanumeric characters
    removeNonAlphanumeric(cleaned);

    // Step 3: Palindrome verification
    if (isPalindrome(cleaned)) {
        printf("The original input is a palindrome!\n");
    } else {
        printf("The original input is not a palindrome!\n");
    }
}