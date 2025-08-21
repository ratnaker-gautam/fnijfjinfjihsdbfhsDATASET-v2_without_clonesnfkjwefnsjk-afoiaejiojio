//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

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
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter some text:\n");
    fgets(input, sizeof(input), stdin);

    for (i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
        }
    }

    char *token = strtok(input, " ");
    while (token!= NULL) {
        int j;
        for (j = 0; j < numWords; j++) {
            if (strcmp(token, words[j].word) == 0) {
                words[j].frequency++;
                break;
            }
        }

        if (j == numWords) {
            if (numWords == MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }

            strcpy(words[numWords].word, token);
            words[numWords].frequency = 1;
            numWords++;
        }

        token = strtok(NULL, " ");
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}