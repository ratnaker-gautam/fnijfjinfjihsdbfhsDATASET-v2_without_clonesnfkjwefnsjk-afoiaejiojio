//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256
#define ALIEN_COUNT 10

// Define an alien language structure
typedef struct {
    char *english;
    char *alien;
} AlienWord;

// The alien dictionary
AlienWord dictionary[ALIEN_COUNT] = {
    {"hello", "zarg"},
    {"world", "blip"},
    {"friend", "glorp"},
    {"alien", "krunk"},
    {"computer", "qwertz"},
    {"language", "flirb"},
    {"translator", "snorf"},
    {"code", "bloop"},
    {"test", "fizz"},
    {"program", "zap"}
};

// Function to translate an English word to alien
char* translateToAlien(char *word) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // If the word is not found
}

// Function to translate a sentence to alien language
void translateSentenceToAlien(char *sentence) {
    char *token = strtok(sentence, " ");
    int translated = 0;

    printf("Translated Sentence to Alien Language:\n");
    
    // Loop through each word in the sentence
    while (token != NULL) {
        char *alienWord = translateToAlien(token);
        if (alienWord != NULL) {
            printf("%s ", alienWord);
            translated++;
        } else {
            printf("%s ", token); // Untranslated word remains
        }
        token = strtok(NULL, " ");
    }

    // Add new line after translation
    printf("\n");
    if(translated == 0) {
        printf("No words were translated to alien language.\n");
    }
}

// Main function
int main() {
    char sentence[MAX_LENGTH];

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Please enter a sentence in English (max %d characters):\n", MAX_LENGTH - 1);
    fgets(sentence, MAX_LENGTH, stdin);
    
    // Remove newline character introduced by fgets
    size_t len = strlen(sentence);
    if (len > 0 && sentence[len - 1] == '\n') {
        sentence[len - 1] = '\0';
    }

    // Translate the sentence
    translateSentenceToAlien(sentence);

    return 0;
}