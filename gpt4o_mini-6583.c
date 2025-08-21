//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 32
#define MAX_TRANSLATIONS 100

typedef struct {
    char *english;
    char *cat;
} Translation;

Translation translations[MAX_TRANSLATIONS];
int translation_count = 0;

void load_translations() {
    translations[0].english = "hello";
    translations[0].cat = "meow-meow";
    
    translations[1].english = "food";
    translations[1].cat = "noms";
    
    translations[2].english = "friend";
    translations[2].cat = "feline buddy";
    
    translations[3].english = "play";
    translations[3].cat = "paw-ty";
    
    translations[4].english = "sleep";
    translations[4].cat = "catnap time";
    
    translation_count = 5;
}

char* translate_word(const char *word) {
    for (int i = 0; i < translation_count; ++i) {
        if (strcasecmp(translations[i].english, word) == 0) {
            return translations[i].cat;
        }
    }
    return word; // return the original word if no translation is found
}

void translate_sentence(const char *sentence, char *translated) {
    char *token;
    char sentence_copy[MAX_LINE_LENGTH];
    strcpy(sentence_copy, sentence);
    
    token = strtok(sentence_copy, " ");
    translated[0] = '\0'; // Initialize translated string
    
    while (token != NULL) {
        char *translated_word = translate_word(token);
        strcat(translated, translated_word);
        strcat(translated, " "); // Add space between words
        token = strtok(NULL, " ");
    }
    
    if (translated[0] != '\0') { // Remove last space
        translated[strlen(translated) - 1] = '\0';
    }
}

int main() {
    char input_sentence[MAX_LINE_LENGTH];
    char translated_sentence[MAX_LINE_LENGTH];

    load_translations();

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input_sentence, sizeof(input_sentence), stdin);
        
        // Remove newline character
        input_sentence[strcspn(input_sentence, "\n")] = '\0';

        if (strcmp(input_sentence, "exit") == 0) {
            break;
        }

        translate_sentence(input_sentence, translated_sentence);
        printf("Translated: %s\n", translated_sentence);
    }

    printf("Goodbye! May your days be filled with purrs!\n");
    return 0;
}