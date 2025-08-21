//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *w1 = (WordCount *)a;
    WordCount *w2 = (WordCount *)b;
    return strcmp(w1->word, w2->word);
}

void countWords(char *line, WordCount *wordCounts) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            if (wordCounts[0].word[0] == '\0') {
                strcpy(wordCounts[0].word, word);
            } else {
                memmove(wordCounts + 1, wordCounts, sizeof(WordCount) * MAX_WORDS);
                strcpy(wordCounts[0].word, word);
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printTopWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    printf("Top %d words:\n", numWords);
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        countWords(line, wordCounts);
        numWords = MAX_WORDS;
    }

    fclose(fp);
    printTopWords(wordCounts, numWords);

    return 0;
}