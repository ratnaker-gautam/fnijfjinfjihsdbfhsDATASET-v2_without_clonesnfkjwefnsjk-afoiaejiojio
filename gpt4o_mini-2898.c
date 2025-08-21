//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MAX_WORDS 50

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to find and count unique words in a string
int countUniqueWords(char *input, char words[MAX_WORDS][MAX_LENGTH]) {
    char *token;
    int wordCount = 0;
    char delimiter[] = " ,.!?;:\n";

    // Split the input string into words
    token = strtok(input, delimiter);
    while (token != NULL) {
        toLowerCase(token);
        // Check if the word is already counted
        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i], token) == 0) {
                found = 1;
                break;
            }
        }
        // If not found, add it to the list
        if (!found && wordCount < MAX_WORDS) {
            strcpy(words[wordCount], token);
            wordCount++;
        }
        token = strtok(NULL, delimiter);
    }
    return wordCount;
}

// Function to display the unique words
void displayUniqueWords(char words[MAX_WORDS][MAX_LENGTH], int wordCount) {
    printf("Unique words found:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\n", words[i]);
    }
}

// Function to perform a word frequency count
void countWordFrequencies(char *input, char words[MAX_WORDS][MAX_LENGTH], int frequencies[MAX_WORDS], int wordCount) {
    char *token;
    char delimiter[] = " ,.!?;:\n";

    // Initialize the frequency counts
    for (int i = 0; i < wordCount; i++) {
        frequencies[i] = 0;
    }

    // Split the input string into words and count frequencies
    token = strtok(input, delimiter);
    while (token != NULL) {
        toLowerCase(token);
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i], token) == 0) {
                frequencies[i]++;
                break;
            }
        }
        token = strtok(NULL, delimiter);
    }
}

// Function to display word frequencies
void displayWordFrequencies(char words[MAX_WORDS][MAX_LENGTH], int frequencies[MAX_WORDS], int wordCount) {
    printf("\nWord frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i], frequencies[i]);
    }
}

int main() {
    char input[MAX_LENGTH * 10];
    char uniqueWords[MAX_WORDS][MAX_LENGTH];
    int wordFrequencies[MAX_WORDS] = {0};

    // Get input text from the user
    printf("Enter your text (press Enter twice to finish):\n");
    strcpy(input, "");
    char buffer[MAX_LENGTH];
    while (1) {
        fgets(buffer, MAX_LENGTH, stdin);
        if (strcmp(buffer, "\n") == 0) {
            break;
        }
        strcat(input, buffer);
    }

    // Count unique words
    int uniqueWordCount = countUniqueWords(input, uniqueWords);
    
    // Display unique words
    displayUniqueWords(uniqueWords, uniqueWordCount);
    
    // Count word frequencies
    countWordFrequencies(input, uniqueWords, wordFrequencies, uniqueWordCount);
    
    // Display word frequencies
    displayWordFrequencies(uniqueWords, wordFrequencies, uniqueWordCount);

    return 0;
}