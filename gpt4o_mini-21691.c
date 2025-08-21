//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: automated
#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

// Structure to hold English and Cat Language translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char catLanguage[MAX_WORD_LENGTH];
} Translation;

// Declare the translations array
Translation translations[MAX_TRANSLATIONS];

void initializeTranslations() {
    // Initialize some translations for demonstration
    strcpy(translations[0].english, "hello");
    strcpy(translations[0].catLanguage, "meow-meow");

    strcpy(translations[1].english, "food");
    strcpy(translations[1].catLanguage, "munch-munch");

    strcpy(translations[2].english, "play");
    strcpy(translations[2].catLanguage, "pounce-pounce");

    strcpy(translations[3].english, "sleep");
    strcpy(translations[3].catLanguage, "zzz");

    strcpy(translations[4].english, "love");
    strcpy(translations[4].catLanguage, "purr-purr");

    strcpy(translations[5].english, "no");
    strcpy(translations[5].catLanguage, "hiss");

    strcpy(translations[6].english, "yes");
    strcpy(translations[6].catLanguage, "purr");

    // Mark the end of translations
    for (int i = 7; i < MAX_TRANSLATIONS; i++) {
        translations[i].english[0] = '\0'; // Empty string to indicate end
    }
}

char* translateToCatLanguage(const char* word) {
    for (int i = 0; i < MAX_TRANSLATIONS; i++) {
        if (strcmp(translations[i].english, word) == 0) {
            return translations[i].catLanguage;
        }
    }
    return "[unknown]"; // Return "[unknown]" if not found
}

void printTranslation(const char* englishPhrase) {
    char temp[MAX_WORD_LENGTH];
    char* token = strtok(strcpy(temp, englishPhrase), " ");

    printf("Translating to Cat Language:\n");
    while (token != NULL) {
        printf("%s -> %s\n", token, translateToCatLanguage(token));
        token = strtok(NULL, " ");
    }
}

int main() {
    char englishPhrase[MAX_WORD_LENGTH];

    // Initialize translations
    initializeTranslations();
    
    printf("Enter a phrase in English (hit enter to exit):\n");
    while (1) {
        fgets(englishPhrase, sizeof(englishPhrase), stdin);
        englishPhrase[strcspn(englishPhrase, "\n")] = 0; // Remove newline character

        if (strlen(englishPhrase) == 0) {
            break; // Exit if no input
        }

        printTranslation(englishPhrase);
        printf("\nEnter another phrase (or hit enter to exit):\n");
    }

    printf("Exiting translator. Have a purr-fect day!\n");
    return 0;
}