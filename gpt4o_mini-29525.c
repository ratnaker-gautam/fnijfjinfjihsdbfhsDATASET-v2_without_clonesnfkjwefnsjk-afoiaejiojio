//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

typedef struct {
    char* english;
    char* alien;
} Translation;

Translation translator[MAX_TRANSLATIONS];
int translation_count = 0;

// Helper function to convert strings in a specific format
void toAlienFormat(char* str) {
    for (int i = 0; str[i] != '\0'; ++i) {
        if (isalpha(str[i])) {
            // Simple transformation: replace vowels with specific alien characters
            switch (tolower(str[i])) {
                case 'a': str[i] = '@'; break;
                case 'e': str[i] = '3'; break;
                case 'i': str[i] = '!'; break;
                case 'o': str[i] = '0'; break;
                case 'u': str[i] = '#'; break;
                default: break;
            }
        }
    }
}

// Function to add a translation
void addTranslation(char* english, char* alien) {
    if (translation_count < MAX_TRANSLATIONS) {
        translator[translation_count].english = strdup(english);
        translator[translation_count].alien = strdup(alien);
        translation_count++;
    } else {
        printf("Translation limit reached!\n");
    }
}

// Function to find and print the translation
void findTranslation(char* english) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(translator[i].english, english) == 0) {
            printf("Alien Translation of '%s' is: '%s'\n", english, translator[i].alien);
            return;
        }
    }
    printf("Translation for '%s' not found.\n", english);
}

// Function to display all translations
void displayTranslations() {
    printf("\n--- Translation List ---\n");
    for (int i = 0; i < translation_count; i++) {
        printf("English: '%s' => Alien: '%s'\n", translator[i].english, translator[i].alien);
    }
    printf("-------------------------\n");
}

// Function to clean up memory
void cleanup() {
    for (int i = 0; i < translation_count; i++) {
        free(translator[i].english);
        free(translator[i].alien);
    }
}

// Main function to drive the translator
int main() {
    char input[MAX_WORD_LENGTH];
    char alienTranslation[MAX_WORD_LENGTH];
    
    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter words to translate to alien language (type 'exit' to quit):\n");

    // Sample translations
    addTranslation("hello", "h3ll0");
    addTranslation("world", "w0rld");
    addTranslation("alien", "4l!3n");
    addTranslation("language", "l@ngu@g3");

    while (1) {
        printf("\nEnter an English word: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        
        // Remove newline character from input
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Make the translation
        strcpy(alienTranslation, input);
        toAlienFormat(alienTranslation);
        findTranslation(input);
        printf("Your Alien Version: %s\n", alienTranslation);
    }
    
    displayTranslations();
    cleanup();
    
    return 0;
}