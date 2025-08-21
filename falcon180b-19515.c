//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100
#define MAX_NUM_WORDS 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char sentence[MAX_SENTENCE_LENGTH];
    char delimiter[] = ",.?!;:";
    char *token;
    int numWords = 0;
    WordFrequency words[MAX_NUM_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        token = strtok(sentence, delimiter);

        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                break;
            }

            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: word too long.\n");
                exit(1);
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;

            numWords++;

            token = strtok(NULL, delimiter);
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}