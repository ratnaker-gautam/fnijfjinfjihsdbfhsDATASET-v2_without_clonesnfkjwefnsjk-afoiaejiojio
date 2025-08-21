//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to reverse a string
void reverseString(char* str) {
    int i, j;
    char temp;

    // Iterate through the string in reverse order
    for (i = strlen(str) - 1, j = 0; i >= 0; i--, j++) {
        // Swap characters
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to remove all vowels from a string
void removeVowels(char* str) {
    int i;

    // Iterate through the string
    for (i = 0; str[i]!= '\0'; i++) {
        // Check if character is a vowel
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u' || str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
            // Remove vowel by shifting characters to the left
            memmove(&str[i], &str[i + 1], strlen(str) - i);
        }
    }
}

// Function to convert a string to uppercase
void toUpperCase(char* str) {
    int i;

    // Iterate through the string
    for (i = 0; str[i]!= '\0'; i++) {
        // Convert character to uppercase
        str[i] = toupper(str[i]);
    }
}

// Function to concatenate two strings
void concatenateStrings(char* dest, const char* src) {
    int destLen = strlen(dest);
    int srcLen = strlen(src);
    int i;

    // Check if destination string is long enough
    if (destLen + srcLen >= MAX_LENGTH) {
        printf("Error: Destination string is too long.\n");
        return;
    }

    // Concatenate strings
    for (i = 0; i < srcLen; i++) {
        dest[destLen + i] = src[i];
    }

    // Add null terminator
    dest[destLen + srcLen] = '\0';
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Reverse string
    reverseString(input);

    // Remove vowels
    removeVowels(input);

    // Convert to uppercase
    toUpperCase(input);

    // Concatenate with original string
    concatenateStrings(output, input);

    // Print result
    printf("Result: %s\n", output);

    return 0;
}