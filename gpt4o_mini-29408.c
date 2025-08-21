//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

// Structure to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to extract words from input text
int extractWords(char *input, char words[MAX_WORDS][MAX_WORD_LEN]) {
    char *token;
    int wordCount = 0;

    // Tokenize the string by spaces and punctuation
    token = strtok(input, " ,.!?\"\n");
    while (token != NULL) {
        toLowerCase(token); // Convert token to lowercase
        strcpy(words[wordCount++], token);
        token = strtok(NULL, " ,.!?\"\n");
    }
    return wordCount;
}

// Function to calculate word frequencies
void calculateFrequencies(char words[MAX_WORDS][MAX_WORD_LEN], int wordCount, WordFrequency frequencies[MAX_WORDS], int *uniqueWordCount) {
    for (int i = 0; i < wordCount; i++) {
        int found = 0;
        for (int j = 0; j < *uniqueWordCount; j++) {
            if (strcmp(frequencies[j].word, words[i]) == 0) {
                frequencies[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(frequencies[*uniqueWordCount].word, words[i]);
            frequencies[*uniqueWordCount].count = 1;
            (*uniqueWordCount)++;
        }
    }
}

// Function to print word frequencies
void printFrequencies(WordFrequency frequencies[MAX_WORDS], int uniqueWordCount) {
    printf("\nWord Frequency Count:\n");
    printf("========================\n");
    for (int i = 0; i < uniqueWordCount; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    char input[1000];
    char words[MAX_WORDS][MAX_WORD_LEN];
    WordFrequency frequencies[MAX_WORDS];
    int uniqueWordCount = 0;

    printf("Welcome to the Word Frequency Counter!\n");
    printf("Please enter some text (type 'exit' to finish):\n");

    while (1) {
        // Clear input before reading
        memset(input, 0, sizeof(input));
        fgets(input, sizeof(input), stdin);

        // Check for exit command
        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        int wordCount = extractWords(input, words);
        calculateFrequencies(words, wordCount, frequencies, &uniqueWordCount);
    }

    printFrequencies(frequencies, uniqueWordCount);

    return 0;
}