//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to get the length of a string
int getStringLength(const char *str) {
    return strlen(str);
}

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to toggle the case of characters in a string
void toggleCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = isupper(str[i]) ? tolower(str[i]) : toupper(str[i]);
    }
}

// Function to concatenate two strings
char* concatenateStrings(const char *str1, const char *str2) {
    char *result = (char *)malloc(strlen(str1) + strlen(str2) + 1);
    if (result == NULL) {
        perror("Unable to allocate memory for string concatenation");
        exit(EXIT_FAILURE);
    }
    strcpy(result, str1);
    strcat(result, str2);
    return result;
}

// Function to convert a string to uppercase
void convertToUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to count vowels in a string
int countVowels(const char *str) {
    int count = 0;
    const char *vowels = "AEIOUaeiou";
    for (int i = 0; str[i]; i++) {
        if (strchr(vowels, str[i])) {
            count++;
        }
    }
    return count;
}

// Shape-shifting function demonstrating multiple string manipulations
void shapeShiftingString(char *str) {
    printf("Original String: %s\n", str);
    
    // Reverse
    reverseString(str);
    printf("Reversed String: %s\n", str);
    
    // Toggle case
    toggleCase(str);
    printf("Toggled Case: %s\n", str);
    
    // Count Vowels
    printf("Vowel Count: %d\n", countVowels(str));
    
    // Convert to Uppercase
    convertToUpperCase(str);
    printf("Uppercase String: %s\n", str);
    
    // Concatenate with " - Shape Shifted"
    char *concatenated = concatenateStrings(str, " - Shape Shifted");
    printf("Concatenated String: %s\n", concatenated);
    
    free(concatenated);
}

// Main function
int main() {
    char inputString[100];

    // Prompt user for input
    printf("Enter a string (max 99 characters): ");
    fgets(inputString, sizeof(inputString), stdin);

    // Remove the newline character from fgets
    inputString[strcspn(inputString, "\n")] = 0;

    // Perform shape-shifting operations on the input string
    shapeShiftingString(inputString);

    return 0;
}