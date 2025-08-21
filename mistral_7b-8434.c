//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int is_valid;
} word_t;

word_t dictionary[MAX_WORDS];

void load_dictionary(const char *filename) {
    FILE *fp;
    int i = 0;
    char line[1024];

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open dictionary file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        int len = strlen(line);
        if (len > WORD_LENGTH) {
            fprintf(stderr, "Warning: word %s is too long\n", line);
            continue;
        }

        strcpy(dictionary[i].word, line);
        dictionary[i].is_valid = 1;
        i++;
    }

    fclose(fp);
}

int is_valid_word(const char *word) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word, dictionary[i].word) == 0 && dictionary[i].is_valid) {
            return 1;
        }
    }

    return 0;
}

int main() {
    const char *filename = "dictionary.txt";
    int i;

    load_dictionary(filename);

    char input[1024];
    while (1) {
        printf("Enter a word to check (type 'quit' to exit): ");
        scanf("%s", input);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        if (strlen(input) > WORD_LENGTH) {
            printf("Error: word %s is too long\n", input);
            continue;
        }

        if (is_valid_word(input)) {
            printf("Congratulations! %s is a valid word!\n", input);
        } else {
            printf("Sorry, %s is not a valid word. Did you mean 'quit'?\n", input);
        }
    }

    return 0;
}