//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct ConspiracyTheory {
    char title[MAX_WORDS * MAX_WORD_LENGTH];
    char details[MAX_WORDS * MAX_WORD_LENGTH];
};

void generate_theory(struct ConspiracyTheory *theory) {
    srand(time(NULL));

    int num_words_title = rand() % (MAX_WORDS - 2) + 2;
    int num_words_details = rand() % (MAX_WORDS - 2) + 2;

    for (int i = 0; i < num_words_title; i++) {
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_length] = '\0';
        strcat(theory->title, word);
        strcat(theory->title, " ");
    }

    strcat(theory->title, "conspiracy theory: ");

    for (int i = 0; i < num_words_details; i++) {
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_length] = '\0';
        strcat(theory->details, word);
        strcat(theory->details, " ");
    }
}

int main() {
    struct ConspiracyTheory theory;

    int num_theories = rand() % MAX_CONSPIRACIES + 1;

    for (int i = 0; i < num_theories; i++) {
        generate_theory(&theory);
        printf("Conspiracy Theory #%d:\nTitle: %s\nDetails: %s\n\n", i + 1, theory.title, theory.details);
    }

    return 0;
}