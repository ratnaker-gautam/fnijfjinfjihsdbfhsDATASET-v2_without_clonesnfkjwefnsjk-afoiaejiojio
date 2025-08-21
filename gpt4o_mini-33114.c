//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum lengths
#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 256

// Structure to hold English to Alien translations
typedef struct {
    char *english;
    char *alien;
} Translation;

// Function to set up translations
void setupTranslations(Translation *translations, int *size) {
    translations[0].english = "hello";
    translations[0].alien = "glorp";
    
    translations[1].english = "friend";
    translations[1].alien = "zaboo";
    
    translations[2].english = "alien";
    translations[2].alien = "grivok";
    
    translations[3].english = "ship";
    translations[3].alien = "freen";
    
    translations[4].english = "planet";
    translations[4].alien = "krax";
    
    *size = 5; // Total translations
}

// Function to translate a single word
char* translateWord(char *word, Translation *translations, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, translations[i].english) == 0) {
            return translations[i].alien;
        }
    }
    return word; // Return the word as is if no translation is found
}

// Function to translate a sentence
void translateSentence(char *sentence, Translation *translations, int size) {
    char *token = strtok(sentence, " ");
    char translated[MAX_LINE_LENGTH] = "";
    
    while (token != NULL) {
        strcat(translated, translateWord(token, translations, size));
        strcat(translated, " "); // Add space after each word
        token = strtok(NULL, " ");
    }
    
    printf("Translated to Alien Language: %s\n", translated);
}

int main() {
    Translation translations[10];
    int size = 0;

    // Set up translations
    setupTranslations(translations, &size);

    char input[MAX_LINE_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type an English phrase to translate or 'exit' to quit:\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from the end
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Farewell!\n");
            break;
        }
        
        translateSentence(input, translations, size);
    }

    return 0;
}