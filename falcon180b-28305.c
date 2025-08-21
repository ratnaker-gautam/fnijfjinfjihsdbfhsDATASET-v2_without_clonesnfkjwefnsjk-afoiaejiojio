//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 64

typedef struct {
    char* word;
    int count;
} WordCount;

void countWords(char* line, WordCount* counts) {
    char* word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i = 0;
        while (counts[i].word!= NULL && strcmp(word, counts[i].word)!= 0) {
            i++;
        }
        if (counts[i].word == NULL) {
            counts[i].word = strdup(word);
        }
        counts[i].count++;
        word = strtok(NULL, ",.?!;:");
    }
}

void printCounts(WordCount* counts, int numWords) {
    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        if (counts[i].word!= NULL) {
            printf("%s: %d\n", counts[i].word, counts[i].count);
        }
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount counts[MAX_WORD_LENGTH];
    int numWords = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        countWords(line, counts);
        numWords = MAX_WORD_LENGTH;
    }

    fclose(file);

    printCounts(counts, numWords);

    return 0;
}