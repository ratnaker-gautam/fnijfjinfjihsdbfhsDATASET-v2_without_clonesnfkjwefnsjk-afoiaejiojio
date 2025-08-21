//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256
#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation translations[MAX_TRANSLATIONS];
int translationCount = 0;

// Function prototypes
void paranoid_initiateTranslations();
void paranoid_addTranslation(const char* english, const char* alien);
void paranoid_translate(const char* input);
void paranoid_lowerCase(char* str);
int paranoid_getTranslationIndex(const char* word);

int main() {
    paranoid_initiateTranslations();

    char input[BUFFER_SIZE];

    printf("Welcome to the Alien Language Translator! Trust no one.\n");
    
    while (1) {
        printf("Enter a phrase to translate (or type 'exit' to quit): ");
        fgets(input, BUFFER_SIZE, stdin);
        paranoid_lowerCase(input);

        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        paranoid_translate(input);
    }

    printf("Translation session ended. Stay vigilant!\n");
    return 0;
}

void paranoid_initiateTranslations() {
    // Initiating translations directly - they could be listening!
    paranoid_addTranslation("hello", "xikz");
    paranoid_addTranslation("friend", "kvoq");
    paranoid_addTranslation("goodbye", "yznf");
    paranoid_addTranslation("yes", "khva");
    paranoid_addTranslation("no", "braz");
    // ... More translations could follow
    
    // Simulate paranoid thinking
    printf("Translations initialized... Do they know our plan?\n");
}

void paranoid_addTranslation(const char* english, const char* alien) {
    if (translationCount < MAX_TRANSLATIONS) {
        strcpy(translations[translationCount].english, english);
        strcpy(translations[translationCount].alien, alien);
        translationCount++;
        printf("Translation added: '%s' to '%s'. But should we trust it?\n", english, alien);
    } else {
        printf("Translation limit reached - they must be monitoring us!\n");
    }
}

void paranoid_translate(const char* input) {
    char* token;
    char* input_copy = strdup(input); // Make a copy to tokenize it
    token = strtok(input_copy, " ");

    // We will gather translated words here
    char output[BUFFER_SIZE] = "";

    while (token != NULL) {
        int alienIndex = paranoid_getTranslationIndex(token);

        if (alienIndex != -1) {
            strcat(output, translations[alienIndex].alien);
        } else {
            strcat(output, token); // If not found, keep the original
        }
        strcat(output, " "); // add space between words
        token = strtok(NULL, " ");
    }

    printf("Translation: '%s'\n", output);
    free(input_copy);
}

void paranoid_lowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int paranoid_getTranslationIndex(const char* word) {
    for (int i = 0; i < translationCount; i++) {
        if (strcmp(translations[i].english, word) == 0) {
            return i; // Found the translation
        }
    }
    printf("Warning: No translation found for '%s'. Are they erasing our language history?\n", word);
    return -1; // Not found
}