//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function declarations
void clearInputBuffer();
void sanitizeInput(char *input);
int isPalindrome(const char *str);
void toLowerCase(char *str);
void stripNonAlphanumeric(char *src, char *dest);

int main() {
    char input[MAX_LENGTH];
    char sanitizedInput[MAX_LENGTH];
    
    printf("Welcome to the Paranoid Palindrome Checker!\n");
    printf("Please enter a string (max %d characters):\n", MAX_LENGTH-1);
    
    fgets(input, sizeof(input), stdin);
    
    // Clear any newline characters from fgets
    input[strcspn(input, "\n")] = 0;
    
    // Sanitize input
    sanitizeInput(input);
    
    // Check if string is empty after sanitization
    if (strlen(input) == 0) {
        printf("You seem to have entered an empty string after sanitization. Please try again!\n");
        return 1;
    }
    
    // Prepare a stripped string
    char strippedInput[MAX_LENGTH];
    stripNonAlphanumeric(input, strippedInput);
    
    if (isPalindrome(strippedInput)) {
        printf("The string \"%s\" is a palindrome! Amazing!\n", input);
    } else {
        printf("The string \"%s\" is NOT a palindrome! Sigh...\n", input);
    }
    
    printf("Thank you for using the Paranoid Palindrome Checker. Stay safe!\n");
    return 0;
}

void sanitizeInput(char *input) {
    // Ensure only valid characters are in the input
    for (int i = 0; input[i]; i++) {
        if (!isalnum(input[i]) && !isspace(input[i])) {
            printf("Found an invalid character (%c) in your input! Please enter alphanumeric characters only!\n", input[i]);
            exit(1);
        }
    }
    toLowerCase(input);
}

void toLowerCase(char *str) {
    // Convert string to lower case
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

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
    return 1; // It's a palindrome
}

void stripNonAlphanumeric(char *src, char *dest) {
    int j = 0;
    for (int i = 0; src[i] != '\0'; i++) {
        if (isalnum((unsigned char) src[i])) {
            dest[j++] = src[i];
        }
    }
    dest[j] = '\0'; // Null-terminate the stripped string
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}