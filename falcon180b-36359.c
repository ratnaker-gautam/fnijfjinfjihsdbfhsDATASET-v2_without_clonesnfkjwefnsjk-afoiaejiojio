//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_WORDS 20
#define MAX_WORD_LENGTH 20

typedef struct {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words;
} Theory;

// Function to generate a random theory
void generate_theory(Theory* theory) {
    srand(time(NULL));

    theory->num_words = rand() % MAX_WORDS + 1;

    for (int i = 0; i < theory->num_words; i++) {
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        theory->words[i][word_length - 1] = '\0';

        for (int j = 0; j < word_length - 1; j++) {
            theory->words[i][j] = rand() % 26 + 'a';
        }
    }
}

// Function to print a random theory
void print_theory(Theory* theory) {
    printf("Theory: ");

    for (int i = 0; i < theory->num_words; i++) {
        printf("%s ", theory->words[i]);
    }

    printf("\n");
}

// Function to generate and print multiple random theories
void generate_theories(int num_theories) {
    Theory theories[MAX_THEORIES];

    for (int i = 0; i < num_theories; i++) {
        generate_theory(&theories[i]);
        print_theory(&theories[i]);
    }
}

int main() {
    int num_theories = rand() % 10 + 1;

    printf("Generating %d random conspiracy theories:\n", num_theories);
    generate_theories(num_theories);

    return 0;
}