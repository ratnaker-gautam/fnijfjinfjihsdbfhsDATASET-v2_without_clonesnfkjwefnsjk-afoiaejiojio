//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;
    return strcmp(word1->word, word2->word);
}

int main(int argc, char **argv) {
    FILE *inputFile;
    char inputBuffer[1024];
    char *inputString;
    char *token;
    WordCount wordCounts[MAX_WORD_COUNT];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        fprintf(stderr, "Error: could not open file '%s'.\n", argv[1]);
        exit(1);
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        inputString = inputBuffer;
        while ((token = strtok(inputString, ",.?!;:\"'"))!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_WORD_COUNT) {
                    fprintf(stderr, "Error: too many unique words.\n");
                    exit(1);
                }
                strncpy(wordCounts[numWords].word, token, MAX_WORD_LENGTH);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            inputString = NULL;
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}