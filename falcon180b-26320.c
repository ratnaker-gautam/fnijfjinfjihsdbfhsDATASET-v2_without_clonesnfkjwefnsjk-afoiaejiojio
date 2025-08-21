//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main() {
    FILE* inputFile;
    char line[1000];
    char* word;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        word = strtok(line, ",.?!;:\n\r");
        while (word!= NULL) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (numWords >= MAX_NUM_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }
            strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
            words[numWords].count = 1;
            numWords++;
            word = strtok(NULL, ",.?!;:\n\r");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}