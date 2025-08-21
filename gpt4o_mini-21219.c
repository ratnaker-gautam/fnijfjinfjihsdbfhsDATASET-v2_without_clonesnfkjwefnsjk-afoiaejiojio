//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 256
#define TRANSLATIONS 5

typedef struct {
    char english[MAX_LEN];
    char alien[MAX_LEN];
} Translation;

// Function prototypes
void initializeTranslations(Translation *translations);
const char *translateToAlien(const Translation *translations, const char *input);
void displayInstructions();
void handleUserInput(Translation *translations);

int main() {
    Translation translations[TRANSLATIONS];
    initializeTranslations(translations);
    handleUserInput(translations);
    return 0;
}

// Initialize the English to Alien translations
void initializeTranslations(Translation *translations) {
    strcpy(translations[0].english, "Help me!");
    strcpy(translations[0].alien, "Zug'ku!");
    
    strcpy(translations[1].english, "Where are you?");
    strcpy(translations[1].alien, "K'raal mete?");
    
    strcpy(translations[2].english, "Friend");
    strcpy(translations[2].alien, "Bork'an");
    
    strcpy(translations[3].english, "Danger!");
    strcpy(translations[3].alien, "Shoor'tek!");
    
    strcpy(translations[4].english, "Food");
    strcpy(translations[4].alien, "N'ak'tum!");
}

// Find the matching alien translation for the given English phrase
const char *translateToAlien(const Translation *translations, const char *input) {
    for (int i = 0; i < TRANSLATIONS; i++) {
        if (strcasecmp(translations[i].english, input) == 0) {
            return translations[i].alien;
        }
    }
    return "Unknown language"; // Return this if the translation is not found
}

// Display instructions to the user
void displayInstructions() {
    printf("Post-Apocalyptic Alien Language Translator\n");
    printf("********************************************\n");
    printf("Enter a phrase in English, and I will translate it to Alien.\n");
    printf("Available phrases:\n");
    printf("- Help me!\n");
    printf("- Where are you?\n");
    printf("- Friend\n");
    printf("- Danger!\n");
    printf("- Food\n");
    printf("Type 'exit' to quit.\n");
}

// Handle user input and translate phrases
void handleUserInput(Translation *translations) {
    char userInput[MAX_LEN];
    
    displayInstructions();
    
    while (1) {
        printf("You: ");
        fgets(userInput, sizeof(userInput), stdin);
        
        // Remove newline character from the input
        userInput[strcspn(userInput, "\n")] = 0;

        if (strcasecmp(userInput, "exit") == 0) {
            printf("Exiting the translator. May your journeys be safe!\n");
            break;
        }

        const char *alienTranslation = translateToAlien(translations, userInput);
        printf("Alien: %s\n", alienTranslation);
    }
}