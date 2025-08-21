//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50
#define BUFFER_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;
    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char buffer[BUFFER_SIZE];
    int bufferIndex = 0;
    char *word;
    WordCount *wordCounts = (WordCount *) malloc(MAX_WORDS * sizeof(WordCount));
    memset(wordCounts, 0, MAX_WORDS * sizeof(WordCount));

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(buffer + bufferIndex, BUFFER_SIZE - bufferIndex, inputFile)!= NULL) {
        bufferIndex += strlen(buffer + bufferIndex);
        if (bufferIndex >= BUFFER_SIZE) {
            printf("Error: input file too large.\n");
            return 1;
        }
    }

    buffer[bufferIndex] = '\0';
    word = strtok(buffer, " \t\r\n\f\v.,?!;:\"'");

    while (word!= NULL) {
        int wordIndex = 0;
        while (wordCounts[wordIndex].count > 0 && strcasecmp(word, wordCounts[wordIndex].word)!= 0) {
            wordIndex++;
        }

        if (wordCounts[wordIndex].count == 0) {
            strncpy(wordCounts[wordIndex].word, word, MAX_WORD_LENGTH - 1);
            wordCounts[wordIndex].word[MAX_WORD_LENGTH - 1] = '\0';
            wordCounts[wordIndex].count = 1;
        } else {
            wordCounts[wordIndex].count++;
        }

        word = strtok(NULL, " \t\r\n\f\v.,?!;:\"'");
    }

    qsort(wordCounts, MAX_WORDS, sizeof(WordCount), compareWords);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }

    free(wordCounts);
    fclose(inputFile);

    return 0;
}