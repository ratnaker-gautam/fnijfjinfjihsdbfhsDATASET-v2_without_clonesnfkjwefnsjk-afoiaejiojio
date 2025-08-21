//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void reverseString(char *str);
int findSubstring(char *haystack, char *needle);
char* replaceSubstring(char *str, char *old, char *new);
void toUppercase(char *str);
void toLowercase(char *str);

int main() {
    // Buffer for input strings
    char inputString[256];
    char substring[50];
    char replacement[50];
    
    // Input original string
    printf("Enter a string (max 255 characters): ");
    fgets(inputString, sizeof(inputString), stdin);
    inputString[strcspn(inputString, "\n")] = 0; // Remove newline character

    // Reverse the input string
    reverseString(inputString);
    printf("Reversed String: %s\n", inputString);

    // Finding a substring
    printf("Enter a substring to find: ");
    fgets(substring, sizeof(substring), stdin);
    substring[strcspn(substring, "\n")] = 0;

    int position = findSubstring(inputString, substring);
    if (position != -1) {
        printf("Substring '%s' found at position: %d\n", substring, position);
    } else {
        printf("Substring '%s' not found.\n", substring);
    }

    // Replacing a substring
    printf("Enter a substring to replace: ");
    fgets(substring, sizeof(substring), stdin);
    substring[strcspn(substring, "\n")] = 0;

    printf("Enter the new substring: ");
    fgets(replacement, sizeof(replacement), stdin);
    replacement[strcspn(replacement, "\n")] = 0;
    
    char *newString = replaceSubstring(inputString, substring, replacement);
    if (newString) {
        printf("Updated String: %s\n", newString);
        free(newString); // Free the allocated memory
    } else {
        printf("No replacements made.\n");
    }

    // Convert to uppercase
    toUppercase(inputString);
    printf("Uppercase String: %s\n", inputString);

    // Convert to lowercase
    toLowercase(inputString);
    printf("Lowercase String: %s\n", inputString);

    return 0;
}

// Function to reverse a string
void reverseString(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to find a substring in a string (returns index)
int findSubstring(char *haystack, char *needle) {
    char *pos = strstr(haystack, needle);
    if (pos != NULL) {
        return pos - haystack;
    }
    return -1;
}

// Function to replace a substring within a string
char* replaceSubstring(char *str, char *old, char *new) {
    char *pos, *result;
    int oldlen = strlen(old);
    int newlen = strlen(new);
    int count = 0;

    pos = str;
    while ((pos = strstr(pos, old)) != NULL) {
        count++;
        pos += oldlen;
    }

    // Allocate memory for the new string
    result = malloc(strlen(str) + (newlen - oldlen) * count + 1);
    if (!result) {
        return NULL; // Memory allocation failed
    }
    
    char *ptr = result;
    while (*str) {
        if (strstr(str, old) == str) {
            strcpy(ptr, new);
            ptr += newlen;
            str += oldlen;
        } else {
            *ptr++ = *str++;
        }
    }
    *ptr = '\0'; // Null-terminate the new string
    return result;
}

// Function to convert string to uppercase
void toUppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char) str[i]);
    }
}

// Function to convert string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}