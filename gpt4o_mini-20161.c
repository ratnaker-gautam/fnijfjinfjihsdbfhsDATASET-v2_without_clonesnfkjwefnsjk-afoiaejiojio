//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 30
#define MAX_TRANSLATION_LENGTH 100
#define DICTIONARY_SIZE 10

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_TRANSLATION_LENGTH];
} Translation;

void initializeDictionary(Translation dictionary[]) {
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "zaxor");

    strcpy(dictionary[1].english, "goodbye");
    strcpy(dictionary[1].alien, "fremnix");

    strcpy(dictionary[2].english, "please");
    strcpy(dictionary[2].alien, "klyptar");

    strcpy(dictionary[3].english, "thank you");
    strcpy(dictionary[3].alien, "xiktrox");

    strcpy(dictionary[4].english, "yes");
    strcpy(dictionary[4].alien, "quorga");

    strcpy(dictionary[5].english, "no");
    strcpy(dictionary[5].alien, "vortax");

    strcpy(dictionary[6].english, "friend");
    strcpy(dictionary[6].alien, "grolnax");

    strcpy(dictionary[7].english, "food");
    strcpy(dictionary[7].alien, "zharg");

    strcpy(dictionary[8].english, "water");
    strcpy(dictionary[8].alien, "plort");

    strcpy(dictionary[9].english, "love");
    strcpy(dictionary[9].alien, "skylor");
}

void translateToAlien(const char* word, Translation dictionary[]) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            printf("The alien translation of '%s' is '%s'.\n", word, dictionary[i].alien);
            return;
        }
    }
    printf("Sorry, the word '%s' is not in the alien dictionary.\n", word);
}

void displayWelcomeMessage() {
    printf("=========================================\n");
    printf("       Welcome to the Alien Translator!\n");
    printf("=========================================\n");
    printf("Enter words in English to translate them into alien lingo!\n");
    printf("Type 'exit' to leave the translator. Let's get our intergalactic groove on!\n");
    printf("=========================================\n");
}

int main() {
    Translation dictionary[DICTIONARY_SIZE];
    char inputWord[MAX_WORD_LENGTH];

    initializeDictionary(dictionary);
    displayWelcomeMessage();

    while (1) {
        printf("Translate your word here: ");
        scanf("%s", inputWord);
        
        if (strcmp(inputWord, "exit") == 0) {
            printf("Thanks for using the Alien Translator! May your journeys be stellar!\n");
            break;
        }

        translateToAlien(inputWord, dictionary);
    }

    return 0;
}