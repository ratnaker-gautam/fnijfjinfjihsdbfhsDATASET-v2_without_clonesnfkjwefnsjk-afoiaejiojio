//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int length;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = (const Word *) a;
    const Word *wordB = (const Word *) b;

    return wordB->length - wordA->length;
}

void printWords(Word words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LEN];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LEN, stdin);

    char *token = strtok(sentence, ",.?!;:");
    Word words[MAX_WORD_LEN];
    int numWords = 0;

    while (token!= NULL) {
        if (numWords >= MAX_WORD_LEN) {
            printf("Too many words!\n");
            return 1;
        }

        strcpy(words[numWords].word, token);
        words[numWords].length = strlen(token);
        numWords++;

        token = strtok(NULL, ",.?!;:");
    }

    qsort(words, numWords, sizeof(Word), compareWords);

    printf("Sorted words by length:\n");
    printWords(words, numWords);

    return 0;
}