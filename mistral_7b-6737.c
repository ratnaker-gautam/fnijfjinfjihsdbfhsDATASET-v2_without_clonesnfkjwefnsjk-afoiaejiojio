//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct Word {
    char *word;
    int count;
} Word;

void add_word(Word **words, int *num_words, char *word) {
    if (*num_words == 0) {
        *words = malloc(sizeof(Word));
        (*words)->word = strdup(word);
        (*words)->count = 1;
        *num_words = 1;
    } else {
        int i;
        for (i = 0; i < *num_words; i++) {
            if (strcmp((*words + i)->word, word) == 0) {
                (*words + i)->count++;
                return;
            }
        }
        *words = realloc(*words, (*num_words + 1) * sizeof(Word));
        (*words + *num_words)->word = strdup(word);
        (*words + *num_words)->count = 1;
        (*num_words)++;
    }
}

void process_line(char *line, Word **words, int *num_words) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        for (int i = 0; i < *num_words; i++) {
            if (strcmp((*words + i)->word, token) == 0) {
                (*words + i)->count++;
                break;
            }
        }
        add_word(words, num_words, token);
        token = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char buffer[1024];
    Word *words = NULL;
    int num_words = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        process_line(buffer, &words, &num_words);
    }

    fclose(file);

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }

    free(words);

    return 0;
}