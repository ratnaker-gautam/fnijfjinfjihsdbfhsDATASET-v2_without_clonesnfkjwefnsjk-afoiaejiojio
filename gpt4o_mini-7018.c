//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove spaces from a string
char* removeSpaces(const char *str) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] != ' ') {
            count++;
        }
    }

    char *newStr = (char*)malloc(count + 1);
    if (!newStr) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] != ' ') {
            newStr[j++] = str[i];
        }
    }
    newStr[j] = '\0';
    
    return newStr;
}

// Function to reverse a string
char* reverseString(char *str) {
    int n = strlen(str);
    char *reversed = (char *)malloc(n + 1);
    if (!reversed) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < n; i++) {
        reversed[i] = str[n - 1 - i];
    }
    reversed[n] = '\0';
    
    return reversed;
}

// Function to concatenate two strings with a separator
char* concatWithSeparator(const char *str1, const char *str2, const char *separator) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int lenSeparator = strlen(separator);
    
    char *result = (char*)malloc(len1 + len2 + lenSeparator + 1);
    if (!result) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    strcpy(result, str1);
    strcat(result, separator);
    strcat(result, str2);
    
    return result;
}

// Function to find all occurrences of a substring
void findSubstringOccurrences(const char *haystack, const char *needle) {
    char *occurrence = strstr(haystack, needle);
    int count = 0;

    while (occurrence != NULL) {
        count++;
        printf("Occurrence %d found at index: %ld\n", count, occurrence - haystack);
        occurrence = strstr(occurrence + 1, needle); // Move to next occurrence
    }

    if (count == 0) {
        printf("The substring '%s' was not found in the string.\n", needle);
    }
}

// Function to split a string into tokens based on a delimiter
void splitString(const char *str, const char *delimiter) {
    char *token;
    char *strCopy = (char *)malloc(strlen(str) + 1);
    if (!strCopy) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    strcpy(strCopy, str);
    token = strtok(strCopy, delimiter);
    
    while (token != NULL) {
        printf("Token: %s\n", token);
        token = strtok(NULL, delimiter);
    }

    free(strCopy);
}

int main() {
    const char *text = "  Hello  World!    This  is a    C   string   manipulation   example.   ";
    const char *substring = "C";

    printf("Original String: '%s'\n", text);
    
    char *noSpaces = removeSpaces(text);
    printf("String without spaces: '%s'\n", noSpaces);
    
    char *reversed = reverseString(noSpaces);
    printf("Reversed String: '%s'\n", reversed);
    
    const char *additionalText = "End of string.";
    char *concatenated = concatWithSeparator(noSpaces, additionalText, " - ");
    printf("Concatenated String: '%s'\n", concatenated);
    
    findSubstringOccurrences(text, substring);
    
    const char *textToSplit = "apple,banana,cherry,date";
    printf("Splitting string: '%s' by ','\n", textToSplit);
    splitString(textToSplit, ",");
    
    // Clean up allocated memory
    free(noSpaces);
    free(reversed);
    free(concatenated);
    
    return 0;
}