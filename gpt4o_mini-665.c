//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void reverseString(char *str);
void convertToUpper(char *str);
int stringLength(char *str);
void concatenateStrings(char *dest, const char *src, size_t dest_size);

int main() {
    // Create a buffer for strings
    char str1[100], str2[50];
    
    // Taking input from the user
    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove newline character

    printf("Enter the second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = 0; // Remove newline character
    
    // Display the original strings
    printf("\nOriginal Strings:\n");
    printf("String 1: %s\n", str1);
    printf("String 2: %s\n", str2);
    
    // Reverse the first string
    reverseString(str1);
    printf("\nReversed String 1: %s\n", str1);
    
    // Convert the second string to uppercase
    convertToUpper(str2);
    printf("Uppercase String 2: %s\n", str2);
    
    // Find and display lengths of both strings
    printf("\nLength of String 1: %d\n", stringLength(str1));
    printf("Length of String 2: %d\n", stringLength(str2));
    
    // Concatenate the two strings
    char concatenated[150];
    strncpy(concatenated, str1, sizeof(concatenated) - 1);
    concatenateStrings(concatenated, str2, sizeof(concatenated));
    
    // Display the concatenated result
    printf("\nConcatenated String: %s\n", concatenated);
    
    return 0;
}

// Function to reverse a string
void reverseString(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to convert a string to uppercase
void convertToUpper(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// Function to calculate the length of a string
int stringLength(char *str) {
    return strlen(str);
}

// Function to concatenate two strings safely
void concatenateStrings(char *dest, const char *src, size_t dest_size) {
    size_t dest_len = strlen(dest);
    if (dest_len < dest_size - 1) {
        strncat(dest, src, dest_size - dest_len - 1);
    }
}