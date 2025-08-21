//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100
#define MAX_STRINGS 10

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to change case of the string
void changeCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (isupper(str[i])) {
            str[i] = tolower(str[i]);
        } else if (islower(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

// Function to count vowels in the string
int countVowels(const char *str) {
    int count = 0;
    char vowels[] = "aeiouAEIOU";
    for (int i = 0; str[i]; i++) {
        if (strchr(vowels, str[i])) {
            count++;
        }
    }
    return count;
}

// Function to display string manipulation results
void displayResults(char strings[MAX_STRINGS][MAX_STRING_LENGTH], int numStrings) {
    printf("\nManipulation Results:\n");
    for (int i = 0; i < numStrings; i++) {
        printf("\nOriginal String (%d): %s", i + 1, strings[i]);
        
        // Reversing the string
        char reversed[MAX_STRING_LENGTH];
        strcpy(reversed, strings[i]);
        reverseString(reversed);
        printf("\nReversed String: %s", reversed);

        // Changing case
        char caseChanged[MAX_STRING_LENGTH];
        strcpy(caseChanged, strings[i]);
        changeCase(caseChanged);
        printf("\nCase Changed: %s", caseChanged);

        // Counting vowels
        int vowelCount = countVowels(strings[i]);
        printf("\nVowel Count: %d", vowelCount);
    }
}

int main(void) {
    char strings[MAX_STRINGS][MAX_STRING_LENGTH];
    int numStrings = 0;

    printf("Enter up to %d strings (max length %d). Enter 'exit' to stop:\n", MAX_STRINGS, MAX_STRING_LENGTH - 1);
    
    // Input strings from user
    for (numStrings = 0; numStrings < MAX_STRINGS; numStrings++) {
        printf("Enter string %d: ", numStrings + 1);
        fgets(strings[numStrings], MAX_STRING_LENGTH, stdin);
        
        // Remove newline character if present
        strings[numStrings][strcspn(strings[numStrings], "\n")] = '\0';

        // Exit condition
        if (strcmp(strings[numStrings], "exit") == 0) {
            break;
        }
    }

    // Display results of manipulations
    displayResults(strings, numStrings);
    
    return 0;
}