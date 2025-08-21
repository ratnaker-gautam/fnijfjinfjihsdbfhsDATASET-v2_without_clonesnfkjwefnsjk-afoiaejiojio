//Falcon-180B DATASET v1.0 Category: Data mining ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1000];
    char* word = NULL;
    size_t len = 0;
    ssize_t read;
    int numWords = 0;
    WordCount wordCounts[MAX_WORDS];

    while ((read = getline(&line, &len, inputFile))!= -1) {
        if (numWords >= MAX_WORDS) {
            printf("Reached maximum number of words. Exiting.\n");
            break;
        }

        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LEN) {
                printf("Word '%s' is too long. Ignoring.\n", word);
                continue;
            }

            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Reached maximum number of words. Exiting.\n");
                    break;
                }

                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Word counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}