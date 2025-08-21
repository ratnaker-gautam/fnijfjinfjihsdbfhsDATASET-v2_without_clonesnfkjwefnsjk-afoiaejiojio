//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH_MAX 100

typedef struct {
    char word[WORD_LENGTH_MAX];
    int count;
} WordFrequency;

void init_word_frequency(WordFrequency* word_frequency) {
    memset(word_frequency, 0, sizeof(WordFrequency));
}

void add_word(WordFrequency* word_frequency, char* word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcasecmp(word_frequency[i].word, word) == 0) {
            word_frequency[i].count++;
            return;
        }
    }
    if (word_frequency->count < MAX_WORDS) {
        strcpy(word_frequency[word_frequency->count].word, word);
        word_frequency[word_frequency->count].count = 1;
        word_frequency->count++;
    }
}

void print_word_frequency(WordFrequency* word_frequency) {
    int i;
    for (i = 0; i < word_frequency->count; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
    }
}

int main() {
    WordFrequency word_frequency;
    init_word_frequency(&word_frequency);

    char input[WORD_LENGTH_MAX];
    while (fgets(input, WORD_LENGTH_MAX, stdin)) {
        int length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[--length] = '\0';
        }
        char* word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            add_word(&word_frequency, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_frequency(&word_frequency);

    return 0;
}