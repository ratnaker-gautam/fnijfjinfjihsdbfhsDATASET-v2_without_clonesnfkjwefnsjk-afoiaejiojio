//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_TRANSLATIONS 10

// Structure to hold word translations
typedef struct {
    char *english;
    char *alien;
} Translation;

// Function to initialize translations
void initializeTranslations(Translation translations[]) {
    translations[0].english = "hello";
    translations[0].alien = "glorp";

    translations[1].english = "world";
    translations[1].alien = "blarg";

    translations[2].english = "how";
    translations[2].alien = "zibble";

    translations[3].english = "are";
    translations[3].alien = "krang";

    translations[4].english = "you";
    translations[4].alien = "floop";

    translations[5].english = "goodbye";
    translations[5].alien = "frorp";

    translations[6].english = "friend";
    translations[6].alien = "snik";

    translations[7].english = "yes";
    translations[7].alien = "yip";

    translations[8].english = "no";
    translations[8].alien = "nop";

    translations[9].english = "please";
    translations[9].alien = "glibber";
}

// Function to translate an input sentence
void translateSentence(const char *sentence, Translation translations[], int numTranslations) {
    char word[MAX_WORD_LENGTH];
    char *token = strtok(sentence, " ");
    
    while (token != NULL) {
        int translated = 0;

        for (int i = 0; i < numTranslations; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].alien);
                translated = 1;
                break;
            }
        }

        if (!translated) {
            printf("%s ", token); // Print the word as is if no translation is found
        }

        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function
int main() {
    Translation translations[MAX_TRANSLATIONS];
    initializeTranslations(translations);

    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type a sentence in English and press Enter (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove trailing newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        translateSentence(input, translations, MAX_TRANSLATIONS);
    }

    printf("Thank you for using the Alien Language Translator!\n");
    return 0;
}