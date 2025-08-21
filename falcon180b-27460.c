//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void printWordCounts(WordCount* wordCounts, int count) {
    qsort(wordCounts, count, sizeof(WordCount), compareWords);

    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char** argv) {
    FILE* file = fopen("input.txt", "r");
    char line[100];
    char* token;
    WordCount wordCounts[MAX_WORDS];
    int count = 0;

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (count >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(wordCounts[count].word, token);
            wordCounts[count].count = 1;
            count++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    printWordCounts(wordCounts, count);

    return 0;
}