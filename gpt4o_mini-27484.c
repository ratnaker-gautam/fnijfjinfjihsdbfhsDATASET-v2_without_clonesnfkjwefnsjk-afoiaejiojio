//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_TRANSLATIONS 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int translation_count = 0;

void add_translation(const char* english, const char* alien) {
    if (translation_count < MAX_TRANSLATIONS) {
        strncpy(dictionary[translation_count].english, english, MAX_WORD_LENGTH);
        strncpy(dictionary[translation_count].alien, alien, MAX_WORD_LENGTH);
        translation_count++;
    } else {
        printf("The dictionary is full! Cannot add more translations.\n");
    }
}

void load_translations() {
    // Preloaded translations
    add_translation("hello", "zify");
    add_translation("peace", "glorw");
    add_translation("friend", "nuvar");
    add_translation("love", "trilax");
    add_translation("light", "floran");
    add_translation("water", "quorla");
    add_translation("earth", "gerth");
    add_translation("speak", "wandar");
    add_translation("family", "klyra");
    add_translation("joy", "vialo");
}

const char* translate_to_alien(const char* english) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(dictionary[i].english, english) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // Not found
}

void print_instructions() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("Type an English word to translate it into the Alien language.\n");
    printf("Type 'exit' to leave the translator.\n");
}

int main() {
    char input[MAX_WORD_LENGTH];
    const char* translation;

    load_translations();
    print_instructions();

    while (1) {
        printf("\nEnter an English word: ");
        scanf("%s", input);

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the translator. Peace be with you!\n");
            break;
        }
        
        translation = translate_to_alien(input);
        
        if (translation) {
            printf("The Alien translation of '%s' is: '%s'\n", input, translation);
        } else {
            printf("Sorry, the word '%s' is not in the dictionary.\n", input);
        }
    }

    return 0;
}