//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH   256
#define MAX_WORD_LENGTH   50
#define MAX_WORDS        1000

// Struct to store frequency of words
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function prototypes
void processFile(const char *filename, WordFrequency *wordList, int *wordCount);
void sortWordFrequencies(WordFrequency *wordList, int wordCount);
void printTopWords(WordFrequency *wordList, int wordCount, int topN);
int compare(const void *a, const void *b);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    WordFrequency wordList[MAX_WORDS];
    int wordCount = 0;

    processFile(argv[1], wordList, &wordCount);
    sortWordFrequencies(wordList, wordCount);

    int topN = 10; // Change as needed
    printTopWords(wordList, wordCount, topN);
    
    return 0;
}

void processFile(const char *filename, WordFrequency *wordList, int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file!");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            // Normalize to lowercase
            for (int i = 0; token[i]; i++) {
                token[i] = tolower(token[i]);
            }

            // Check if the word is already in the wordList
            int found = 0;
            for (int i = 0; i < *wordCount; i++) {
                if (strcmp(wordList[i].word, token) == 0) {
                    wordList[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word was not found, add it to the list
            if (!found && *wordCount < MAX_WORDS) {
                strcpy(wordList[*wordCount].word, token);
                wordList[*wordCount].count = 1;
                (*wordCount)++;
            }

            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

void sortWordFrequencies(WordFrequency *wordList, int wordCount) {
    qsort(wordList, wordCount, sizeof(WordFrequency), compare);
}

int compare(const void *a, const void *b) {
    WordFrequency *wordFreqA = (WordFrequency *)a;
    WordFrequency *wordFreqB = (WordFrequency *)b;
    return wordFreqB->count - wordFreqA->count; // Sort in descending order
}

void printTopWords(WordFrequency *wordList, int wordCount, int topN) {
    printf("Top %d most frequent words:\n", topN);
    for (int i = 0; i < topN && i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}