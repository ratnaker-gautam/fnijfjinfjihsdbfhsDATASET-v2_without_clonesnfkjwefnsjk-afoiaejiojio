//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

// The romantic translation structure
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

// A list of romantic translations
Translation translations[MAX_TRANSLATIONS];
int translation_count = 0;

// Function to add a translation
void add_translation(const char* english, const char* alien) {
    if (translation_count < MAX_TRANSLATIONS) {
        strncpy(translations[translation_count].english, english, MAX_WORD_LENGTH);
        strncpy(translations[translation_count].alien, alien, MAX_WORD_LENGTH);
        translation_count++;
    } else {
        printf("Translation list is full.\n");
    }
}

// Function to find an alien translation for a given English word
const char* find_alien_translation(const char* english) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(translations[i].english, english) == 0) {
            return translations[i].alien;
        }
    }
    return NULL;
}

// Initialization of translations
void initialize_translations() {
    add_translation("love", "amore");
    add_translation("kiss", "baci");
    add_translation("dream", "sogno");
    add_translation("heart", "cuore");
    add_translation("passion", "passione");
    add_translation("whisper", "sussurro");
    add_translation("forever", "per sempre");
    add_translation("romance", "romanza");
    add_translation("beloved", "amato");
    add_translation("charm", "incanto");
}

// Function to print the greeting message
void print_greeting() {
    printf("Welcome to the Romantic C Alien Language Translator!\n");
    printf("Here, we bridge the realms of love and language.\n");
    printf("Translate your sweet musings into the soft caress of the alien tongue.\n");
}

// Function to run the translator
void run_translator() {
    char input[MAX_WORD_LENGTH];
    
    printf("Please enter a romantic English word to translate (or 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Romantic C Alien Language Translator. Farewell!\n");
            break;
        }

        const char* translation = find_alien_translation(input);

        if (translation) {
            printf("The alien translation for '%s' is '%s'.\n", input, translation);
        } else {
            printf("Alas! There is no translation for '%s'. Perhaps it is too unique for our alien hearts.\n", input);
        }
    }
}

int main() {
    initialize_translations();
    print_greeting();
    run_translator();
    return 0;
}