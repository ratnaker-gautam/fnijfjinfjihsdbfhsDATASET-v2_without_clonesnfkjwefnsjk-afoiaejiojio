//Falcon-180B DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *)a;
    const WordFrequency *wordB = (const WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

void readFile(FILE *file, char *buffer, int bufferSize) {
    int ch;
    int index = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (index >= bufferSize - 1) {
            fprintf(stderr, "Buffer overflow\n");
            exit(1);
        }
        buffer[index++] = tolower(ch);
    }
    buffer[index] = '\0';
}

void processWords(char *buffer, WordFrequency *wordFrequencies) {
    char *word = strtok(buffer, ",.!?;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(wordFrequencies[i].word, word) == 0) {
                wordFrequencies[i].frequency++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            if (wordFrequencies[MAX_WORDS - 1].frequency > 0) {
                fprintf(stderr, "Too many unique words\n");
                exit(1);
            }
            strcpy(wordFrequencies[MAX_WORDS - 1].word, word);
            wordFrequencies[MAX_WORDS - 1].frequency = 1;
        }
        word = strtok(NULL, ",.!?;:");
    }
}

void printWordFrequencies(WordFrequency *wordFrequencies) {
    qsort(wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].frequency > 0) {
            printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file '%s'\n", argv[1]);
        return 1;
    }
    char buffer[MAX_WORD_LENGTH];
    readFile(file, buffer, MAX_WORD_LENGTH);
    WordFrequency wordFrequencies[MAX_WORDS];
    memset(wordFrequencies, 0, sizeof(wordFrequencies));
    processWords(buffer, wordFrequencies);
    printWordFrequencies(wordFrequencies);
    return 0;
}