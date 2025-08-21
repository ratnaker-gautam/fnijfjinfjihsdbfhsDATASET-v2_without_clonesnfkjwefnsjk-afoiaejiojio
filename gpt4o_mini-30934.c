//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[MAX_DICTIONARY_SIZE];
    int size;
} AlienDictionary;

// Function to initialize the dictionary
void initializeDictionary(AlienDictionary *dict) {
    dict->size = 0;
}

// Function to add an entry to the dictionary
void addDictionaryEntry(AlienDictionary *dict, const char *english, const char *alien) {
    if (dict->size < MAX_DICTIONARY_SIZE) {
        strncpy(dict->entries[dict->size].english, english, MAX_WORD_LENGTH);
        strncpy(dict->entries[dict->size].alien, alien, MAX_WORD_LENGTH);
        dict->size++;
    } else {
        printf("Dictionary full, unable to add more entries.\n");
    }
}

// Function to translate English to Alien language
const char *translateToAlien(AlienDictionary *dict, const char *englishWord) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->entries[i].english, englishWord) == 0) {
            return dict->entries[i].alien;
        }
    }
    return NULL; // Not found
}

// Function to read dictionary from a file
int loadDictionaryFromFile(AlienDictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file %s for reading.\n", filename);
        return -1;
    }

    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%99s %99s", english, alien) == 2) {
        addDictionaryEntry(dict, english, alien);
    }
    
    fclose(file);
    return 0;
}

// Function to translate a sentence
void translateSentence(AlienDictionary *dict, const char *sentence) {
    char *token = strtok(strdup(sentence), " ");
    
    while (token != NULL) {
        const char *translated = translateToAlien(dict, token);
        
        if (translated) {
            printf("%s ", translated);
        } else {
            printf("%s ", token); // Keep the original word if not found
        }
        
        token = strtok(NULL, " ");
    }
    
    printf("\n");
}

int main() {
    AlienDictionary dict;
    initializeDictionary(&dict);
    
    // Load dictionary from a file
    if (loadDictionaryFromFile(&dict, "alien_dictionary.txt") != 0) {
        return 1;
    }
    
    char inputSentence[MAX_WORD_LENGTH * 10];
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Type a sentence in English to translate to Alien (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(inputSentence, sizeof(inputSentence), stdin);
        
        // Remove newline character from input
        size_t len = strlen(inputSentence);
        if (len > 0 && inputSentence[len - 1] == '\n') {
            inputSentence[len - 1] = '\0';
        }
        
        if (strcmp(inputSentence, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        printf("Translation: ");
        translateSentence(&dict, inputSentence);
    }
    
    return 0;
}