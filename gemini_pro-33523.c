//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINESIZE 1024
#define MAXWORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

WordCount words[MAXWORDS];

int main() {
    char line[LINESIZE];
    int wordsCount = 0;
    int wordsSize = 0;

    while (fgets(line, LINESIZE, stdin)) {
        char *word = strtok(line, " \t\n");
        while (word) {
            int found = 0;
            for (int i = 0; i < wordsCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (wordsCount == MAXWORDS) {
                    fprintf(stderr, "Error: Too many unique words. Increase MAXWORDS.\n");
                    exit(1);
                }
                words[wordsCount].word = strdup(word);
                words[wordsCount].count = 1;
                wordsCount++;
                wordsSize++;
            }
            word = strtok(NULL, " \t\n");
        }
    }

    qsort(words, wordsCount, sizeof(WordCount), (int (*)(const void *, const void *))strcmp);

    for (int i = 0; i < wordsCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    for (int i = 0; i < wordsCount; i++) {
        free(words[i].word);
    }

    return 0;
}