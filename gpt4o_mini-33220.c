//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to find the frequency of each character in the string
void charFrequency(const char *str, int freq[]) {
    for (int i = 0; str[i]; i++) {
        if(isalpha(str[i])) {
            freq[tolower(str[i]) - 'a']++;
        }
    }
}

// Function to find the longest word in the string
void findLongestWord(const char *str, char *longestWord) {
    int maxLength = 0;
    char temp[MAX_STRING_LENGTH];
    int j = 0;

    for (int i = 0; ; i++) {
        if (str[i] == ' ' || str[i] == '\0') {
            temp[j] = '\0'; // Null-terminate the temporary word
            if (j > maxLength) {
                maxLength = j;
                strcpy(longestWord, temp);
            }
            j = 0; // Reset for the next word
            if (str[i] == '\0') break;
        } else {
            temp[j++] = str[i];
        }
    }
}

// Function to reverse a string
void reverseString(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

// Function to tokenize the string into words
void tokenizeString(const char *str, char words[][MAX_STRING_LENGTH], int *wordCount) {
    char *token;
    char *tempStr = strdup(str); // Duplicate the string for tokenization
    token = strtok(tempStr, " ");
    int count = 0;
    
    while (token != NULL) {
        strcpy(words[count++], token);
        token = strtok(NULL, " ");
    }
    
    *wordCount = count; // Store the word count
    free(tempStr); // Clean up
}

int main() {
    char input[MAX_STRING_LENGTH];
    char longestWord[MAX_STRING_LENGTH];
    int frequency[26] = {0};
    char words[MAX_STRING_LENGTH / 2][MAX_STRING_LENGTH]; // Assume max half words
    int wordCount;

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    // Remove newline character if exists
    input[strcspn(input, "\n")] = '\0';

    // Convert string to lowercase
    toLowerCase(input);

    // Calculate character frequency
    charFrequency(input, frequency);

    // Find longest word
    findLongestWord(input, longestWord);

    // Reverse the string
    char reversedString[MAX_STRING_LENGTH];
    strcpy(reversedString, input);
    reverseString(reversedString);

    // Tokenize the string into words
    tokenizeString(input, words, &wordCount);
    
    // Output results
    printf("\nLowercase String: %s\n", input);
    printf("Longest Word: %s\n", longestWord);
    printf("Reversed String: %s\n", reversedString);
    printf("Character Frequency:\n");
    for (int i = 0; i < 26; i++) {
        if (frequency[i] > 0) {
            printf("%c: %d\n", 'a' + i, frequency[i]);
        }
    }

    printf("\nTokenized Words: \n");
    for (int i = 0; i < wordCount; i++) {
        printf("%d: %s\n", i + 1, words[i]);
    }

    return 0;
}