//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_THEORIES 10
#define MAX_THEORY_LENGTH 100
#define WORDS_COUNT 20

typedef struct {
    char *word;
    int index;
} Word;

Word theory_words[WORDS_COUNT];

void read_file(char *filename, Word *words, int count) {
    FILE *file = fopen(filename, "r");
    char line[1024];
    char *token;
    int i = 0;

    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, " \t\n\r\f");
        while (token != NULL) {
            if (i >= count) {
                printf("Warning: Too many words in file %s\n", filename);
                exit(EXIT_FAILURE);
            }
            theory_words[i].word = strdup(token);
            theory_words[i].index = i;
            i++;
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(file);
}

int main() {
    int i, j, k;
    char theory[MAX_THEORY_LENGTH];
    int random_seed;

    srand(time(NULL));
    random_seed = rand();

    printf("Seed: %d\n", random_seed);

    read_file("conspiracy_words.txt", theory_words, WORDS_COUNT);

    for (i = 0; i < NUM_THEORIES; i++) {
        memset(theory, 0, MAX_THEORY_LENGTH);

        j = rand() % WORDS_COUNT;
        strcat(theory, theory_words[j].word);
        theory_words[j].index = -1;

        for (k = 0; k < 5; k++) {
            j = rand() % (WORDS_COUNT - 1);
            while (theory_words[j].index != -1) {
                j++;
                if (j >= WORDS_COUNT) {
                    j = 0;
                }
            }
            strcat(theory, " ");
            strcat(theory, theory_words[j].word);
            theory_words[j].index = -1;
        }

        printf("Theory %d: %s\n", i + 1, theory);
    }

    for (i = 0; i < WORDS_COUNT; i++) {
        free(theory_words[i].word);
    }

    return EXIT_SUCCESS;
}