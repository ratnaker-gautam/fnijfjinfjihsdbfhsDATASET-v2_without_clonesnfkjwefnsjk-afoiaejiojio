//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to get input from the user
void getInput(char *input, size_t size) {
    printf("Enter a string (max %zu characters): ", size - 1);
    fgets(input, size, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline
}

// Function to calculate the length of a string
size_t stringLength(const char *str) {
    return strlen(str);
}

// Function to concatenate two strings
void concatenateStrings(const char *str1, const char *str2, char *result) {
    strcpy(result, str1); // Copy first string
    strcat(result, str2); // Concatenate second string
}

// Function to reverse a string
void reverseString(const char *str, char *result) {
    size_t len = stringLength(str);
    for (size_t i = 0; i < len; i++) {
        result[i] = str[len - 1 - i];
    }
    result[len] = '\0'; // Null-terminate the reversed string
}

// Function to convert string to uppercase
void toUpperCase(const char *str, char *result) {
    size_t len = stringLength(str);
    for (size_t i = 0; i < len; i++) {
        result[i] = (str[i] >= 'a' && str[i] <= 'z') ? str[i] - 32 : str[i];
    }
    result[len] = '\0'; // Null-terminate the uppercase string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    size_t len = stringLength(str);
    for (size_t i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to print the results
void printResults(const char *original, const char *concatenated, const char *reversed, const char *uppercased, int palindrome) {
    printf("\nOriginal String: %s\n", original);
    printf("Concatenated String: %s\n", concatenated);
    printf("Reversed String: %s\n", reversed);
    printf("Uppercased String: %s\n", uppercased);
    printf("Is Palindrome: %s\n", palindrome ? "Yes" : "No");
}

int main() {
    const size_t SIZE = 256;
    char str1[SIZE], str2[SIZE];
  
    // Get two strings from user
    getInput(str1, SIZE);
    getInput(str2, SIZE);
  
    // Prepare buffer for results
    char concatenated[SIZE * 2], reversed[SIZE], uppercased[SIZE];

    // Perform string manipulations
    concatenateStrings(str1, str2, concatenated);
    reverseString(str1, reversed);
    toUpperCase(str1, uppercased);
    int palindrome = isPalindrome(str1);
  
    // Print the results
    printResults(str1, concatenated, reversed, uppercased, palindrome);
  
    return 0;
}