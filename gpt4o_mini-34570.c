//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define ALIEN_DICTIONARY_SIZE 10

// Structure to hold the translation pairs
typedef struct {
    char *english;
    char *alien;
} Translation;

// Function to initialize the translation dictionary
void initializeDictionary(Translation *dictionary) {
    dictionary[0].english = "hello";
    dictionary[0].alien = "zkro";
    
    dictionary[1].english = "world";
    dictionary[1].alien = "glarb";

    dictionary[2].english = "friend";
    dictionary[2].alien = "bloop";

    dictionary[3].english = "computer";
    dictionary[3].alien = "xenotron";

    dictionary[4].english = "code";
    dictionary[4].alien = "likqua";

    dictionary[5].english = "language";
    dictionary[5].alien = "blorpdunk";

    dictionary[6].english = "alien";
    dictionary[6].alien = "neebla";

    dictionary[7].english = "translate";
    dictionary[7].alien = "frignol";

    dictionary[8].english = "program";
    dictionary[8].alien = "zugrat";

    dictionary[9].english = "secure";
    dictionary[9].alien = "vortek";
}

// Function to translate from English to Alien Language
char* translateToAlien(const char *input, Translation *dictionary, int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(input, dictionary[i].english) == 0) {
            return dictionary[i].alien;
        }
    }
    return "unknown"; // Return "unknown" if translation is not found
}

// Function to handle user input and translation
void startTranslation(Translation *dictionary, int dictSize) {
    char input[MAX_LENGTH];
    printf("Welcome to the Alien Language Translator!\n");
    printf("Type 'exit' to quit.\n");

    while (1) {
        printf("Enter an English word: ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character if it exists
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *translation = translateToAlien(input, dictionary, dictSize);
        printf("Alien Translation: %s\n\n", translation);
    }
}

int main() {
    Translation dictionary[ALIEN_DICTIONARY_SIZE];
    initializeDictionary(dictionary);

    startTranslation(dictionary, ALIEN_DICTIONARY_SIZE);
    
    return 0;
}