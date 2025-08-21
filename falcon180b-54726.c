//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

void printWords(WordFrequency *words, int numWords) {
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *token;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    printf("Enter some text:\n");
    fgets(input, sizeof(input), stdin);

    token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        for (int i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (numWords >= MAX_WORDS) {
            printf("Too many words!\n");
            exit(1);
        }

        strncpy(words[numWords].word, token, MAX_WORD_LENGTH);
        words[numWords].count = 1;
        numWords++;

        token = strtok(NULL, ",.?!;:");
    }

    printWords(words, numWords);

    return 0;
}