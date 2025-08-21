//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 500

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[MAX_DICTIONARY_SIZE];
    int size;
} AlienDictionary;

void initDictionary(AlienDictionary *dict) {
    dict->size = 0;
}

void addEntry(AlienDictionary *dict, const char *english, const char *alien) {
    if (dict->size < MAX_DICTIONARY_SIZE) {
        strncpy(dict->entries[dict->size].english, english, MAX_WORD_LENGTH);
        strncpy(dict->entries[dict->size].alien, alien, MAX_WORD_LENGTH);
        dict->size++;
    } else {
        printf("Dictionary is full! Cannot add more entries.\n");
    }
}

const char *translateToAlien(AlienDictionary *dict, const char *word) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->entries[i].english, word) == 0) {
            return dict->entries[i].alien;
        }
    }
    return NULL; // Return NULL if not found
}

void loadDictionary(AlienDictionary *dict) {
    // Example dictionary entries
    addEntry(dict, "hello", "zogga");
    addEntry(dict, "world", "floom");
    addEntry(dict, "friend", "klat");
    addEntry(dict, "enemy", "grith");
    addEntry(dict, "peace", "glaaf");
    addEntry(dict, "love", "bloomax");
    addEntry(dict, "war", "kree");
}

void translateSentence(AlienDictionary *dict, const char *sentence) {
    char *token;
    char tempSentence[MAX_WORD_LENGTH * 10];
    strcpy(tempSentence, sentence);

    token = strtok(tempSentence, " ");
    printf("Translated sentence: ");
    while (token != NULL) {
        const char *translated = translateToAlien(dict, token);
        if (translated) {
            printf("%s ", translated);
        } else {
            printf("%s ", token);  // Keep original if no translation
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    AlienDictionary dictionary;
    initDictionary(&dictionary);
    loadDictionary(&dictionary);

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter a sentence in English (type 'exit' to quit):\n");

    char input[MAX_WORD_LENGTH * 10];
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            break;
        }

        translateSentence(&dictionary, input);
    }

    printf("Thank you for using the C Alien Language Translator! Goodbye!\n");
    return 0;
}