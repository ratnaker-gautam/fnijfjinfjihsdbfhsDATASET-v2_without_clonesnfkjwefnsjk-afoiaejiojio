//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int getWordCount(char *line, WordCount *wordCounts, int maxWordCount) {
    int count = 0;
    char *word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL && count < maxWordCount) {
        if (strlen(word) > 0) {
            strcpy(wordCounts[count].word, word);
            wordCounts[count].count = 1;
            count++;
        }
        word = strtok(NULL, " \t\n\r\f\v");
    }
    return count;
}

void printWordCounts(WordCount *wordCounts, int count) {
    qsort(wordCounts, count, sizeof(WordCount), compareWords);
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int maxWordCount = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int wordCount = getWordCount(line, wordCounts, MAX_WORD_COUNT);
        if (wordCount > maxWordCount) {
            maxWordCount = wordCount;
        }
    }

    fclose(file);
    printWordCounts(wordCounts, maxWordCount);

    return 0;
}