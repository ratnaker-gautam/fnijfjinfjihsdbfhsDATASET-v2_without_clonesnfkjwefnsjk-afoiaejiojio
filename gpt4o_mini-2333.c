//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 256
#define ALIEN_WORDS_COUNT 5

// Structure to hold the mappings between human words and alien words
typedef struct {
    char human[MAX_LENGTH];
    char alien[MAX_LENGTH];
} WordMapping;

// Function to initialize the word mappings
void initializeWordMappings(WordMapping mappings[]) {
    strcpy(mappings[0].human, "hello");
    strcpy(mappings[0].alien, "glarb");
    
    strcpy(mappings[1].human, "world");
    strcpy(mappings[1].alien, "zeetch");

    strcpy(mappings[2].human, "friend");
    strcpy(mappings[2].alien, "mokk");

    strcpy(mappings[3].human, "goodbye");
    strcpy(mappings[3].alien, "klor");

    strcpy(mappings[4].human, "love");
    strcpy(mappings[4].alien, "vree");
}

// Function to translate human words to alien words
const char* translateToAlien(const char* humanWord, WordMapping mappings[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(humanWord, mappings[i].human) == 0) {
            return mappings[i].alien;
        }
    }
    return "UNKNOWN";
}

// Function to translate a sentence, word by word
void translateSentence(const char* sentence, WordMapping mappings[], int count) {
    char buffer[MAX_LENGTH];
    int index = 0;

    // Split the sentence into words
    for (int i = 0; i <= strlen(sentence); i++) {
        if (sentence[i] == ' ' || sentence[i] == '\0') {
            buffer[index] = '\0';  // End the current word
            index = 0; // Reset index for the next word
            
            // Translate the current word
            const char* alienWord = translateToAlien(buffer, mappings, count);
            printf("%s ", alienWord);
        } else {
            buffer[index++] = sentence[i];  // Keep building the current word
        }
    }
    printf("\n"); // New line after the translation
}

// Function to read input from the user
void readInput(char* input, int length) {
    printf("Enter a sentence to translate to Alien Language: ");
    fgets(input, length, stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;
}

int main() {
    WordMapping wordMappings[ALIEN_WORDS_COUNT];
    initializeWordMappings(wordMappings);
    
    char input[MAX_LENGTH];
    readInput(input, MAX_LENGTH);

    printf("Translating to Alien Language: \n");
    translateSentence(input, wordMappings, ALIEN_WORDS_COUNT);

    return 0;
}