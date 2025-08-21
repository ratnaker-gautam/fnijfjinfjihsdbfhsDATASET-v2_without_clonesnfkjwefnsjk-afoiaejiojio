//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random theory
void generate_theory(char* theory) {
    int theory_length = strlen(theory);

    // Generate a random number of words to replace
    int num_words = rand() % 5 + 1;

    // Generate random indices to replace words at
    int indices[num_words];
    for (int i = 0; i < num_words; i++) {
        indices[i] = rand() % theory_length;
    }

    // Shuffle the indices
    for (int i = 0; i < num_words; i++) {
        int j = rand() % num_words;
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }

    // Replace words with random alternatives
    for (int i = 0; i < num_words; i++) {
        theory[indices[i]] = '\0';
        char* word = &theory[indices[i] + 1];
        int word_length = strlen(word);
        char* alternatives[] = {"aliens", "government", "secret society", "illuminati", "conspiracy"};
        char* alternative = alternatives[rand() % 5];
        strncpy(word, alternative, word_length);
    }
}

int main() {
    srand(time(NULL));

    // List of conspiracy theories
    char* theories[] = {
        "The moon landing was faked.",
        "9/11 was an inside job.",
        "The earth is flat.",
        "Vaccines cause autism.",
        "The government is hiding evidence of extraterrestrial life.",
        "The illuminati control world events.",
        "The Titanic was sunk on purpose.",
        "The Holocaust never happened.",
        "The moon is a hologram.",
        "The CIA killed JFK."
    };

    int num_theories = sizeof(theories) / sizeof(theories[0]);

    // Loop through all theories and generate a random version
    for (int i = 0; i < num_theories; i++) {
        char theory[1000];
        strcpy(theory, theories[i]);
        generate_theory(theory);
        printf("%s\n", theory);
    }

    return 0;
}