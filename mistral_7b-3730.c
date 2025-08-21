//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Word {
    char *word;
    int count;
} Word;

void addWord(Word **words, int *num_words, char *word) {
    int i;
    for (i = 0; i < *num_words; i++) {
        if (strcmp((*words)[i].word, word) == 0) {
            (*words)[i].count++;
            return;
        }
    }

    *words = realloc(*words, sizeof(Word) * (*num_words + 1));
    (*words)[*num_words].word = strdup(word);
    (*words)[*num_words].count = 1;
    (*num_words)++;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Word *words = NULL;
    int num_words = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n\r.,;:!?");
        while (token) {
            for (int i = 0; token[i]; i++) {
                token[i] = tolower(token[i]);
            }
            addWord(&words, &num_words, token);
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(file);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }

    free(words);

    return 0;
}