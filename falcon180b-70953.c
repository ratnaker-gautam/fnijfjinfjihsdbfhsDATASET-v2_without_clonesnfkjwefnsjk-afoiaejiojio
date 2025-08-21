//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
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

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void addWord(char *text, int *wordCount, WordCount *words) {
    char *word = strtok(text, ",.!?;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < *wordCount; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == *wordCount) {
            if (*wordCount >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strcpy(words[*wordCount].word, word);
            words[*wordCount].count = 1;
            (*wordCount)++;
        }
        word = strtok(NULL, ",.!?;:");
    }
}

void printWords(WordCount *words, int wordCount) {
    qsort(words, wordCount, sizeof(WordCount), compareWords);
    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[100000];
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    printf("Enter text:");
    fgets(text, sizeof(text), stdin);

    addWord(text, &wordCount, words);

    printWords(words, wordCount);

    return 0;
}