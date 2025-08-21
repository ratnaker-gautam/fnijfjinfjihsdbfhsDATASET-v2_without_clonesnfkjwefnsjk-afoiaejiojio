//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define DICTIONARY_SIZE 10

// Structure to hold Cat language translations
typedef struct {
    char* english;
    char* catLanguage;
} Translation;

Translation dictionary[DICTIONARY_SIZE];
int dictionaryIndex = 0;

// Function to add a translation to the dictionary
void addTranslation(const char* english, const char* catLanguage) {
    if (dictionaryIndex < DICTIONARY_SIZE) {
        dictionary[dictionaryIndex].english = strdup(english);
        dictionary[dictionaryIndex].catLanguage = strdup(catLanguage);
        dictionaryIndex++;
    } else {
        printf("Dictionary full! Cannot add more translations.\n");
    }
}

// Function to initialize the translation database
void initializeDictionary() {
    addTranslation("hello", "meow");
    addTranslation("goodbye", "mew");
    addTranslation("friend", "purr");
    addTranslation("food", "nom");
    addTranslation("play", "paw");
    addTranslation("sleep", "zzz");
    addTranslation("cat", "feline");
    addTranslation("mouse", "squeak");
    addTranslation("yes", "purrfect");
    addTranslation("no", "hisss");
}

// Function to translate from English to Cat Language
const char* translateToCat(const char* english) {
    for (int i = 0; i < dictionaryIndex; i++) {
        if (strcmp(dictionary[i].english, english) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    return "unknown sound";
}

// Function to clean up the dictionary
void freeDictionary() {
    for (int i = 0; i < dictionaryIndex; i++) {
        free(dictionary[i].english);
        free(dictionary[i].catLanguage);
    }
}

// Main function
int main() {
    initializeDictionary();

    char input[MAX_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a word or phrase in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Meow later!\n");
            break;
        }

        const char* catTranslation = translateToCat(input);
        printf("In Cat Language: %s\n", catTranslation);
    }

    freeDictionary();
    return 0;
}