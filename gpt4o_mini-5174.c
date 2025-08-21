//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100
#define DICTIONARY_SIZE 10

// A cheerful struct to hold our alien language dictionary
typedef struct {
    char *earthWord;
    char *alienWord;
} DictionaryEntry;

// Function to display the dictionary
void displayDictionary(DictionaryEntry *dictionary, int size) {
    printf("\n🌟 Welcome to the Galactic Translator! 🌟\n");
    printf("Here's our cheerful dictionary of Earth to Alien translations:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("Earth: '%s' -> Alien: '%s'\n", dictionary[i].earthWord, dictionary[i].alienWord);
    }
    printf("------------------------------------------------\n");
}

// Function to translate Earth words to Alien language
const char* translateToAlien(char *input, DictionaryEntry *dictionary, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(input, dictionary[i].earthWord) == 0) {
            return dictionary[i].alienWord;
        }
    }
    return "👽 Translation not found! Please try another word!";
}

int main() {
    DictionaryEntry dictionary[DICTIONARY_SIZE] = {
        {"hello", "blorpt"},
        {"friend", "womp"},
        {"star", "glimmerook"},
        {"space", "thrigg"},
        {"love", "frolix"},
        {"happy", "zorp"},
        {"earth", "gloob"},
        {"music", "zibzob"},
        {"dance", "wiggle"},
        {"food", "snork"}
    };

    char input[MAX_LENGTH];

    // Display the cheerful dictionary
    displayDictionary(dictionary, DICTIONARY_SIZE);

    printf("✨ Type an Earth word to translate it to Alien! ✨\n");
    printf("✉️ (Type 'exit' to leave this galactic adventure!) ✉️\n");

    while (1) {
        printf("You say: ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("🌌 Thank you for visiting the Galactic Translator! Until next time! 🌌\n");
            break;
        }

        // Translate and display the result
        const char *result = translateToAlien(input, dictionary, DICTIONARY_SIZE);
        printf("👽 Alien says: %s\n", result);
    }

    return 0;
}