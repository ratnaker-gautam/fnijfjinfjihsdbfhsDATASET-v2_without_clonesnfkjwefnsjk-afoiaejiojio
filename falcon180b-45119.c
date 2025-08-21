//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 30
#define MAX_WORD_COUNT 5000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char *word;
    Word words[MAX_WORD_COUNT];
    int wordCount = 0;
    int i = 0;
    int j = 0;
    int k = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (strlen(word) > 0) {
                if (isalpha(word[0])) {
                    if (wordCount >= MAX_WORD_COUNT) {
                        printf("Error: Maximum number of words exceeded.\n");
                        exit(1);
                    }

                    strcpy(words[wordCount].word, word);
                    words[wordCount].count = 1;
                    wordCount++;
                }
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(words, wordCount, sizeof(Word), compareWords);

    printf("Top 10 most frequent words:\n");

    for (i = 0; i < 10 && i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}