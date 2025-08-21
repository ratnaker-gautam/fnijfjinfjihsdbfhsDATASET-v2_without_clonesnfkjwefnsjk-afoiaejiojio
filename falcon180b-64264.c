//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void readFile(const char* filename, WordFrequency* freqTable) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char line[1024];
    char word[MAX_WORD_LEN];
    int wordLen = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            char c = tolower(line[i]);
            if (isalpha(c)) {
                if (wordLen == MAX_WORD_LEN) {
                    printf("Error: Word too long\n");
                    exit(1);
                }
                word[wordLen++] = c;
            } else {
                if (wordLen > 0) {
                    word[wordLen] = '\0';
                    int index = hash(word);
                    freqTable[index].count++;
                    wordLen = 0;
                }
            }
        }
        if (wordLen > 0) {
            word[wordLen] = '\0';
            int index = hash(word);
            freqTable[index].count++;
            wordLen = 0;
        }
    }

    fclose(file);
}

int hash(const char* word) {
    int hash = 0;
    int i;
    for (i = 0; i < strlen(word); i++) {
        hash = (hash * 31 + tolower(word[i])) % MAX_WORDS;
    }
    return hash;
}

void printWordFrequencies(WordFrequency* freqTable) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (freqTable[i].count > 0) {
            printf("%s: %d\n", freqTable[i].word, freqTable[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    WordFrequency freqTable[MAX_WORDS];
    memset(freqTable, 0, sizeof(freqTable));

    readFile(argv[1], freqTable);

    printWordFrequencies(freqTable);

    return 0;
}