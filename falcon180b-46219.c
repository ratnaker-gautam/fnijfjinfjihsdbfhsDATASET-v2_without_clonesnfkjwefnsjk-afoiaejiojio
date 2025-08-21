//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void init_word_counts(WordCount* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }
}

void add_word(WordCount* word_counts, char* word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    strncpy(word_counts[0].word, word, MAX_WORD_LENGTH);
    word_counts[0].count = 1;
}

void print_word_counts(WordCount* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    srand(time(NULL));
    char input_text[10000];
    printf("Enter a text to analyze: ");
    fgets(input_text, sizeof(input_text), stdin);
    input_text[strcspn(input_text, "\n")] = '\0';

    WordCount word_counts[MAX_WORDS];
    init_word_counts(word_counts);

    char* token = strtok(input_text, ",.!?;:");
    while (token!= NULL) {
        add_word(word_counts, token);
        token = strtok(NULL, ",.!?;:");
    }

    printf("Word counts:\n");
    print_word_counts(word_counts);

    return 0;
}