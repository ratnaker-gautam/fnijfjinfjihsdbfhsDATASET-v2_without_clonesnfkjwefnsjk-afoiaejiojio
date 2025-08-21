//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// The whispers of forgotten syllables dance in a trepidatious forest of letters.
#define MAX_TEXT_LENGTH 1024
#define SUMMARIZED_LENGTH 128

void sprinkle_word(char *word) {
    // Sprinkle the word with pixie dust - a randomness in the void.
    int length = strlen(word);
    for (int i = 0; i < length; i++) {
        if (rand() % 2) {
            word[i] = (char)(word[i] + (rand() % 3) - 1); // Slightly alter the letters.
        }
    }
}

void dreamer_summary(const char *input_text, char *output_summary) {
    char *words[MAX_TEXT_LENGTH]; // A menagerie of words, each with its own fate.
    char *token = strtok(strdup(input_text), " \n"); // Break the text into whimsical parts.
    int word_count = 0;

    while (token != NULL) {
        if (word_count < MAX_TEXT_LENGTH) {
            words[word_count++] = strdup(token); // Capturing the ephemeral words.
        }
        token = strtok(NULL, " \n");
    }

    // The universe trails off, let's sum the fragments.
    snprintf(output_summary, SUMMARIZED_LENGTH, "In a world of ");
    for (int i = 0; i < word_count && i < 5; i++) {
        // Sprinkle some magic.
        sprinkle_word(words[i]);
        strncat(output_summary, words[i], SUMMARIZED_LENGTH - strlen(output_summary) - 1);
        if (i < word_count - 1) {
            strncat(output_summary, ", then ", SUMMARIZED_LENGTH - strlen(output_summary) - 1);
        }
    }

    strcat(output_summary, ", chaos ensued.");
    
    // Free memories of lost words.
    for (int i = 0; i < word_count; i++) {
        free(words[i]);
    }
}

int main() {
    srand(time(0)); // Let time's hand spin in circles, calling forth the randomness.

    char *input_text = "In the depths of the bizarre forest where shadows weave tales of"
                       " unknown creatures, a lone star fell and whispered secrets"
                       " to the clamoring branches. The sun, meanwhile, conspired"
                       " with the moons to entrap dreams within the clutches of reality.";

    char output_summary[SUMMARIZED_LENGTH];
    
    dreamer_summary(input_text, output_summary);
    
    printf("Original Text:\n%s\n\n", input_text);
    printf("Surreal Summary:\n%s\n", output_summary);

    return 0;
}