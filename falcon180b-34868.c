//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[1000];
    char word[MAX_WORD_LENGTH];
    char *token;
    int numWords = 0;
    WordFrequency *wordFrequencies = NULL;
    int i;

    printf("Enter text: ");
    fgets(input, 1000, stdin);

    token = strtok(input, ",.!?;:\"'");
    while (token!= NULL) {
        if (numWords >= MAX_NUM_WORDS) {
            printf("Error: too many words. ");
            exit(1);
        }
        strcpy(word, token);
        wordFrequencies = (WordFrequency *)realloc(wordFrequencies, sizeof(WordFrequency) * (numWords + 1));
        if (wordFrequencies == NULL) {
            printf("Error: out of memory. ");
            exit(1);
        }
        wordFrequencies[numWords].word[0] = '\0';
        strcat(wordFrequencies[numWords].word, word);
        wordFrequencies[numWords].frequency = 1;
        numWords++;
        token = strtok(NULL, ",.!?;:\"'");
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    free(wordFrequencies);
    return 0;
}