//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int CompareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void CountWords(char *text) {
    char word[MAX_WORD_LENGTH];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    strcpy(word, "");
    token = strtok(text, " ");

    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            exit(1);
        }

        strcpy(words[numWords].word, word);
        words[numWords].count = 1;
        numWords++;

        strcpy(word, token);
        token = strtok(NULL, " ");
    }

    if (strlen(word) > 0) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            exit(1);
        }

        strcpy(words[numWords].word, word);
        words[numWords].count = 1;
        numWords++;
    }

    qsort(words, numWords, sizeof(WordCount), CompareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    char text[1000000];
    fread(text, sizeof(char), 1000000, file);
    fclose(file);

    CountWords(text);

    return 0;
}