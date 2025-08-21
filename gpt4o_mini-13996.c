//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100
#define NUM_PHRASES 5

// Enumeration for Cat Language phrases
typedef enum {
    GREETING,
    FOOD,
    PLAY,
    SLEEP,
    GOODBYE,
    UNKNOWN
} Phrase;

// Function to get the corresponding Cat Language phrase
Phrase getPhraseIndex(const char *input) {
    if (strcasecmp(input, "hello") == 0) return GREETING;
    if (strcasecmp(input, "food") == 0) return FOOD;
    if (strcasecmp(input, "play") == 0) return PLAY;
    if (strcasecmp(input, "sleep") == 0) return SLEEP;
    if (strcasecmp(input, "goodbye") == 0) return GOODBYE;
    return UNKNOWN;
}

// Translate English phrase to Cat Language
const char *translateToCatLanguage(Phrase phrase) {
    switch (phrase) {
        case GREETING: return "Meow, purrr!";
        case FOOD: return "Nom nom, purr!";
        case PLAY: return "Swish swish, meow!";
        case SLEEP: return "Zzzz, purrrrrr!";
        case GOODBYE: return "Meow, see you later!";
        default: return "Hiss? What does that mean?";
    }
}

// Main function
int main() {
    char input[MAX_INPUT];
    Phrase translatedPhrase;

    printf("Welcome to the Cat Language Translator!\n");
    printf("What would you like to say to your feline friend? Type 'exit' to leave.\n");

    while (1) {
        // Get user input
        printf("You: ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcasecmp(input, "exit") == 0) {
            printf("Cat Translator: Cat-astrophic exit! Purrs and meows to you!\n");
            break;
        }

        // Determine the phrase in Cat Language
        translatedPhrase = getPhraseIndex(input);
        const char *catResponse = translateToCatLanguage(translatedPhrase);
        
        // Print the response in Cat Language
        printf("Cat Translator: %s\n\n", catResponse);
    }

    return 0;
}