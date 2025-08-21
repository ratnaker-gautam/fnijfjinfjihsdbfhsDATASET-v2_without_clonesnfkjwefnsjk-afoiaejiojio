//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAX_WORDS 10

typedef struct {
    char *word;
    int count;
} word_t;

void init_dict(word_t *dict) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        dict[i].word = malloc(sizeof(char) * MAX_LENGTH);
        dict[i].count = 0;
    }
}

void add_word(word_t *dict, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(dict[i].word, word) == 0) {
            dict[i].count++;
            return;
        }
    }
    // word not found, add it to the dictionary
    dict[i].word = malloc(sizeof(char) * MAX_LENGTH);
    strcpy(dict[i].word, word);
    dict[i].count = 1;
}

void print_dict(word_t *dict) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        printf("%d: %s\n", i, dict[i].word);
    }
}

int main() {
    word_t dict[MAX_WORDS];
    init_dict(dict);

    char input[MAX_LENGTH];
    int count = 0;

    while (1) {
        printf("Enter a word: ");
        fgets(input, MAX_LENGTH, stdin);

        add_word(dict, input);

        count++;
        if (count % 10 == 0) {
            print_dict(dict);
        }
    }

    return 0;
}