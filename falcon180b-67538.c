//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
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

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char **argv) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char *token;
    int lineNumber = 1;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        token = strtok(line, ",.!?;:\"'()[]{}<>");

        while (token!= NULL) {
            int wordLength = strlen(token);

            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many words in file\n");
                    fclose(inputFile);
                    return 1;
                }

                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }

        lineNumber++;
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count for file %s:\n", argv[1]);

    for (int i = 0; i < numWords; i++) {
        printf("%d. %s: %d\n", i + 1, words[i].word, words[i].count);
    }

    return 0;
}