//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void add_word(struct word *words, int num_words, char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_words(struct word *words, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    int num_words = 0;

    printf("Enter text to analyze:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    char *token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        add_word(words, num_words, token);
        token = strtok(NULL, ",.?!;:");
    }

    print_words(words, num_words);

    return 0;
}