//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void processLine(char *line, WordFrequency words[MAX_WORDS]) {
    char *word = strtok(line, ",.!?;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            if (strcmp(word, "the")!= 0) {
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, "") == 0) {
                        strncpy(words[i].word, word, MAX_WORD_LENGTH);
                        words[i].count = 1;
                        break;
                    }
                }
            }
        }
        word = strtok(NULL, ",.!?;:");
    }
}

void printWordFrequencies(WordFrequency words[MAX_WORDS]) {
    qsort(words, MAX_WORDS, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *fp;
    char line[1000];
    WordFrequency words[MAX_WORDS];

    memset(words, 0, sizeof(WordFrequency) * MAX_WORDS);

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        processLine(line, words);
    }

    fclose(fp);

    printWordFrequencies(words);

    return 0;
}