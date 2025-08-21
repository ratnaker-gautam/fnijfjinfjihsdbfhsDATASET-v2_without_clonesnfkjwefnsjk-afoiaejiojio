//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define WORD_ARRAY_SIZE 10000

typedef struct Word {
    char *word;
    int count;
} Word;

void process_line(char line[], Word words[], int *num_words) {
    char *token;
    int i;

    for (i = 0; i < *num_words; i++) {
        if (strcmp(line, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }

    token = strtok(line, " \t\n\r,.;:!?");
    while (token != NULL) {
        for (i = 0; i < *num_words && strlen(words[i].word) < MAX_LINE_LENGTH; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                return;
            }
        }

        if (*num_words == WORD_ARRAY_SIZE) {
            Word *new_words = (Word *)realloc(words, sizeof(Word) * (WORD_ARRAY_SIZE * 2));
            if (new_words == NULL) {
                fprintf(stderr, "Error: Out of memory\n");
                exit(EXIT_FAILURE);
            }
            words = new_words;
        }

        words[*num_words].word = strdup(token);
        words[*num_words].count = 1;
        (*num_words)++;

        token = strtok(NULL, " \t\n\r,.;:!?");
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Word words[WORD_ARRAY_SIZE];
    int num_words = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error: Could not open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        process_line(line, words, &num_words);
    }

    fclose(file);

    printf("Word frequencies:\n");
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }

    free(words);

    return EXIT_SUCCESS;
}