//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[10000];
    char *token;
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter some text:\n");
    fgets(input, sizeof(input), stdin);

    token = strtok(input, " \t\n\r\f\v");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Too many words!\n");
            exit(1);
        }

        strcpy(words[numWords].word, token);
        words[numWords].count = 1;
        numWords++;

        token = strtok(NULL, " \t\n\r\f\v");
    }

    qsort(words, numWords, sizeof(Word), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}