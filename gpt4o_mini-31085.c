//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some constants for the Cat Language
#define MAX_LENGTH 200
#define CAT_VOCAB_SIZE 10

// Cat vocabulary and their meanings in English
const char* catVocabulary[CAT_VOCAB_SIZE][2] = {
    {"meow", "hello"},
    {"purr", "I am happy"},
    {"hiss", "stay away"},
    {"mew", "I need help"},
    {"yowl", "I am hungry"},
    {"chirp", "I see a bird"},
    {"scratch", "play with me"},
    {"slurp", "I am thirsty"},
    {"nap", "I want to rest"},
    {"tail", "I am excited"}
};

// Function to initialize the Cat Language Translator
void initializeTranslator() {
    printf("Cat Language Translator Initialized!\n");
    printf("You can enter cat language phrases to translate them to English.\n");
    printf("Available words: meow, purr, hiss, mew, yowl, chirp, scratch, slurp, nap, tail\n");
}

// Function to translate cat language to English
void translateCatToEnglish(const char* catPhrase) {
    char* token = strtok(catPhrase, " ");
    int found = 0;

    printf("Translating: \"%s\" -> ", catPhrase);
    
    // Tokenize the input phrase and translate each word
    while (token != NULL) {
        int i;
        found = 0;
        
        for (i = 0; i < CAT_VOCAB_SIZE; i++) {
            if (strcmp(token, catVocabulary[i][0]) == 0) {
                printf("%s ", catVocabulary[i][1]);
                found = 1;
                break;
            }
        }
        
        if (!found) {
            printf("[unknown: %s] ", token);
        }
        
        token = strtok(NULL, " ");
    }
    
    printf("\n");
}

// Function to read input phrase from the user
void readUserInput() {
    char catPhrase[MAX_LENGTH];

    printf("Enter a phrase in Cat Language (or type 'exit' to quit):\n");
    while (1) {
        // Get input from the user
        printf("> ");
        fgets(catPhrase, MAX_LENGTH, stdin);
        
        // Remove newline character from the input
        catPhrase[strcspn(catPhrase, "\n")] = 0;

        if (strcmp(catPhrase, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Meow!\n");
            break;
        }
        
        translateCatToEnglish(catPhrase);
    }
}

int main() {
    // Initialize the translator
    initializeTranslator();
    
    // Read user input and translate it
    readUserInput();
    
    return 0;
}