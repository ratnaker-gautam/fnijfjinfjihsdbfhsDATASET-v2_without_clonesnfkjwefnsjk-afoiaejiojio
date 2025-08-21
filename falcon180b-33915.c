//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void add_word(Word *words, int num_words, char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_words(Word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH + 1];
    Word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        while (token!= NULL) {
            add_word(words, num_words, token);
            token = strtok(NULL, " ");
        }
    }

    print_words(words, num_words);

    return 0;
}