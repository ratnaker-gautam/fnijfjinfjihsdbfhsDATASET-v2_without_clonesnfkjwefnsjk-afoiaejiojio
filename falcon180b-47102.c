//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SIZE 10000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_SIZE];
    int count;
} WordCount;

void readFile(FILE *file, char *buffer, int size) {
    int count = 0;
    while (count < size && fscanf(file, "%s", buffer + count)!= EOF) {
        count++;
    }
    buffer[count] = '\0';
}

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void printTopWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    printf("Top %d words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char buffer[MAX_SIZE];
    int bufferSize = 0;
    readFile(file, buffer, bufferSize);

    int numWords = 0;
    WordCount wordCounts[MAX_WORDS];
    char *word = strtok(buffer, " \t\r\n\f\v,.!?;:\"'");
    while (word!= NULL && numWords < MAX_WORDS) {
        if (strlen(word) > 0) {
            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;
        }
        word = strtok(NULL, " \t\r\n\f\v,.!?;:\"'");
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    printTopWords(wordCounts, numWords);

    fclose(file);
    return 0;
}