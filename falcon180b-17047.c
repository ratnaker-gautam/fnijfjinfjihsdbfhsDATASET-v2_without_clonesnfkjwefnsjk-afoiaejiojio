//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Not enough arguments. Please provide a log file as an argument.\n");
        return 1;
    }

    FILE* logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        fprintf(stderr, "Error opening log file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    WordCount words[MAX_LINE_SIZE];

    while (fgets(line, MAX_LINE_SIZE, logFile)!= NULL) {
        int numWords = 0;
        char* wordStart = line;
        char* wordEnd = strtok(line, " ");

        while (wordEnd!= NULL) {
            if (numWords >= MAX_LINE_SIZE) {
                fprintf(stderr, "Too many words in line: %s\n", line);
                continue;
            }

            strncpy(words[numWords].word, wordStart, MAX_WORD_SIZE);
            words[numWords].word[MAX_WORD_SIZE - 1] = '\0';
            words[numWords].count = 1;

            wordStart = wordEnd + 1;
            numWords++;

            wordEnd = strtok(NULL, " ");
        }
    }

    fclose(logFile);

    qsort(words, MAX_LINE_SIZE, sizeof(WordCount), compareWords);

    for (int i = 0; i < MAX_LINE_SIZE; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}