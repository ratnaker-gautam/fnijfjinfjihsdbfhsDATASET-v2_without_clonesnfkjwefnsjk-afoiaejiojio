//Falcon-180B DATASET v1.0 Category: Text processing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

void readWords(const char *filename, WordCount *wordCounts, int count) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Warning: ignoring word '%s' (too long)\n", word);
            } else {
                WordCount *wc = wordCounts;
                while (wc->word!= NULL) {
                    if (strcmp(wc->word, word) == 0) {
                        wc->count++;
                        break;
                    }
                    wc++;
                }
                if (wc->word == NULL) {
                    wc->word = strdup(word);
                    wc->count = 1;
                }
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);
}

void printWords(const WordCount *wordCounts, int count) {
    printf("Word\tCount\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename [filename...]\n", argv[0]);
        return 1;
    }

    int count = 0;
    WordCount wordCounts[MAX_LINE_LENGTH/MAX_WORD_LENGTH];

    for (int i = 1; i < argc; i++) {
        readWords(argv[i], wordCounts, MAX_LINE_LENGTH/MAX_WORD_LENGTH);
        count++;
    }

    printf("Total words: %d\n", count);
    printWords(wordCounts, count);

    return 0;
}