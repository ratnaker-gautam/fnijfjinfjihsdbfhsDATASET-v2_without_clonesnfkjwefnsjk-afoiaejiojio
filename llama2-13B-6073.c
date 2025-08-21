//LLAMA2-13B DATASET v1.0 Category: Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

void init_dictionary(word_t **dict) {
    int i, j;
    for (i = 0; i < MAX_LENGTH; i++) {
        dict[i] = (word_t *)calloc(1, sizeof(word_t));
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            dict[i]->word[j] = 'a';
        }
        dict[i]->frequency = 1;
    }
}

void add_word(word_t **dict, char *word) {
    int i, j;
    for (i = 0; i < MAX_LENGTH; i++) {
        if (strcmp(dict[i]->word, word) == 0) {
            dict[i]->frequency++;
            return;
        }
    }
    // word not found, add it to the dictionary
    for (j = 0; j < MAX_WORD_LENGTH; j++) {
        dict[i]->word[j] = word[j];
    }
    dict[i]->frequency = 1;
}

void print_dictionary(word_t **dict) {
    int i;
    for (i = 0; i < MAX_LENGTH; i++) {
        printf("%d: %s\n", dict[i]->frequency, dict[i]->word);
    }
}

int main() {
    word_t **dict;
    init_dictionary(&dict);

    char input[MAX_LENGTH];
    int count = 0;
    while (1) {
        printf("Enter a word or 'quit': ");
        fgets(input, MAX_LENGTH, stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        add_word(&dict, input);
        count++;
    }
    print_dictionary(dict);

    // Free memory
    for (int i = 0; i < MAX_LENGTH; i++) {
        free(dict[i]);
    }
    free(dict);

    return 0;
}