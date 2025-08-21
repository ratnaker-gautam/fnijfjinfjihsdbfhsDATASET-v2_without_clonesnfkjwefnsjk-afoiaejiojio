//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

// Function prototypes
void countFrequency(const char* str);
void reverseString(char* str);
void convertToUpper(char* str);
void findAndReplace(char* str, const char* oldSubstring, const char* newSubstring);

int main() {
    char str[MAX_LEN];
    char oldSubstring[MAX_LEN];
    char newSubstring[MAX_LEN];

    // Get user input
    printf("Enter a string (max length %d): ", MAX_LEN - 1);
    fgets(str, MAX_LEN, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character

    // Count character frequency
    printf("\nCharacter Frequency:\n");
    countFrequency(str);

    // Reverse the string
    char reversed[MAX_LEN];
    strcpy(reversed, str);
    reverseString(reversed);
    printf("\nReversed String: %s\n", reversed);

    // Convert to uppercase
    char upper[MAX_LEN];
    strcpy(upper, str);
    convertToUpper(upper);
    printf("\nUppercase String: %s\n", upper);

    // Find and replace substring
    printf("\nEnter substring to find: ");
    fgets(oldSubstring, MAX_LEN, stdin);
    oldSubstring[strcspn(oldSubstring, "\n")] = '\0'; // Remove newline

    printf("Enter new substring: ");
    fgets(newSubstring, MAX_LEN, stdin);
    newSubstring[strcspn(newSubstring, "\n")] = '\0'; // Remove newline

    findAndReplace(str, oldSubstring, newSubstring);
    printf("\nString after replacement: %s\n", str);

    return 0;
}

void countFrequency(const char* str) {
    int freq[256] = {0}; // Frequency array for ASCII characters
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        freq[(unsigned char)str[i]]++;
    }

    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            printf("Character '%c': %d\n", i, freq[i]);
        }
    }
}

void reverseString(char* str) {
    int length = strlen(str);
    int i;
    char temp;

    for (i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

void convertToUpper(char* str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        str[i] = (char)toupper((unsigned char)str[i]);
    }
}

void findAndReplace(char* str, const char* oldSubstring, const char* newSubstring) {
    char buffer[MAX_LEN];
    char* pos;
    int oldLen = strlen(oldSubstring);
    int newLen = strlen(newSubstring);
    
    // Continue searching for oldSubstring in str
    while ((pos = strstr(str, oldSubstring)) != NULL) {
        // Copy characters from str start to oldSubstring's start
        strncpy(buffer, str, pos - str);
        buffer[pos - str] = '\0';

        // Add the new substring to buffer
        strcat(buffer, newSubstring);
        
        // Add the remaining part of the original string after oldSubstring
        strcat(buffer, pos + oldLen);
        
        // Copy back to str
        strcpy(str, buffer);
    }
}