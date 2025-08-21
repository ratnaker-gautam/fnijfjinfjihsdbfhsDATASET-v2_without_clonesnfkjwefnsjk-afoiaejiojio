//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE *file, WordCount *wordCounts, int numWords) {
    char line[MAX_WORD_LENGTH];
    char *word;
    int i;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_NUM_WORDS) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, " ");
        }
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordCount wordCounts[MAX_NUM_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        return 1;
    }

    readFile(file, wordCounts, numWords);

    fclose(file);
    printWordCounts(wordCounts, numWords);

    return 0;
}