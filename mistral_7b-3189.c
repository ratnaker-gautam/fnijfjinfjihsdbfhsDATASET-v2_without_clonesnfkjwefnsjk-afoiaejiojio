//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50
#define DICTIONARY_SIZE 1000

typedef struct word {
    char word[WORD_SIZE];
    int is_valid;
} word_t;

word_t dictionary[DICTIONARY_SIZE];

int init_dictionary() {
    FILE *fp = fopen("dictionary.txt", "r");
    int i = 0;
    if (fp == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        return 1;
    }

    while (fgets(dictionary[i].word, WORD_SIZE, fp) != NULL) {
        // Remove trailing newline character
        size_t len = strlen(dictionary[i].word);
        if (len > 0 && dictionary[i].word[len - 1] == '\n') {
            dictionary[i].word[len - 1] = '\0';
        }
        dictionary[i].is_valid = 1;
        i++;
    }

    fclose(fp);
    return 0;
}

int check_word(char *word) {
    int i;
    for (i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].word) == 0 && dictionary[i].is_valid) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char input[100];
    int i, is_valid;

    if (init_dictionary() != 0) {
        return 1;
    }

    printf("Welcome to the Spell Checker!\n");
    printf("Please enter a word, or type 'quit' to exit:\n");

    while (1) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            break;
        }

        is_valid = check_word(input);

        if (is_valid) {
            printf("'%s' is a valid word.\n", input);
        } else {
            printf("'%s' is not a valid word.\n", input);
        }

        printf("Please enter another word, or type 'quit' to exit:\n");
    }

    return 0;
}