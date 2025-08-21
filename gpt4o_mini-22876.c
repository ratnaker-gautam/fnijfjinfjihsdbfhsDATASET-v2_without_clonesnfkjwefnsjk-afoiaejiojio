//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PHRASE_LENGTH 100
#define MAX_TRANSLATIONS 10

// Function prototypes
void displayInstructions();
void translatePhrase(char *phrase);
const char* getCatTranslation(const char *englishPhrase);
void toLowerCase(char *str);

int main() {
    char userPhrase[MAX_PHRASE_LENGTH];

    // Display instructions
    displayInstructions();

    // Main loop to get user input
    while (1) {
        printf("\nEnter a phrase to translate (or type 'exit' to quit): ");
        fgets(userPhrase, sizeof(userPhrase), stdin);
        
        // Remove newline character from input
        userPhrase[strcspn(userPhrase, "\n")] = 0;

        // Exit condition
        if (strcmp(userPhrase, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Goodbye!\n");
            break;
        }

        // Translate the given phrase
        translatePhrase(userPhrase);
    }

    return 0;
}

// Function to display instructions for users
void displayInstructions() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Translate the following phrases into 'Cat Language':\n");
    printf("Usage:\n");
    printf("- Type a phrase that you would like to translate.\n");
    printf("- Type 'exit' to quit the program.\n");
}

// Function to translate a given phrase into Cat Language
void translatePhrase(char *phrase) {
    const char *translation = getCatTranslation(phrase);
    printf("Cat Language Translation: %s\n", translation);
}

// Function to look up translations for known phrases
const char* getCatTranslation(const char *englishPhrase) {
    // Sample translations (could be expanded)
    if (strcmp(englishPhrase, "hello") == 0) {
        return "meow meow!";
    } else if (strcmp(englishPhrase, "goodbye") == 0) {
        return "purr purr!";
    } else if (strcmp(englishPhrase, "thank you") == 0) {
        return "paws and whiskers!";
    } else if (strcmp(englishPhrase, "how are you") == 0) {
        return "purr, purr, purr!";
    } else if (strcmp(englishPhrase, "I love you") == 0) {
        return "furry love!";
    } else if (strcmp(englishPhrase, "play") == 0) {
        return "chasing shadows!";
    } else if (strcmp(englishPhrase, "food") == 0) {
        return "nom nom!";
    } else {
        return "unknown meow speaking!";
    }
}

// Function to convert a string to lowercase (for consistency)
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}