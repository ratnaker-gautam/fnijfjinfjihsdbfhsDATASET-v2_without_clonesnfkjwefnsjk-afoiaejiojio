//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

Word word_list[MAX_WORDS];
int num_words = 0;

void add_word(const char *word) {
    for (int i = 0; i < num_words; ++i) {
        if (strcmp(word_list[i].word, word) == 0) {
            ++word_list[i].count;
            return;
        }
    }

    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(word_list[num_words].word, word);
    word_list[num_words].count = 1;
    ++num_words;
}

int main() {
    char line[1024];
    char *token;

    printf("Word Count Tool\n");
    printf("-----------------\n");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        token = strtok(line, " \t.,;:!?(){}[]\n");
        while (token != NULL) {
            for (int i = 0; i < 256; ++i) {
                if (isalpha(i)) {
                    token[tolower(i) - 'a'] = tolower(token[i]);
                }
            }
            add_word(token);
            token = strtok(NULL, " \t.,;:!?(){}[]\n");
        }
    }

    printf("\nWord count:\n");
    for (int i = 0; i < num_words; ++i) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }

    return 0;
}