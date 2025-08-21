//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PHRASE_LENGTH 256
#define ALIEN_WORD_COUNT 10

// Alien language mapping for some basic words
const char *english_words[ALIEN_WORD_COUNT] = {
    "hello", "world", "friend", "cat", "dog", 
    "love", "alien", "earth", "space", "universe"
};

const char *alien_words[ALIEN_WORD_COUNT] = {
    "blorpt", "fergnar", "zibbity", "qaqu", "woppa", 
    "grool", "slorv", "xenon", "plork", "zang"
};

// Function to translate a single word
const char* translate_word(const char *word) {
    for (int i = 0; i < ALIEN_WORD_COUNT; i++) {
        if (strcmp(word, english_words[i]) == 0) {
            return alien_words[i];
        }
    }
    return word; // If no translation is found, return the original word
}

// Function to process the user's input phrase
void translate_phrase(char *phrase) {
    char *token = strtok(phrase, " ");
    while (token != NULL) {
        printf("%s ", translate_word(token));
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char phrase[MAX_PHRASE_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Translate to Alien by entering a phrase in English.\n");
    printf("Type 'exit' to quit at any time.\n");
    
    while (1) {
        printf("Enter a phrase: ");
        fgets(phrase, sizeof(phrase), stdin);
        
        // Remove newline character if it exists
        size_t length = strlen(phrase);
        if (length > 0 && phrase[length - 1] == '\n') {
            phrase[length - 1] = '\0';
        }

        // Exit condition
        if (strcmp(phrase, "exit") == 0) {
            printf("Farewell! May the stars align beautifully for you.\n");
            break;
        }

        // Let's be inquisitive and check if the user is sure
        printf("Are you sure you want to translate this phrase: '%s'?\n", phrase);
        printf("Type 'yes' to continue or 'no' to enter a new phrase: ");
        
        char confirmation[10];
        fgets(confirmation, sizeof(confirmation), stdin);
        if (strcmp(confirmation, "yes\n") == 0) {
            printf("Translating...\n");
            translate_phrase(phrase);
        } else {
            printf("No problem, let's try again!\n");
        }
    }

    return 0;
}