//Falcon-180B DATASET v1.0 Category: Data mining ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    srand(time(NULL));

    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *token;
        int wordLength;
        int isPunctuation;

        numWords++;

        if (numWords > MAX_WORDS) {
            printf("Reached maximum number of words: %d\n", MAX_WORDS);
            break;
        }

        token = strtok(line, ",.?!;:\"'()[]{}<>");
        while (token!= NULL) {
            wordLength = strlen(token);
            isPunctuation = 0;

            for (i = 0; i < wordLength; i++) {
                if (!isalpha(token[i])) {
                    isPunctuation = 1;
                    break;
                }
            }

            if (!isPunctuation) {
                strcpy(wordCounts[numWords - 1].word, token);
                wordCounts[numWords - 1].count++;
            }

            token = strtok(NULL, ",.?!;:\"'()[]{}<>");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}