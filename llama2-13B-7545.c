//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

void spell_check(char *word) {
    int i, j, k;
    char c, d, e;
    int length = strlen(word);
    int correct = 0;

    // Cast a spell to summon the spell checker
    srand(time(NULL));

    // Loop through each character in the word
    for (i = 0; i < length; i++) {
        c = word[i];

        // Check if the character is a letter
        if (isalpha(c)) {
            // Loop through each letter in the word
            for (j = i + 1; j < length; j++) {
                d = word[j];

                // Check if the letter is a correct spelling
                if (d == c) {
                    correct++;
                }

                // Check if the letter is a typos
                if (d != c) {
                    // If the letter is a typos, cast a spell to correct it
                    e = d;
                    word[j] = c;
                    correct++;
                }
            }
        }
    }

    // Print the result
    printf("Correct spellings: %d\n", correct);
}

int main() {
    char word[50];

    // Ask the user for a word to spell check
    printf("Enter a word: ");
    fgets(word, 50, stdin);

    // Spell check the word
    spell_check(word);

    return 0;
}