//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct Word {
    char *word;
    int count;
};

void init(struct Word *word_list) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_list[i].word = NULL;
        word_list[i].count = 0;
    }
}

void add_word(struct Word *word_list, char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_list[i].word == NULL) {
            word_list[i].word = strdup(word);
            word_list[i].count = 1;
            return;
        } else if (strcmp(word_list[i].word, word) == 0) {
            word_list[i].count++;
            return;
        }
    }
}

void print_word_list(struct Word *word_list) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_list[i].word!= NULL) {
            printf("%s: %d\n", word_list[i].word, word_list[i].count);
        }
    }
}

int main() {
    struct Word word_list[MAX_WORDS];
    init(word_list);
    char *input_buffer = NULL;
    size_t input_buffer_size = 0;
    getline(&input_buffer, &input_buffer_size, stdin);
    char *token = strtok(input_buffer, ",.?!;:");
    while (token!= NULL) {
        add_word(word_list, token);
        token = strtok(NULL, ",.?!;:");
    }
    print_word_list(word_list);
    return 0;
}