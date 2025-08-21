//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWordFrequencies(WordFrequency wordFreqs[], int *totalWords) {
    *totalWords = 0;
    for (int i = 0; i < MAX_WORDS; ++i) {
        wordFreqs[i].count = 0;
        wordFreqs[i].word[0] = '\0'; 
    }
}

int findWordIndex(WordFrequency wordFreqs[], int totalWords, const char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordFreqs[i].word, word) == 0) {
            return i;
        }
    }
    return -1; // Word not found
}

void addOrUpdateWord(WordFrequency wordFreqs[], int *totalWords, const char *word) {
    int index = findWordIndex(wordFreqs, *totalWords, word);
    if (index == -1) {
        // Word not found, add it
        if (*totalWords < MAX_WORDS) {
            strcpy(wordFreqs[*totalWords].word, word);
            wordFreqs[*totalWords].count = 1;
            (*totalWords)++;
        } else {
            printf("Maximum limit of different words reached.\n");
        }
    } else {
        // Word found, update count
        wordFreqs[index].count++;
    }
}

void printWordFrequencies(const WordFrequency wordFreqs[], int totalWords) {
    printf("\nWord Frequencies:\n");
    printf("-----------------\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].count);
    }
}

void processTextFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return;
    }

    WordFrequency wordFreqs[MAX_WORDS];
    int totalWords;
    initializeWordFrequencies(wordFreqs, &totalWords);

    char word[MAX_WORD_LENGTH];

    while (fscanf(file, "%49s", word) == 1) {
        // Clean the word to remove punctuation from both ends
        char *cleanedWord = word;
        while (*cleanedWord && (ispunct(*cleanedWord) || isspace(*cleanedWord))) cleanedWord++;
        char *end = cleanedWord + strlen(cleanedWord) - 1;
        while (end > cleanedWord && (ispunct(*end) || isspace(*end))) end--;
        *(end + 1) = '\0'; // terminate the string

        if (strlen(cleanedWord) > 0) {
            // Convert word to lowercase for consistency
            for (int i = 0; cleanedWord[i]; i++) {
                cleanedWord[i] = tolower(cleanedWord[i]);
            }
            addOrUpdateWord(wordFreqs, &totalWords, cleanedWord);
        }
    }

    fclose(file);
    printWordFrequencies(wordFreqs, totalWords);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processTextFile(argv[1]);
    return EXIT_SUCCESS;
}