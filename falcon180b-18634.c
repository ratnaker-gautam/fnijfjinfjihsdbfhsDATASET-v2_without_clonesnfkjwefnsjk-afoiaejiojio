//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printFrequencies(WordFrequency *frequencies, int numWords) {
    qsort(frequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char *line = NULL;
    size_t line_size = 0;
    ssize_t read;

    WordFrequency *frequencies = calloc(MAX_WORDS, sizeof(WordFrequency));
    if (frequencies == NULL) {
        printf("Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    int numWords = 0;
    while ((read = getline(&line, &line_size, file))!= -1) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int index = rand() % MAX_WORDS;
            while (index < numWords && strcmp(frequencies[index].word, word) == 0) {
                index = (index + rand() % (MAX_WORDS - numWords)) % MAX_WORDS;
            }

            strcpy(frequencies[index].word, word);
            frequencies[index].count++;

            numWords++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printFrequencies(frequencies, numWords);

    free(line);
    free(frequencies);

    return 0;
}