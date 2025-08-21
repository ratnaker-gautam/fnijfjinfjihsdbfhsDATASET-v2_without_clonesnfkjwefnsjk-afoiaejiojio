//LLAMA2-13B DATASET v1.0 Category: Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_GUESS_COUNT 10

struct turing {
    char sentence[MAX_SENTENCE_LENGTH];
    char guess[MAX_SENTENCE_LENGTH];
    int guess_count;
};

void init_turing(struct turing *t) {
    memset(t->sentence, 0, MAX_SENTENCE_LENGTH);
    memset(t->guess, 0, MAX_SENTENCE_LENGTH);
    t->guess_count = 0;
}

void print_turing(struct turing *t) {
    printf("Sentence: %s\n", t->sentence);
    printf("Guess: %s\n", t->guess);
    printf("Guess Count: %d\n", t->guess_count);
}

void run_turing(struct turing *t) {
    char next_char;
    int i;

    for (i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        next_char = getchar();
        t->sentence[i] = next_char;
        t->guess[i] = next_char;
    }

    t->guess_count = 0;

    while (1) {
        print_turing(t);

        // Generate the next character
        next_char = (t->guess_count % 2) ? '0' : '1';
        t->guess[t->guess_count] = next_char;
        t->guess_count++;

        // Check if the guess is correct
        if (t->sentence[t->guess_count - 1] == next_char) {
            printf("Correct guess! Guess count: %d\n", t->guess_count);
            break;
        }

        // If the guess is incorrect, print the correct character
        printf("Incorrect guess. Correct character is %c\n", next_char);
    }
}

int main() {
    struct turing t;

    init_turing(&t);

    run_turing(&t);

    return 0;
}