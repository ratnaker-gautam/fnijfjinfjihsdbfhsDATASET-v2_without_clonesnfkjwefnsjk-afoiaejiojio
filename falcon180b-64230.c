//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 2048
#define MAX_WORD_SIZE 64
#define MAX_NUM_WORDS 256

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    int numWords = 0;
    WordCount words[MAX_NUM_WORDS];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;");
        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: Too many words.\n");
                exit(1);
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, ",.?!;");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}