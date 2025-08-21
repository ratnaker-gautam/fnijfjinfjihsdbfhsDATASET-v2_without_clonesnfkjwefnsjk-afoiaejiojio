//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency *wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    WordFrequency wordFrequency[MAX_NUM_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[wordLength] = tolower(ch);
            wordLength++;
        } else if (wordLength > 0) {
            word[wordLength] = '\0';
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: Too many words.\n");
                exit(1);
            }
            strcpy(wordFrequency[numWords].word, word);
            wordFrequency[numWords].count = 1;
            numWords++;
            wordLength = 0;
        }
    }

    if (wordLength > 0) {
        word[wordLength] = '\0';
        if (numWords >= MAX_NUM_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        strcpy(wordFrequency[numWords].word, word);
        wordFrequency[numWords].count = 1;
        numWords++;
    }

    fclose(file);

    printWordFrequency(wordFrequency, numWords);

    return 0;
}