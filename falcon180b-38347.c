//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    srand(time(NULL));

    char inputText[100000];
    printf("Enter the text to translate:\n");
    fgets(inputText, sizeof(inputText), stdin);

    char *words[MAX_WORDS];
    int numWords = 0;

    char *token = strtok(inputText, ",.?!;:\"'");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            return 1;
        }

        int length = strlen(token);
        if (length > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            return 1;
        }

        strcpy(words[numWords], token);
        numWords++;

        token = strtok(NULL, ",.?!;:\"'");
    }

    WordFrequency frequencies[MAX_WORDS];
    for (int i = 0; i < numWords; i++) {
        frequencies[i].word[0] = '\0';
        frequencies[i].count = 0;
    }

    for (int i = 0; i < numWords; i++) {
        int j;
        for (j = 0; j < i; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                break;
            }
        }

        if (j == i) {
            strcpy(frequencies[i].word, words[i]);
            frequencies[i].count = 1;
        } else {
            frequencies[j].count++;
        }
    }

    qsort(frequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }

    return 0;
}