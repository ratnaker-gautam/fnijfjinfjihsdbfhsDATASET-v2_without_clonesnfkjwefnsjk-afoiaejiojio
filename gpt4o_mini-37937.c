//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 100

void reverseString(char* str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

void toUpperCase(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] -= 32;  // Convert to uppercase
        }
    }
}

void toLowerCase(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32;  // Convert to lowercase
        }
    }
}

void removeWhitespace(char* str) {
    char* dst = str;
    while (*str != '\0') {
        if (*str != ' ' && *str != '\n' && *str != '\t') {
            *dst++ = *str;
        }
        str++;
    }
    *dst = '\0';
}

void concatenateStrings(char* dest, const char* src) {
    while (*dest) {
        dest++;
    }
    while ((*dest++ = *src++));
}

int main() {
    char str1[MAX_LEN], str2[MAX_LEN];
    
    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove newline

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = 0; // Remove newline
    
    printf("Original Strings:\n");
    printf("String 1: '%s'\n", str1);
    printf("String 2: '%s'\n", str2);

    // Reversing first string
    reverseString(str1);
    printf("Reversed String 1: '%s'\n", str1);

    // Converting second string to uppercase
    toUpperCase(str2);
    printf("Uppercase String 2: '%s'\n", str2);

    // Converting first string back to lowercase
    toLowerCase(str1);
    printf("Lowercase String 1: '%s'\n", str1);

    // Removing whitespace from first string
    removeWhitespace(str1);
    printf("Whitespace Removed String 1: '%s'\n", str1);

    // Concatenating both strings
    char concatenated[MAX_LEN * 2];
    strcpy(concatenated, str1);
    concatenateStrings(concatenated, str2);
    
    printf("Concatenated String: '%s'\n", concatenated);

    // Final output with the length of the concatenated string
    printf("Length of Concatenated String: %lu\n", strlen(concatenated));

    return 0;
}