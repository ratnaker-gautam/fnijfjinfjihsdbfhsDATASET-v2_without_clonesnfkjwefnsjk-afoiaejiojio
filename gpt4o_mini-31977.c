//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void toUpperCase(char *str);
void toLowerCase(char *str);
void reverseString(char *str);
void countVowelsConsonants(char *str, int *vowels, int *consonants);
void removeSpaces(char *str);
void addPrefixSuffix(char *str, const char *prefix, const char *suffix);
void printStatistics(char *str);

// Main function
int main() {
    char str[256];
    char prefix[50], suffix[50];
    int vowels = 0, consonants = 0;

    printf("Enter a string (max 255 characters): ");
    fgets(str, sizeof(str), stdin);
    
    // Remove the newline character from fgets
    str[strcspn(str, "\n")] = 0;

    printf("\nOriginal String: %s\n", str);

    // Convert to upper case
    toUpperCase(str);
    printf("Uppercase: %s\n", str);

    // Convert to lower case
    toLowerCase(str);
    printf("Lowercase: %s\n", str);

    // Reverse string
    reverseString(str);
    printf("Reversed: %s\n", str);

    // Count vowels and consonants
    countVowelsConsonants(str, &vowels, &consonants);
    printf("Number of Vowels: %d, Number of Consonants: %d\n", vowels, consonants);

    // Remove spaces
    removeSpaces(str);
    printf("String without spaces: %s\n", str);

    // Add prefix and suffix
    printf("Enter prefix: ");
    fgets(prefix, sizeof(prefix), stdin);
    prefix[strcspn(prefix, "\n")] = 0;

    printf("Enter suffix: ");
    fgets(suffix, sizeof(suffix), stdin);
    suffix[strcspn(suffix, "\n")] = 0;

    addPrefixSuffix(str, prefix, suffix);
    printf("Modified String: %s\n", str);

    // Print statistics
    printStatistics(str);

    return 0;
}

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to reverse a string in place
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to count vowels and consonants
void countVowelsConsonants(char *str, int *vowels, int *consonants) {
    *vowels = *consonants = 0;
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            if (strchr("aeiouAEIOU", str[i])) {
                (*vowels)++;
            } else {
                (*consonants)++;
            }
        }
    }
}

// Function to remove spaces from a string
void removeSpaces(char *str) {
    char *reader = str, *writer = str;
    while (*reader) {
        if (!isspace(*reader)) {
            *writer++ = *reader;
        }
        reader++;
    }
    *writer = '\0';
}

// Function to add prefix and suffix to a string
void addPrefixSuffix(char *str, const char *prefix, const char *suffix) {
    char *originalStr = strdup(str);
    if (!originalStr) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    snprintf(str, 256, "%s%s%s", prefix, originalStr, suffix);
    free(originalStr);
}

// Function to print string statistics
void printStatistics(char *str) {
    int length = strlen(str);
    printf("Statistics for the modified string:\n");
    printf("Length: %d\n", length);
    printf("First character: %c\n", length > 0 ? str[0] : ' ');
    printf("Last character: %c\n", length > 0 ? str[length - 1] : ' ');
}