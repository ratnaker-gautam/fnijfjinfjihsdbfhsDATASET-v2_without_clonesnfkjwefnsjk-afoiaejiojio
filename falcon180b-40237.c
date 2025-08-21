//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void printTopWords(WordCount *wordCounts, int numWords) {
    printf("Top %d Words:\n", numWords);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount wordCounts[MAX_SIZE];
    int numWords = 0;

    srand(time(NULL));

    file = fopen("cyberpunk.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:\"'");

        while (word!= NULL) {
            if (numWords >= MAX_SIZE) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    printTopWords(wordCounts, numWords);

    return 0;
}