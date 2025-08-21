//Falcon-180B DATASET v1.0 Category: Text processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *w1 = (WordCount *)a;
    WordCount *w2 = (WordCount *)b;

    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *inputFile;
    char inputLine[MAX_WORD_LEN * 10];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(inputLine, sizeof(inputLine), inputFile)!= NULL) {
        char *token = strtok(inputLine, " \t\n\r\f");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }

            WordCount *word = &words[numWords];
            strcpy(word->word, token);
            word->count = 1;

            numWords++;

            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}