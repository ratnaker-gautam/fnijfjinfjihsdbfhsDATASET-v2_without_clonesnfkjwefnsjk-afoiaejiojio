//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWordCount(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    WordCount *wordCounts = NULL;
    int wordCountSize = 0;

    while ((read = getline(&line, &len, fp)) != -1) {
        char *word = strtok(line, " \t\n");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < wordCountSize; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                wordCounts = realloc(wordCounts, (wordCountSize + 1) * sizeof(WordCount));
                wordCounts[wordCountSize].word = strdup(word);
                wordCounts[wordCountSize].count = 1;
                wordCountSize++;
            }

            word = strtok(NULL, " \t\n");
        }
    }

    free(line);
    fclose(fp);

    qsort(wordCounts, wordCountSize, sizeof(WordCount), compareWordCount);

    for (int i = 0; i < wordCountSize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        free(wordCounts[i].word);
    }

    free(wordCounts);

    return 0;
}