//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Alien Language Translation Table
const char *alien_translation[] = {
    "blargh",
    "kaxxon",
    "qux",
    "zorg",
    "xenon",
    "plonk",
    "quux",
    "quz",
    "bork",
    "quuxqux"
};

// Function to translate English words to Alien Language
void translate_english_to_alien(char *english_word) {
    int length = strlen(english_word);
    int i;

    // Translate each letter to Alien Language
    for (i = 0; i < length; i++) {
        english_word[i] = tolower(english_word[i]);
        int index = english_word[i] - 'a';
        if (index >= 0 && index < 10) {
            strncat(english_word, alien_translation[index], strlen(alien_translation[index]));
            i += strlen(alien_translation[index]) - 1;
            length += strlen(alien_translation[index]);
        }
    }

    english_word[length] = '\0';
}

int main() {
    char english_word[100];

    printf("Hello Earthlings, welcome to our planet!\n");
    printf("To translate English words to our language, type the word and press enter:\n");

    while (1) {
        fgets(english_word, sizeof(english_word), stdin);
        english_word[strcspn(english_word, "\n")] = '\0';
        if (strlen(english_word) == 0) continue;

        translate_english_to_alien(english_word);

        printf("You said: %s\nOur language says: %s\n", english_word, english_word);
    }

    return 0;
}

// Error! You forgot to invite us to your party!
// We will now destroy your planet!
// muahahaha!