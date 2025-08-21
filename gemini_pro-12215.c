//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: cheerful
// Welcome to Planet Blorg, where we speak a language that's quite a thrill!
// Introducing the C Alien Language Translator, where fun words await with a wink.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Blorgian dictionary: a treasure trove of cheerful expressions!
const char *blorgian[] = {
    "Blorb", "A hearty greeting, like a friendly burp!",
    "Glub", "A bubbly chuckle, as if your stomach's erupting with glee!",
    "Froop", "A bouncy leap of excitement, like a joyful kangaroo!",
    "Sprocket", "A whirring sound of amazement, as if your brain's turning gears!",
    "Zog", "A playful nudge, like a gentle poke from a cosmic cosmic octopus!",
    "Gleep", "A slimy slurp of contentment, as if you've just devoured a delicious space slug!",
    "Wibble", "A wobbly wiggle of confusion, like a cosmic jellyfish trying to find its way!",
    "Splort", "A splatter of laughter, like a playful cosmic water balloon fight!",
    "Flibbertygibbet", "A nonsensical chatter, like a group of aliens giggling in a spaceship!",
    "Humdinger", "A colossal compliment, as if you've just witnessed the birth of a new star!"
};

// Our trusty translator, ready to turn Earthling words into Blorgian wonders!
void translateToBlorgian(char *earthlingSentence) {
    // Loop through the Earthling sentence, one word at a time.
    char *word = strtok(earthlingSentence, " ");
    while (word != NULL) {
        // Search our Blorgian dictionary for a matching translation.
        int found = 0;
        for (int i = 0; i < 10; i++) {
            if (strcmp(word, blorgian[2 * i]) == 0) {
                // We've found a match! Time to Blorgify this word!
                printf("%s ", blorgian[2 * i + 1]);
                found = 1;
                break;
            }
        }
        // If we didn't find a match, let's keep the original word. Earthlings have their charm too!
        if (!found) {
            printf("%s ", word);
        }
        // Onto the next word in the sentence!
        word = strtok(NULL, " ");
    }
}

int main() {
    // Let's get chatty! Invite our Earthling friend to say something in their language.
    printf("Greetings, Earthling! Utter a sentence in your strange tongue, and I shall translate it with glee!\n");

    // Earthling's sentence: a verbal adventure waiting to be Blorgified!
    char earthlingSentence[100];
    fgets(earthlingSentence, 100, stdin);

    // Prepare for translation: let's remove the pesky newline character.
    earthlingSentence[strcspn(earthlingSentence, "\n")] = '\0';

    // Time for the grand Blorgian translation! Prepare for a cosmic linguistic explosion!
    printf("Behold, Earthling! Your sentence in the glorious tongue of Blorg:\n");
    translateToBlorgian(earthlingSentence);

    // Parting words of Blorgian wisdom: a cheerful cosmic farewell!
    printf("\nFarewell, Earthling! May your days be filled with blorbs and froops!\n");
    return 0;
}