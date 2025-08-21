//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PHRASES 10
#define MAX_PHRASE_LENGTH 100

// Structure to hold phrases
typedef struct {
    char *english;
    char *catLanguage;
} Phrase;

// Function prototypes
void initializePhrases(Phrase phrases[MAX_PHRASES]);
void translateToCatLanguage(const Phrase phrases[MAX_PHRASES], const char *input);
void displayPhrases(const Phrase phrases[MAX_PHRASES]);

int main() {
    Phrase phrases[MAX_PHRASES];
    char input[MAX_PHRASE_LENGTH];

    // Initialize the English to Cat Language phrases
    initializePhrases(phrases);
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter phrases in English (input 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_PHRASE_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Meow meow!\n");
            break;
        }

        // Translate the input to Cat Language
        translateToCatLanguage(phrases, input);
    }

    return 0;
}

// Function to initialize the phrases
void initializePhrases(Phrase phrases[MAX_PHRASES]) {
    phrases[0].english = "Hello";
    phrases[0].catLanguage = "Nyaa";

    phrases[1].english = "Goodbye";
    phrases[1].catLanguage = "Purr purr";

    phrases[2].english = "How are you?";
    phrases[2].catLanguage = "Meow meow?";

    phrases[3].english = "I love you";
    phrases[3].catLanguage = "Paw paw!";

    phrases[4].english = "What are you doing?";
    phrases[4].catLanguage = "Nyaa nyaa?";

    phrases[5].english = "I am hungry";
    phrases[5].catLanguage = "Purr purr, meow!";

    phrases[6].english = "Let's play";
    phrases[6].catLanguage = "Nyaa playtime!";

    phrases[7].english = "It's time to sleep";
    phrases[7].catLanguage = "Zzzz... meow!";

    phrases[8].english = "What is your name?";
    phrases[8].catLanguage = "Nyaa name?";
    
    phrases[9].english = "Thank you";
    phrases[9].catLanguage = "Meow meow, thanks!";
}

// Function to translate an input phrase into Cat Language
void translateToCatLanguage(const Phrase phrases[MAX_PHRASES], const char *input) {
    int found = 0;

    for (int i = 0; i < MAX_PHRASES; i++) {
        if (strcmp(input, phrases[i].english) == 0) {
            printf("Cat Language: %s\n", phrases[i].catLanguage);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Sorry, I don't speak that language! Try another phrase.\n");
    }
}

// Function to display all phrases (can be useful for debugging)
void displayPhrases(const Phrase phrases[MAX_PHRASES]) {
    printf("Available Phrases:\n");
    for (int i = 0; i < MAX_PHRASES; i++) {
        printf("%s -> %s\n", phrases[i].english, phrases[i].catLanguage);
    }
}