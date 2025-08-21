//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int is_valid;
} word_t;

void load_dictionary(word_t *dictionary) {
    FILE *fp;
    char filename[] = "dictionary.txt";
    char word[WORD_LENGTH];

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    int i = 0;
    while (fscanf(fp, "%s%*c", word) != EOF) {
        strcpy(dictionary[i].word, word);
        dictionary[i].is_valid = 1;
        i++;
    }

    fclose(fp);
}

int is_valid_word(char *word, word_t *dictionary) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(dictionary[i].word, word) == 0 && dictionary[i].is_valid == 1) {
            return 1;
        }
    }

    return 0;
}

int main() {
    word_t dictionary[MAX_WORDS];
    load_dictionary(dictionary);

    char input[100];
    char *word;

    printf("Welcome to the Ruined Lands Spell Checker.\n");
    printf("Enter a word, type 'quit' to exit.\n");

    while (1) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline character

        word = strtok(input, " ");

        if (strcmp(word, "quit") == 0) {
            break;
        }

        if (is_valid_word(word, dictionary)) {
            printf("'%s' is a valid word.\n", word);
        } else {
            printf("'%s' is not a valid word.\n", word);
        }
    }

    return 0;
}