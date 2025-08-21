//LLAMA2-13B DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAX_WORDS 10

typedef struct {
    char *word;
    int frequency;
} word_t;

void generate_words(word_t *words, int max_words) {
    int i, j, k;
    char *word;

    for (i = 0; i < max_words; i++) {
        word = malloc(MAX_LENGTH * sizeof(char));
        if (word == NULL) {
            printf("Memory allocation failed\n");
            return;
        }

        for (j = 0; j < MAX_LENGTH; j++) {
            word[j] = 'a' + (rand() % 26);
        }

        word[MAX_LENGTH - 1] = '\0';

        for (k = 0; k < i; k++) {
            if (strcmp(words[k].word, word) == 0) {
                free(word);
                break;
            }
        }

        if (k == i) {
            words[i].word = word;
            words[i].frequency = 1;
        }
    }
}

void print_words(word_t *words, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%d. %s\n", i + 1, words[i].word);
    }
}

int main() {
    word_t words[MAX_WORDS];
    int num_words = 0;

    srand(time(NULL));

    generate_words(words, MAX_WORDS);

    print_words(words, num_words);

    return 0;
}