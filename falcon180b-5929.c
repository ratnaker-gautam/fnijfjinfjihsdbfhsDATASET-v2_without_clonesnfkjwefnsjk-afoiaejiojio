//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_COUNT 100
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void countWords(char* line, WordCount* counts, int maxCount) {
    char* word = strtok(line, ",.!?;:");
    while (word!= NULL && maxCount > 0) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        int found = 0;
        for (i = 0; i < maxCount; i++) {
            if (strcmp(counts[i].word, word) == 0) {
                counts[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(counts[maxCount - 1].word, word);
            counts[maxCount - 1].count = 1;
            maxCount++;
        }
        word = strtok(NULL, ",.!?;:");
    }
}

void printCounts(WordCount* counts, int count) {
    printf("Total words: %d\n", count);
    printf("Word counts:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount counts[MAX_WORD_COUNT];
    int count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        countWords(line, counts, MAX_WORD_COUNT);
        count++;
    }

    fclose(file);

    printCounts(counts, count);

    return 0;
}