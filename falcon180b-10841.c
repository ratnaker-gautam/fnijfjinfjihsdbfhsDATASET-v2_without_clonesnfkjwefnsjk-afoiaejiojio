//Falcon-180B DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

void readFile(FILE* file, char* buffer, int bufferSize) {
    int ch;
    int index = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (index >= bufferSize - 1) {
            printf("Buffer overflow!\n");
            exit(1);
        }
        buffer[index++] = ch;
    }
    buffer[index] = '\0';
}

void processWords(char* buffer, WordCount* wordCounts, int numWords) {
    char* wordStart = buffer;
    while (*wordStart!= '\0') {
        char* wordEnd = wordStart;
        while (isalnum(*wordEnd)) {
            wordEnd++;
        }
        int wordLength = wordEnd - wordStart;
        if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
            strncpy(wordCounts[numWords].word, wordStart, wordLength);
            wordCounts[numWords].word[wordLength] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;
        }
        wordStart = wordEnd;
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compare);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }
    char buffer[MAX_WORD_LENGTH * 100];
    readFile(file, buffer, sizeof(buffer));
    fclose(file);

    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    processWords(buffer, wordCounts, numWords);

    printWordCounts(wordCounts, numWords);

    return 0;
}