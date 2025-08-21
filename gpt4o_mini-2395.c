//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function Prototypes
void reverseString(char *str);
void toUpperCase(char *str);
void toLowerCase(char *str);
void removeWhitespaces(char *str);
void findSubstring(const char *str, const char *sub);
void uniqueCharacters(const char *str);

int main() {
    char input[256];
    char sub[256];
    
    printf("Enter a string (max 255 characters): ");
    fgets(input, 256, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    printf("Original String: %s\n", input);

    // Reverse the input string
    reverseString(input);
    printf("Reversed String: %s\n", input);

    // Convert to uppercase
    toUpperCase(input);
    printf("Uppercase String: %s\n", input);

    // Convert to lowercase
    toLowerCase(input);
    printf("Lowercase String: %s\n", input);

    // Remove whitespaces
    removeWhitespaces(input);
    printf("String without Whitespaces: %s\n", input);

    // Find a substring
    printf("Enter a substring to find: ");
    fgets(sub, 256, stdin);
    sub[strcspn(sub, "\n")] = 0; // Remove trailing newline
    findSubstring(input, sub);

    // Find unique characters
    uniqueCharacters(input);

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
void toUpperCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - ('a' - 'A');
        }
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + ('a' - 'A');
        }
    }
}

// Function to remove whitespaces from a string
void removeWhitespaces(char *str) {
    char *p = str;
    char *q = str;
    while (*q != '\0') {
        if (*q != ' ') {
            *p++ = *q;
        }
        q++;
    }
    *p = '\0'; // Null-terminate the string
}

// Function to find a substring in a string
void findSubstring(const char *str, const char *sub) {
    if (strstr(str, sub) != NULL) {
        printf("Substring '%s' found in the string.\n", sub);
    } else {
        printf("Substring '%s' not found in the string.\n", sub);
    }
}

// Function to find unique characters in a string
void uniqueCharacters(const char *str) {
    int freq[256] = {0}; // ASCII character frequency
    char unique[256];
    int index = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        freq[(unsigned char)str[i]]++;
    }

    for (int i = 0; i < 256; i++) {
        if (freq[i] == 1) {
            unique[index++] = (char)i;
        }
    }
    unique[index] = '\0'; // Null-terminate the unique string

    printf("Unique characters in the string: %s\n", unique);
}