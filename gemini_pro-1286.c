//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
// "Claude Shannon" Word Frequency Counter

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

WordFrequency wordFrequencies[MAX_WORDS];
int numWords = 0;

int compareWordFrequencies(const void *a, const void *b) {
    WordFrequency *wf1 = (WordFrequency *)a;
    WordFrequency *wf2 = (WordFrequency *)b;
    return wf2->count - wf1->count;  // Sort by descending frequency
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *word = strtok(buffer, " ,.;:!?\n");
        while (word != NULL) {
            int len = strlen(word);
            if (len > 0 && len <= MAX_WORD_LENGTH) {
                for (int i = 0; i < len; i++) {
                    word[i] = tolower(word[i]);
                }

                int found = 0;
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(word, wordFrequencies[i].word) == 0) {
                        wordFrequencies[i].count++;
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    strcpy(wordFrequencies[numWords].word, word);
                    wordFrequencies[numWords].count = 1;
                    numWords++;
                }
            }

            word = strtok(NULL, " ,.;:!?\n");
        }
    }

    fclose(file);

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWordFrequencies);

    double total = 0;
    for (int i = 0; i < numWords; i++) {
        total += wordFrequencies[i].count;
    }

    for (int i = 0; i < numWords; i++) {
        double frequency = (double)wordFrequencies[i].count / total;
        double information = -log2(frequency);

        printf("%s: %d (%.4f bits)\n", wordFrequencies[i].word, wordFrequencies[i].count, information);
    }

    return EXIT_SUCCESS;
}