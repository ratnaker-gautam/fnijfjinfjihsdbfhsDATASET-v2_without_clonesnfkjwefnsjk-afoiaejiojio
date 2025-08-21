//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_CAPACITY 1024

typedef struct Word {
    char data[WORD_CAPACITY];
    int count;
} Word;

Word word_pool[1024];
int word_pool_index = 0;

void add_word(const char *word) {
    int i;
    for (i = 0; i < word_pool_index; ++i) {
        if (strcmp(word, word_pool[i].data) == 0) {
            ++word_pool[i].count;
            return;
        }
    }

    if (word_pool_index >= sizeof(word_pool) / sizeof(Word)) {
        fprintf(stderr, "Word pool overflow.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(word_pool[word_pool_index++].data, word);
    word_pool[word_pool_index - 1].count = 1;
}

int main() {
    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        token = strtok(line, " \t\n\r.,;:!?");
        while (token != NULL) {
            for (int i = 0; i < 32 && isalpha(token[i]); ++i) {
                token[i] = tolower(token[i]);
            }
            add_word(token);
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    for (int i = 0; i < word_pool_index; ++i) {
        printf("%s: %d\n", word_pool[i].data, word_pool[i].count);
    }

    return EXIT_SUCCESS;
}