//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_WORDS];
int numTranslations = 0;

void addTranslation(const char *english, const char *alien) {
    if (numTranslations < MAX_WORDS) {
        strncpy(dictionary[numTranslations].english, english, MAX_WORD_LENGTH);
        strncpy(dictionary[numTranslations].alien, alien, MAX_WORD_LENGTH);
        numTranslations++;
    } else {
        printf("Translation dictionary is full!\n");
    }
}

char* translateToAlien(const char *english) {
    for (int i = 0; i < numTranslations; i++) {
        if (strcasecmp(dictionary[i].english, english) == 0) {
            return dictionary[i].alien;
        }
    }
    return "???"; // Untranslated word
}

void initializeTranslations() {
    addTranslation("hello", "zorg");
    addTranslation("world", "glab");
    addTranslation("friend", "xenon");
    addTranslation("computer", "nork");
    addTranslation("language", "viboran");
    addTranslation("alien", "quorax");
    addTranslation("translate", "blorp");
    addTranslation("program", "skrit");
    addTranslation("data", "drax");
    addTranslation("input", "freg");
}

void printTranslations() {
    printf("Current translations:\n");
    for (int i = 0; i < numTranslations; i++) {
        printf("English: %s -> Alien: %s\n", dictionary[i].english, dictionary[i].alien);
    }
}

int main() {
    initializeTranslations();

    char input[MAX_WORD_LENGTH];
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a word in English (or 'exit' to quit):\n");

    while (1) {
        printf("> ");
        scanf("%s", input);

        if (strcasecmp(input, "exit") == 0) {
            break;
        }

        char *translated = translateToAlien(input);
        printf("Alien Translation: %s\n", translated);
    }

    printTranslations();
    
    return 0;
}