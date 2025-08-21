//Falcon-180B DATASET v1.0 Category: Text processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;

    return strcmp(wordCountA->word, wordCountB->word);
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    int totalWords = 0;
    WordCount *wordCounts = NULL;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        lineNumber++;

        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            totalWords++;

            // Check if word is already in wordCounts array
            WordCount *wordCount = NULL;
            for (int i = 0; i < totalWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    wordCount = &wordCounts[i];
                    break;
                }
            }

            // If word is not in wordCounts array, add it
            if (wordCount == NULL) {
                wordCount = (WordCount *)malloc(sizeof(WordCount));
                strcpy(wordCount->word, word);
                wordCount->count = 1;
                wordCounts = (WordCount *)realloc(wordCounts, sizeof(WordCount) * (totalWords + 1));
                wordCounts[totalWords - 1] = *wordCount;
            }

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(inputFile);

    // Sort words by frequency
    qsort(wordCounts, totalWords, sizeof(WordCount), compareWords);

    // Print word counts
    printf("Word Counts:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    free(wordCounts);

    return 0;
}