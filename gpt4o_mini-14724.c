//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_TRANSLATIONS 100

typedef struct {
    char alienWord[MAX_WORD_LEN];
    char humanWord[MAX_WORD_LEN];
} Translation;

Translation translations[MAX_TRANSLATIONS];
int translationCount = 0;

void addTranslation(const char* alien, const char* human) {
    if (translationCount < MAX_TRANSLATIONS) {
        strcpy(translations[translationCount].alienWord, alien);
        strcpy(translations[translationCount].humanWord, human);
        translationCount++;
    } else {
        printf("Translation storage is full!\n");
    }
}

void loadTranslations(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open translation file: %s\n", filename);
        return;
    }
    
    char line[2 * MAX_WORD_LEN];
    while (fgets(line, sizeof(line), file)) {
        char* alien = strtok(line, ",");
        char* human = strtok(NULL, ",");
        if (human != NULL) {
            // Remove newline character from human word
            human[strcspn(human, "\n")] = 0; 
            addTranslation(alien, human);
        }
    }
    
    fclose(file);
}

const char* translate(const char* alien) {
    for (int i = 0; i < translationCount; i++) {
        if (strcmp(translations[i].alienWord, alien) == 0) {
            return translations[i].humanWord;
        }
    }
    
    return NULL; // No translation found
}

void displayTranslations() {
    printf("\nTranslations:\n");
    for (int i = 0; i < translationCount; i++) {
        printf("Alien: %s -> Human: %s\n", translations[i].alienWord, translations[i].humanWord);
    }
}

int main() {
    printf("Welcome to the C Alien Language Translator!\n");
    
    loadTranslations("alien_translations.txt");
    
    displayTranslations();

    char input[MAX_WORD_LEN];
    printf("\nEnter an alien word to translate (or 'exit' to quit): ");
    while (fgets(input, sizeof(input), stdin)) {
        // Remove newline character
        input[strcspn(input, "\n")] = 0; 
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        const char* translation = translate(input);
        if (translation != NULL) {
            printf("Translation: %s\n", translation);
        } else {
            printf("No translation found for '%s'.\n", input);
        }
        
        printf("\nEnter another alien word (or 'exit' to quit): ");
    }

    printf("Thank you for using the C Alien Language Translator!\n");
    return 0;
}