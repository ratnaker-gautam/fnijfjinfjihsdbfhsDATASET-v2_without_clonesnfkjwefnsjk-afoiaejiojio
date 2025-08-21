//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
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

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        if (str[i] != str[n - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to concatenate two strings
char* concatenateStrings(char *str1, char *str2) {
    char *result = (char *)malloc(strlen(str1) + strlen(str2) + 1);
    if (result == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strcpy(result, str1);
    strcat(result, str2);
    return result;
}

// Function to find the length of a string
int stringLength(char *str) {
    return strlen(str);
}

// Function to replace a substring with another substring
void replaceSubstring(char *str, const char *oldSub, const char *newSub) {
    char *pos, temp[MAX_LENGTH];
    int index = 0;
    int oldSubLen = strlen(oldSub);
    int newSubLen = strlen(newSub);

    while ((pos = strstr(str, oldSub)) != NULL) {
        // Copy the part of the string before the old substring
        strncpy(temp, str, pos - str);
        temp[pos - str] = '\0';

        // Concatenate the new substring and the remainder of the string
        sprintf(temp + (pos - str), "%s%s", newSub, pos + oldSubLen);
        strcpy(str, temp);
    }
}

// Main function demonstrating string manipulation
int main() {
    char str1[MAX_LENGTH];
    char str2[MAX_LENGTH];
    char strConcat[MAX_LENGTH];
    
    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    
    // Remove newline character from the input
    str1[strcspn(str1, "\n")] = 0;

    printf("Enter the second string: ");
    fgets(str2, sizeof(str2), stdin);
    
    // Remove newline character from the input
    str2[strcspn(str2, "\n")] = 0;

    // Convert first string to lowercase
    toLowerCase(str1);
    printf("Lowercase of first string: %s\n", str1);

    // Reverse the first string
    reverseString(str1);
    printf("Reversed first string: %s\n", str1);

    // Check if the first string is a palindrome
    if (isPalindrome(str1)) {
        printf("The reversed string is a palindrome!\n");
    } else {
        printf("The reversed string is not a palindrome.\n");
    }

    // Concatenate strings
    char *result = concatenateStrings(str1, str2);
    printf("Concatenated string: %s\n", result);

    // Length of the concatenated string
    printf("Length of the concatenated string: %d\n", stringLength(result));

    // Replace substring demonstration
    printf("Replacing '%s' with '***' in the concatenated string.\n", str2);
    replaceSubstring(result, str2, "***");
    printf("String after replacement: %s\n", result);

    // Free allocated memory
    free(result);

    return 0;
}