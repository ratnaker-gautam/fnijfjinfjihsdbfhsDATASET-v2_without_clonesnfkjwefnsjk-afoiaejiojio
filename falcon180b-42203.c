//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char *word;
    int frequency;
};

struct word *words[MAX_WORDS];
int num_words = 0;

int compare_words(const void *a, const void *b) {
    struct word *word_a = (struct word *)a;
    struct word *word_b = (struct word *)b;

    return strcmp(word_a->word, word_b->word);
}

void add_word(char *word) {
    struct word *new_word = malloc(sizeof(struct word));

    new_word->word = strdup(word);
    new_word->frequency = 1;

    int index = num_words;
    while (index > 0 && strcmp(words[index-1]->word, word) > 0) {
        words[index] = words[index-1];
        index--;
    }

    words[index] = new_word;
    num_words++;
}

void print_word_frequencies() {
    qsort(words, num_words, sizeof(struct word *), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i]->word, words[i]->frequency);
    }
}

int main() {
    char line[MAX_WORD_LENGTH];

    while (fgets(line, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            char *lowercase_word = strdup(word);
            for (int i = 0; i < strlen(lowercase_word); i++) {
                lowercase_word[i] = tolower(lowercase_word[i]);
            }

            add_word(lowercase_word);

            free(lowercase_word);

            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_frequencies();

    return 0;
}