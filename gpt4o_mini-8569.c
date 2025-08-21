//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 100

typedef struct {
    char *english;
    char *catLanguage;
} Translation;

Translation dictionary[DICTIONARY_SIZE];
int dictCount = 0;

void addTranslation(const char *english, const char *catLanguage) {
    if (dictCount < DICTIONARY_SIZE) {
        dictionary[dictCount].english = strdup(english);
        dictionary[dictCount].catLanguage = strdup(catLanguage);
        dictCount++;
    } else {
        printf("Dictionary is full!\n");
    }
}

char* translateToCatLanguage(const char *input) {
    for (int i = 0; i < dictCount; i++) {
        if (strcmp(input, dictionary[i].english) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    return "Meow?"; // Default response if not found
}

void freeDictionary() {
    for (int i = 0; i < dictCount; i++) {
        free(dictionary[i].english);
        free(dictionary[i].catLanguage);
    }
}

void loadTranslations() {
    addTranslation("Hello", "Meow Meow");
    addTranslation("Goodbye", "Purr Purr");
    addTranslation("Thank you", "Mew Mew");
    addTranslation("Yes", "Nyaa");
    addTranslation("No", "Hiss Hiss");
    addTranslation("Please", "Paw Paw");
    addTranslation("Help", "Yowl Yowl");
    addTranslation("Food", "Chomp Chomp");
    addTranslation("Water", "Splash Splash");
    addTranslation("Play", "Pounce Pounce");
    // You can add more translations as needed
}

int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Cat Language Translator! \n");
    loadTranslations();

    while (1) {
        printf("Enter a sentence in English (or type 'exit' to quit): ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *token = strtok(input, " ");
        printf("Cat Language Translation: ");
        while (token != NULL) {
            char *translation = translateToCatLanguage(token);
            printf("%s ", translation);
            token = strtok(NULL, " ");
        }
        printf("\n");
    }

    freeDictionary();
    return 0;
}