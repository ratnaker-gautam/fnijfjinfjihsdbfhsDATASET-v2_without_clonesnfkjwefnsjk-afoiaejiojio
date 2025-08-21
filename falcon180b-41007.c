//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Vocabulary;

void init_vocabulary(Vocabulary *vocab) {
    vocab->num_words = 0;
}

void add_word(Vocabulary *vocab, char *word) {
    for (int i = 0; i < vocab->num_words; i++) {
        if (strcmp(vocab->words[i].word, word) == 0) {
            vocab->words[i].count++;
            return;
        }
    }
    if (vocab->num_words >= MAX_WORDS) {
        printf("Error: Vocabulary is full.\n");
        exit(1);
    }
    strcpy(vocab->words[vocab->num_words].word, word);
    vocab->words[vocab->num_words].count = 1;
    vocab->num_words++;
}

void print_vocabulary(Vocabulary *vocab) {
    for (int i = 0; i < vocab->num_words; i++) {
        printf("%s: %d\n", vocab->words[i].word, vocab->words[i].count);
    }
}

int main() {
    Vocabulary vocab;
    init_vocabulary(&vocab);

    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *word = strtok(input, ",.?!;\n");
        while (word!= NULL) {
            add_word(&vocab, word);
            word = strtok(NULL, ",.?!;\n");
        }
    }

    print_vocabulary(&vocab);

    return 0;
}