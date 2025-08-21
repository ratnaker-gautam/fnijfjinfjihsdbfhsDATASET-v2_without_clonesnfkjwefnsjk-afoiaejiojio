//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: immersive
// Behold, intrepid explorer of alien realms, for I present to you an enigmatic translator that unlocks the secrets of celestial tongues!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the enigmatic Alien Language Lexicon
typedef struct alien_dict_entry {
    char *alien_word;
    char *english_translation;
} AlienDictEntry;

// Our celestial Rosetta Stone
AlienDictEntry alien_dictionary[] = {
    {"xibble", "hello"},
    {"zoobla", "goodbye"},
    {"floop", "friend"},
    {"quark", "water"},
    {"froon", "food"},
    {"gleep", "happy"},
    {"blop", "sad"},
    {"krunk", "angry"},
    {"snorf", "tired"},
    {"ziggy", "night"}
};

// The number of known celestial glyphs
#define ALIEN_DICTIONARY_SIZE (sizeof(alien_dictionary) / sizeof(AlienDictEntry))

int main(int argc, char **argv) {
    // Introduce our celestial voyage
    printf("\nGreetings, intrepid traveler of alien worlds! Welcome to the Enigma Translator, where the celestial languages of distant realms are unveiled.\n\n");

    // Greet the alien visitor
    printf("Greetings, alien visitor! Please enter a sentence in your cryptic tongue, and I shall endeavor to decipher its enigmatic depths:\n\n");

    // Receive the alien's message and store its celestial secrets
    char alien_sentence[1024];
    fgets(alien_sentence, sizeof(alien_sentence), stdin);

    // Commence the translation ritual, deciphering each alien word
    char *alien_word = strtok(alien_sentence, " ");
    while (alien_word != NULL) {
        // Search the depths of the alien lexicon for a match
        int found_translation = 0;
        for (int i = 0; i < ALIEN_DICTIONARY_SIZE; i++) {
            if (strcmp(alien_word, alien_dictionary[i].alien_word) == 0) {
                // Eureka! A linguistic connection has been forged!
                printf("%s ", alien_dictionary[i].english_translation);
                found_translation = 1;
                break;
            }
        }

        // If no translation was found, we must consult the cosmic archives
        if (!found_translation) {
            printf("%s ", "???");
        }

        // Continue our extraterrestrial linguistic expedition
        alien_word = strtok(NULL, " ");
    }

    // Conclude the translation ritual, bridging the gap between celestial and terrestrial tongues
    printf("\nThere, traveler. The enigmatic veil of alien speech has been lifted. May this newfound understanding guide you in your cosmic adventures.\n\n");

    return 0;
}