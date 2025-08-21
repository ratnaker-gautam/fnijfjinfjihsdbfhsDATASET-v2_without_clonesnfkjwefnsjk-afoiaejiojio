//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_TRANSLATIONS 20
#define TRANSLATION_TABLE_SIZE 15

// A struct to hold the English and Cat Language translations
typedef struct {
    char *english;
    char *catLang;
} Translation;

// Function to initialize the translation table
void initTranslationTable(Translation translations[]) {
    translations[0] = (Translation){"hello", "meow"};
    translations[1] = (Translation){"friend", "pawsome"};
    translations[2] = (Translation){"food", "noms"};
    translations[3] = (Translation){"love", "purrs"};
    translations[4] = (Translation){"play", "chase"};
    translations[5] = (Translation){"sleep", "pillow fort"};
    translations[6] = (Translation){"home", "cat castle"};
    translations[7] = (Translation){"happy", "snuggle"};
    translations[8] = (Translation){"goodbye", "purr again"};
    translations[9] = (Translation){"water", "fish bath"};
    translations[10] = (Translation){"quiet", "sneaky"};
    translations[11] = (Translation){"light", "sunbeam"};
    translations[12] = (Translation){"warmth", "cozy lap"};
    translations[13] = (Translation){"scratch", "pet me"};
    translations[14] = (Translation){"dream", "catnap"};
}

// Function to translate a sentence from English to Cat Language
void translateToCatLanguage(char *input, Translation translations[], char *output) {
    char *word = strtok(input, " ");
    while (word != NULL) {
        int found = 0;

        // Check for each translation
        for (int i = 0; i < TRANSLATION_TABLE_SIZE; i++) {
            if (strcasecmp(word, translations[i].english) == 0) {
                strcat(output, translations[i].catLang);
                strcat(output, " ");
                found = 1;
                break;
            }
        }

        // If the word is not found, append it as is
        if (!found) {
            strcat(output, word);
            strcat(output, " ");
        }

        word = strtok(NULL, " ");
    }
}

// The main function to drive the program
int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT];
    Translation translations[TRANSLATION_TABLE_SIZE];

    // Initialize the translation table
    initTranslationTable(translations);

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type your English phrases and press Enter. Type 'exit' to leave.\n");
    
    // Input loop
    while (1) {
        printf("\nEnter an English phrase: ");
        fgets(input, MAX_INPUT, stdin);

        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Check if user wants to exit
        if (strcasecmp(input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator. Purrs to you! 🐾\n");
            break;
        }

        // Reset output buffer
        output[0] = '\0';

        // Translate to Cat Language
        translateToCatLanguage(input, translations, output);

        // Display the translated output
        printf("Cat Language Translation: %s\n", output);
    }

    return 0;
}