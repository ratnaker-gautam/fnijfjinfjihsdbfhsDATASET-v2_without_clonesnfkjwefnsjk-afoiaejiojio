//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void InitializeWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < 256; i++) {
        wordCounts[i].count = 0;
    }
}

int CompareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void PrintWordCounts(WordCount *wordCounts) {
    qsort(wordCounts, 256, sizeof(WordCount), CompareWords);

    for (int i = 0; i < 256; i++) {
        if (wordCounts[i].count > 0) {
            printf("%c: %d\n", i, wordCounts[i].count);
        }
    }
}

int main() {
    FILE *file = fopen("logfile.txt", "r");

    if (file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[256];

    InitializeWordCounts(wordCounts);

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " ");

        while (word!= NULL) {
            int index = tolower(word[0]) - 'a';

            if (index >= 0 && index < 256) {
                wordCounts[index].count++;
            }

            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    PrintWordCounts(wordCounts);

    return 0;
}