//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*) a;
    const WordCount* wordB = (const WordCount*) b;
    return strcmp(wordA->word, wordB->word);
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_NUM_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int wordIndex = 0;
        char* word = strtok(line, " \t\n\r\f\v.,!?;:\"'");
        while (word!= NULL && wordIndex < MAX_NUM_WORDS) {
            int wordLength = strlen(word);
            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                strcpy(wordCounts[wordIndex].word, word);
                wordCounts[wordIndex].count = 1;
                wordIndex++;
            }
            word = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    printWordCounts(wordCounts, numWords);

    fclose(file);
    return 0;
}