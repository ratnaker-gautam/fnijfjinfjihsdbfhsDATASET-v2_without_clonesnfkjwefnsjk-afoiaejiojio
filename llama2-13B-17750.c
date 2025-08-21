//LLAMA2-13B DATASET v1.0 Category: Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

// Function to generate a random word
void generate_word(char *word) {
    int i, j;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }
}

// Function to generate a random sentence
void generate_sentence(char *sentence, int max_length) {
    int i, j;
    for (i = 0; i < max_length; i++) {
        sentence[i] = 'a' + (rand() % 26);
        if (i == 0) {
            // Start with a capital letter
            sentence[i] = 'A' + (rand() % 26);
        } else if (i % 2 == 0) {
            // End with a period
            sentence[i] = '.';
        }
    }
}

int main() {
    char word[MAX_WORD_LENGTH];
    char sentence[MAX_SENTENCE_LENGTH];

    // Generate a random word
    generate_word(word);

    // Generate a random sentence
    generate_sentence(sentence, MAX_SENTENCE_LENGTH);

    // Print the sentence
    printf("The sentence is: %s\n", sentence);

    // Print the word
    printf("The word is: %s\n", word);

    return 0;
}