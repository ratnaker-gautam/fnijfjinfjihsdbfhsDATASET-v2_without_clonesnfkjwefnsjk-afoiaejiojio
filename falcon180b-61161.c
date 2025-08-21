//Falcon-180B DATASET v1.0 Category: Text processing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    int cmp = strcmp(wordA->word, wordB->word);

    if (cmp == 0) {
        return wordA->count - wordB->count;
    }

    return cmp;
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LEN];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            int len = strlen(token);

            if (len > MAX_WORD_LEN - 1) {
                len = MAX_WORD_LEN - 1;
            }

            strncpy(words[numWords].word, token, len);
            words[numWords].word[len] = '\0';
            words[numWords].count = 1;

            numWords++;

            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                break;
            }

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}