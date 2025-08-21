//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LENGTH_MAX 20

typedef struct {
    char word[WORD_LENGTH_MAX];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *) a;
    WordFrequency *word2 = (WordFrequency *) b;

    return strcmp(word1->word, word2->word);
}

void printFrequencyTable(WordFrequency *table, int numWords) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", table[i].word, table[i].count);
    }
}

int main() {
    char input[1000000];
    char word[WORD_LENGTH_MAX];
    WordFrequency table[MAX_WORDS];
    int numWords = 0;

    fgets(input, sizeof(input), stdin);
    char *token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        int len = strlen(token);
        if (len > WORD_LENGTH_MAX) {
            printf("Error: Word '%s' is too long.\n", token);
            return 1;
        }

        strcpy(word, token);
        for (int i = 0; i < len; i++) {
            word[i] = tolower(word[i]);
        }

        WordFrequency *found = bsearch(word, table, numWords, sizeof(WordFrequency), compareWords);
        if (found == NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                return 1;
            }

            strcpy(found->word, word);
            found->count = 1;
            numWords++;
        } else {
            found->count++;
        }

        token = strtok(NULL, ",.?!;:");
    }

    qsort(table, numWords, sizeof(WordFrequency), compareWords);
    printFrequencyTable(table, numWords);

    return 0;
}