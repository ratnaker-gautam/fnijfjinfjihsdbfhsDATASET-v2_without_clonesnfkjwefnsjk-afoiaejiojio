//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STATE 10
#define ALPHABET_SIZE 26
#define WORD_LENGTH 20

typedef struct {
    int next[ALPHABET_SIZE];
    int is_final;
} State;

State states[MAX_STATE];

void init_fsm() {
    int i, j;

    for (i = 0; i < MAX_STATE; i++) {
        states[i].is_final = 0;
        for (j = 0; j < ALPHABET_SIZE; j++)
            states[i].next[j] = -1;
    }

    // Initialize the starting state
    states[0].next['A'] = 1;
    states[0].next['B'] = 1;

    // Initialize the first state
    states[1].is_final = 1;

    // Initialize the second state
    for (i = 0; i < ALPHABET_SIZE; i++)
        states[1].next[i] = (i == '.' || i == ' ') ? 2 : -1;

    // Initialize the third state
    states[2].next['C'] = 3;
    states[2].next['D'] = 3;

    // Initialize the fourth state
    for (i = 0; i < ALPHABET_SIZE; i++)
        states[3].next[i] = (i == '.' || i == ' ' || i == '\n') ? 0 : -1;
}

int analyze_word(const char *word) {
    int state = 0, i;

    for (i = 0; word[i]; i++) {
        if (states[state].next[tolower(word[i])] == -1)
            return 0; // Invalid word
        state = states[state].next[tolower(word[i])];
    }

    return states[state].is_final;
}

int main() {
    char input[100][WORD_LENGTH];
    int i, result;

    init_fsm();

    fgets(input[0], WORD_LENGTH, stdin); // Read the first line

    for (i = 1; i < 10; i++) { // Read the remaining lines
        fgets(input[i], WORD_LENGTH, stdin);
        input[i][strlen(input[i]) - 1] = '\0'; // Remove newline character
        result = analyze_word(input[i]);
        printf("Line %d: %s -> %s\n", i + 1, input[i], result ? "Translatable" : "Untranslatable");
    }

    return 0;
}