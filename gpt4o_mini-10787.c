//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_TRANSLATIONS 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int translation_count = 0;

void add_translation(const char *english_word, const char *alien_word) {
    if (translation_count < MAX_TRANSLATIONS) {
        strcpy(dictionary[translation_count].english, english_word);
        strcpy(dictionary[translation_count].alien, alien_word);
        translation_count++;
    }
}

const char* translate_to_alien(const char *english_word) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(dictionary[i].english, english_word) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // Not found
}

void load_dictionary() {
    add_translation("hello", "zork");
    add_translation("world", "blip");
    add_translation("alien", "vort");
    add_translation("language", "gloop");
    add_translation("translate", "flop");
    add_translation("computer", "qux");
    add_translation("program", "zoop");
    add_translation("data", "frib");
    add_translation("science", "glorp");
    add_translation("universe", "woosh");
}

void print_translations() {
    printf("Dictionary Translations:\n");
    for (int i = 0; i < translation_count; i++) {
        printf("English: %s -> Alien: %s\n", dictionary[i].english, dictionary[i].alien);
    }
}

void run_translator() {
    char input[MAX_WORD_LENGTH];
    printf("Enter a word in English to translate to Alien (or 'exit' to quit):\n");
    while (1) {
        printf("> ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        const char *alien_word = translate_to_alien(input);
        if (alien_word) {
            printf("Translation: %s\n", alien_word);
        } else {
            printf("No translation found for '%s'.\n", input);
        }
    }
}

int main() {
    printf("Welcome to the Alien Language Translator!\n");
    load_dictionary();
    print_translations();
    run_translator();
    printf("Exiting translator. Farewell!\n");
    return 0;
}