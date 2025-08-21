//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 3

// Function to check if a word is misspelled
int is_misspelled(char *word) {
    int i, j;
    for (i = 0; i < strlen(word); i++) {
        for (j = i + 1; j < strlen(word); j++) {
            if (word[i] == word[j]) {
                // If the word contains a repeated letter, it's misspelled
                return 1;
            }
        }
    }
    return 0;
}

// Function to check the spellings of all words in a sentence
int check_spellings(char *sentence) {
    int i, j, k;
    for (i = 0; i < strlen(sentence); i++) {
        // Check if the current word is misspelled
        if (is_misspelled(sentence + i)) {
            // If the word is misspelled, print the corrected spelling
            printf("Corrected spelling: %s\n", sentence + i);
            // Skip the current word and continue checking the next one
            continue;
        }
        // If the current word is not misspelled, check the next word
        i++;
    }
    return 0;
}

int main() {
    // Set the random seed for a unique set of words each time the program is run
    srand(time(NULL));

    // Create a list of words to check the spellings of
    char *words[] = {
        "colour", "favourite", "accomodation", "seperation", "exspecially",
        "suspected", "recomendation", "suggest"
    };

    // Create a sentence using the list of words
    char sentence[MAX_LENGTH];
    for (int i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        sentence[i * 2] = words[i][0];
        sentence[i * 2 + 1] = words[i][1];
    }

    // Check the spellings of all words in the sentence
    check_spellings(sentence);

    return 0;
}