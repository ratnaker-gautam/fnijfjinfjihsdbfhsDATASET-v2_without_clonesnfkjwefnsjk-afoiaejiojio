//Falcon-180B DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE* file, char* buffer, int* bufferSize) {
    int c;
    while ((c = fgetc(file))!= EOF) {
        if (*bufferSize == 1) {
            printf("Buffer overflow. Exiting program.\n");
            exit(1);
        }
        buffer[*bufferSize - 1] = c;
        (*bufferSize)--;
    }
    buffer[*bufferSize] = '\0';
}

void tokenize(char* buffer, WordCount* wordCounts) {
    char* word = strtok(buffer, ",.?!;:\"'()[]{}<>");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            if (wordCounts[MAX_WORDS - 1].count == 0) {
                strcpy(wordCounts[MAX_WORDS - 1].word, word);
                wordCounts[MAX_WORDS - 1].count = 1;
            }
        }
        word = strtok(NULL, ",.?!;:\"'()[]{}<>");
    }
}

void printWordCounts(WordCount* wordCounts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char buffer[MAX_WORD_LENGTH * 100];
    int bufferSize = 0;
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }
    readFile(file, buffer, &bufferSize);
    fclose(file);

    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(WordCount) * MAX_WORDS);

    tokenize(buffer, wordCounts);
    printWordCounts(wordCounts);

    return 0;
}