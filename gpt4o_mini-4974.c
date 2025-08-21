//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function prototypes
void processFile(const char *filename);
void updateWordFrequency(WordFrequency *wordFreqs, int *uniqueCount, const char *word);
void printWordFrequencies(WordFrequency *wordFreqs, int uniqueCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processFile(argv[1]);
    return EXIT_SUCCESS;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    WordFrequency wordFreqs[MAX_WORDS];
    int uniqueCount = 0;
    char line[MAX_LINE_LENGTH];
    char *word;

    while (fgets(line, sizeof(line), file)) {
        word = strtok(line, " \n");
        while (word != NULL) {
            updateWordFrequency(wordFreqs, &uniqueCount, word);
            word = strtok(NULL, " \n");
        }
    }

    fclose(file);
    printWordFrequencies(wordFreqs, uniqueCount);
}

void updateWordFrequency(WordFrequency *wordFreqs, int *uniqueCount, const char *word) {
    for (int i = 0; i < *uniqueCount; i++) {
        if (strcmp(wordFreqs[i].word, word) == 0) {
            wordFreqs[i].frequency++;
            return;
        }
    }

    // If the word is not found, add it to the list
    if (*uniqueCount < MAX_WORDS) {
        strcpy(wordFreqs[*uniqueCount].word, word);
        wordFreqs[*uniqueCount].frequency = 1;
        (*uniqueCount)++;
    }
}

void printWordFrequencies(WordFrequency *wordFreqs, int uniqueCount) {
    printf("Word Frequencies:\n");
    for (int i = 0; i < uniqueCount; i++) {
        printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].frequency);
    }
}