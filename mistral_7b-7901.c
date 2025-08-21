//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define SEED_SIZE 16
#define NUM_THEORIES 10
#define WORD_SIZE 10
#define MAX_THEORY_LEN (NUM_THEORIES * WORD_SIZE)

// Conspiracy word pool
const char *conspiracy_words[SEED_SIZE] = {
    "Illuminati",
    "Reptilians",
    "Moon landing",
    "JFK assassination",
    "Area 51",
    "9/11 Truth",
    "Chemtrails",
    "Flat Earth",
    "New World Order",
    "Lizard People"
};

// Function to generate random index for conspiracy words
int random_index(int size) {
    return rand() % size;
}

// Function to generate random conspiracy theory
void generate_theory(char theory[MAX_THEORY_LEN]) {
    int i, j, word_index, space_index;

    // Initialize theory string with first conspiracy word
    strcpy(theory, conspiracy_words[random_index(SEED_SIZE)]);

    // Generate remaining parts of the theory
    for (i = 0; i < NUM_THEORIES - 1; i++) {
        word_index = random_index(SEED_SIZE);
        j = 0;
        space_index = 0;

        // Find the space index in current theory string
        while (theory[space_index] != '\0' && theory[space_index] != ' ') {
            space_index++;
        }

        // Append new conspiracy word with a space
        strncat(theory, &conspiracy_words[word_index][0], WORD_SIZE);
        strncat(theory, " ", 1);
    }

    // Ensure the last theory word is not followed by a space
    theory[strlen(theory) - 1] = '\0';
}

// Function to print conspiracy theory
void print_theory(char theory[MAX_THEORY_LEN]) {
    printf("Theory: %s\n", theory);
}

// Main function to generate and print conspiracy theories
int main() {
    srand(time(NULL));
    char theory[MAX_THEORY_LEN];

    for (int i = 0; i < 5; i++) {
        generate_theory(theory);
        print_theory(theory);
    }

    return 0;
}