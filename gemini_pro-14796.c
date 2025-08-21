//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 20
#define MAX_WORDS 100

typedef struct {
    char *word;
    char *translation;
} Word;

Word dictionary[MAX_WORDS];
int num_words = 0;

void add_word(char *word, char *translation) {
    if (num_words >= MAX_WORDS) {
        fprintf(stderr, "Error: dictionary is full!\n");
        exit(1);
    }

    dictionary[num_words].word = strdup(word);
    dictionary[num_words].translation = strdup(translation);
    num_words++;
}

char *translate_word(char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return dictionary[i].translation;
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: could not open input file!\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), input_file) != NULL) {
        char *word = strtok(line, " ");
        while (word != NULL) {
            char *translation = translate_word(word);
            if (translation != NULL) {
                printf("%s ", translation);
            } else {
                printf("%s ", word);
            }
            word = strtok(NULL, " ");
        }
        printf("\n");
    }

    fclose(input_file);

    return 0;
}