//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compareWordFrequency(const void *a, const void *b)
{
    WordFrequency *wa = (WordFrequency *)a;
    WordFrequency *wb = (WordFrequency *)b;
    return strcmp(wa->word, wb->word);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        printf("Usage: %s <text file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror(" fopen");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    char *word;
    int wordCount = 0;
    WordFrequency *wordFrequency = NULL;

    while (fgets(buffer, sizeof(buffer), file)) {
        for (word = strtok(buffer, " \t\n\r"); word != NULL; word = strtok(NULL, " \t\n\r")) {
            int i;
            for (i = 0; i < wordCount; i++) {
                if (strcmp(word, wordFrequency[i].word) == 0) {
                    wordFrequency[i].count++;
                    break;
                }
            }
            if (i == wordCount) {
                wordFrequency = realloc(wordFrequency, (wordCount + 1) * sizeof(WordFrequency));
                wordFrequency[wordCount].word = strdup(word);
                wordFrequency[wordCount].count = 1;
                wordCount++;
            }
        }
    }

    fclose(file);

    qsort(wordFrequency, wordCount, sizeof(WordFrequency), compareWordFrequency);

    int i;
    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }

    free(wordFrequency);

    return EXIT_SUCCESS;
}