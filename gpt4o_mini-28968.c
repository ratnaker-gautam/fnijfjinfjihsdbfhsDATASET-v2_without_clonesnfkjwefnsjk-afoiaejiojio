//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int compareWordCount(const void *a, const void *b) {
    WordCount *wcA = (WordCount *)a;
    WordCount *wcB = (WordCount *)b;
    return wcB->count - wcA->count; // Sort in descending order
}

void printSummary(WordCount *wordCounts, int totalWords, int limit) {
    printf("Summary of the text:\n");
    for (int i = 0; i < limit && i < totalWords; i++) {
        if (wordCounts[i].count > 1) { // Only print words that appeared more than once
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char fileName[100];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int totalWords = 0;

    // Initialize the word counts
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
    }

    printf("Enter the name of the text file (with .txt extension): ");
    scanf("%99s", fileName);

    file = fopen(fileName, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fscanf(file, "%49s", word) == 1) {
        toLowerCase(word);
        // Filter out non-alphabetic characters
        for (int i = 0; word[i]; i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0'; // Null terminate to disregard the non-alpha character
                break;
            }
        }

        // Check if the word is already counted
        int found = 0;
        for (int i = 0; i < totalWords; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }

        // New word
        if (!found && totalWords < MAX_WORDS) {
            strcpy(wordCounts[totalWords].word, word);
            wordCounts[totalWords].count = 1;
            totalWords++;
        }
    }

    fclose(file);

    // Sort the words by their frequency
    qsort(wordCounts, totalWords, sizeof(WordCount), compareWordCount);

    // Print the summary
    int limit = 10; // Limit of top frequent words to display
    printSummary(wordCounts, totalWords, limit);

    return EXIT_SUCCESS;
}