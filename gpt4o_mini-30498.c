//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PHRASE_LENGTH 256
#define MAX_TRANSLATIONS 20

// Structure to hold basic translations
struct Translation {
    char *english;
    char *catLanguage;
};

// Function prototypes
void initTranslations(struct Translation translations[]);
void translatePhrase(const char *phrase, struct Translation translations[], int numTrans);

int main() {
    struct Translation translations[MAX_TRANSLATIONS];
    char inputPhrase[MAX_PHRASE_LENGTH];

    // Initialize translations
    initTranslations(translations);

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a phrase (type 'exit' to quit):\n");

    while(1) {
        printf("> ");
        fgets(inputPhrase, MAX_PHRASE_LENGTH, stdin);

        // Remove newline character
        inputPhrase[strcspn(inputPhrase, "\n")] = 0;

        // Exit condition
        if (strcmp(inputPhrase, "exit") == 0) {
            break;
        }

        // Translate the phrase
        translatePhrase(inputPhrase, translations, MAX_TRANSLATIONS);
    }

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}

// Initializes the translation table
void initTranslations(struct Translation translations[]) {
    translations[0].english = "hello";
    translations[0].catLanguage = "meow";

    translations[1].english = "friend";
    translations[1].catLanguage = "purr";

    translations[2].english = "food";
    translations[2].catLanguage = "munch";

    translations[3].english = "play";
    translations[3].catLanguage = "chase";

    translations[4].english = "love";
    translations[4].catLanguage = "nuzzle";

    translations[5].english = "home";
    translations[5].catLanguage = "paws";

    // More words can be added here
    translations[6].english = "sleep";
    translations[6].catLanguage = "snooze";

    translations[7].english = "cat";
    translations[7].catLanguage = "meowster";

    translations[8].english = "happy";
    translations[8].catLanguage = "purrrfect";

    translations[9].english = "angry";
    translations[9].catLanguage = "hiss";

    // Mark the end of translations
    translations[10].english = NULL;
    translations[10].catLanguage = NULL;
}

// Translates the given phrase using the translation table
void translatePhrase(const char *phrase, struct Translation translations[], int numTrans) {
    char *token;
    char phraseCopy[MAX_PHRASE_LENGTH];
    
    // Create a copy of the phrase to tokenize
    strncpy(phraseCopy, phrase, MAX_PHRASE_LENGTH);
    
    token = strtok(phraseCopy, " ");
    if (token == NULL) {
        printf("No words to translate.\n");
        return;
    }

    printf("Translation: ");
    int found = 0;

    // Tokenize and translate each word
    while(token != NULL) {
        found = 0;

        for (int i = 0; i < numTrans && translations[i].english != NULL; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].catLanguage);
                found = 1;
                break;
            }
        }

        // If no translation found, print the original word
        if (!found) {
            printf("%s ", token);
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
}