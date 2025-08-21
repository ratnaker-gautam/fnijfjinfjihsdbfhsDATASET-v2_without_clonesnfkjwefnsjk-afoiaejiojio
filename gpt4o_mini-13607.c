//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define CAT_WORDS 10

// Structure to hold Cat words and their translations
typedef struct {
    char cat_word[MAX_LENGTH];
    char english_word[MAX_LENGTH];
} CatTranslation;

// Function to initialize the translations
void initialize_translations(CatTranslation *translations) {
    strcpy(translations[0].cat_word, "meow");
    strcpy(translations[0].english_word, "hello");
    
    strcpy(translations[1].cat_word, "purr");
    strcpy(translations[1].english_word, "very good");

    strcpy(translations[2].cat_word, "hiss");
    strcpy(translations[2].english_word, "stay away");

    strcpy(translations[3].cat_word, "mew");
    strcpy(translations[3].english_word, "sorry");

    strcpy(translations[4].cat_word, "chirp");
    strcpy(translations[4].english_word, "over here");

    strcpy(translations[5].cat_word, "yowl");
    strcpy(translations[5].english_word, "help");

    strcpy(translations[6].cat_word, "growl");
    strcpy(translations[6].english_word, "back off");

    strcpy(translations[7].cat_word, "trill");
    strcpy(translations[7].english_word, "love you");

    strcpy(translations[8].cat_word, "puff");
    strcpy(translations[8].english_word, "playtime");

    strcpy(translations[9].cat_word, "snarl");
    strcpy(translations[9].english_word, "I'm angry");
}

// Function to translate a Cat word to English
const char* translate_to_english(const CatTranslation *translations, const char *cat_word) {
    for (int i = 0; i < CAT_WORDS; i++) {
        if (strcmp(translations[i].cat_word, cat_word) == 0) {
            return translations[i].english_word;
        }
    }
    return "Unknown sound";
}

// Function to display the translation table
void display_translation_table(CatTranslation *translations) {
    printf("Cat Language Translation Table:\n");
    printf("---------------------------------\n");
    printf("| Cat Word | English Translation |\n");
    printf("---------------------------------\n");
    for (int i = 0; i < CAT_WORDS; i++) {
        printf("| %-9s | %-18s |\n", translations[i].cat_word, translations[i].english_word);
    }
    printf("---------------------------------\n");
}

// Main function
int main() {
    CatTranslation translations[CAT_WORDS];
    char input[MAX_LENGTH];

    // Initialize the translations
    initialize_translations(translations);
    
    // Display the translation table
    display_translation_table(translations);

    // Start a loop to get translations from the user
    while (1) {
        printf("Enter a cat word to translate (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Get the translation
        const char* translation = translate_to_english(translations, input);
        printf("Cat Translation: %s\n", translation);
    }

    return 0;
}