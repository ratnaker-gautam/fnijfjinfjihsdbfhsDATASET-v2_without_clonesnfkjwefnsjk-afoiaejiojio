//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWordCounts(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return wc2->count - wc1->count;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buffer[4096];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *word = strtok(buffer, " ,.;:!?\n\r\t");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (numWords >= MAX_WORDS) {
                    fprintf(stderr, "Error: Maximum number of words reached (%d)\n", MAX_WORDS);
                    return EXIT_FAILURE;
                }
                wordCounts[numWords].word = strdup(word);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, " ,.;:!?\n\r\t");
        }
    }

    fclose(fp);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWordCounts);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        free(wordCounts[i].word);
    }

    return EXIT_SUCCESS;
}