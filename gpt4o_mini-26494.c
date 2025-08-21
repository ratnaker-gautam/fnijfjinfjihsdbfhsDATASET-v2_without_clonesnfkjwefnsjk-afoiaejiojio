//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to duplicate every character in a string
char* duplicateCharacters(const char *str) {
    int n = strlen(str);
    char *duplicated = malloc(n * 2 + 1); // Each character will be duplicated, plus the null terminator
    if (!duplicated) return NULL; // Handle memory allocation failure

    char *ptr = duplicated;
    for (int i = 0; i < n; i++) {
        *ptr++ = str[i];
        *ptr++ = str[i]; // Duplicate the character
    }
    *ptr = '\0'; // Null terminate the string
    return duplicated;
}

// Function to count vowels in a string
int countVowels(const char *str) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        char ch = tolower(str[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
    }
    return count;
}

// Main function to orchestrate string manipulations
int main() {
    char original[256];

    printf("Enter a string (up to 255 characters): ");
    fgets(original, sizeof(original), stdin);
    
    // Remove newline character from fgets
    size_t length = strlen(original);
    if (length > 0 && original[length - 1] == '\n') {
        original[length - 1] = '\0';
    }

    // Make a working copy of the string
    char *workingCopy = strdup(original);
    if (workingCopy == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    printf("\nOriginal String: %s\n", workingCopy);

    // Reverse the string
    reverseString(workingCopy);
    printf("Reversed String: %s\n", workingCopy);

    // Convert to lowercase
    toLowerCase(workingCopy);
    printf("Lowercase String: %s\n", workingCopy);

    // Convert to uppercase
    toUpperCase(workingCopy);
    printf("Uppercase String: %s\n", workingCopy);

    // Duplicate characters
    char *duplicatedString = duplicateCharacters(original);
    if (duplicatedString) {
        printf("Duplicated Characters: %s\n", duplicatedString);
        free(duplicatedString); // Free allocated memory
    }

    // Count vowels
    int vowelCount = countVowels(original);
    printf("Number of vowels: %d\n", vowelCount);

    free(workingCopy); // Free allocated memory for workingCopy

    printf("\nMind-bending String Manipulations Complete!\n");
    return 0;
}