//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define MAX_ALIEN_WORDS 100
#define MAX_WORD_LENGTH 32

// Structure to hold the vocabulary of human words and alien translations
typedef struct {
    char human[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Vocabulary;

// Vocabulary array to hold predefined words
Vocabulary vocabulary[MAX_ALIEN_WORDS];
int vocabCount = 0;

// Function to initialize the vocabulary with some predefined words
void initializeVocabulary() {
    strcpy(vocabulary[vocabCount].human, "hello");
    strcpy(vocabulary[vocabCount].alien, "zokar");
    vocabCount++;

    strcpy(vocabulary[vocabCount].human, "goodbye");
    strcpy(vocabulary[vocabCount].alien, "fleeb");
    vocabCount++;

    strcpy(vocabulary[vocabCount].human, "please");
    strcpy(vocabulary[vocabCount].alien, "throod");
    vocabCount++;

    strcpy(vocabulary[vocabCount].human, "thank you");
    strcpy(vocabulary[vocabCount].alien, "bloop");
    vocabCount++;

    strcpy(vocabulary[vocabCount].human, "yes");
    strcpy(vocabulary[vocabCount].alien, "blor");
    vocabCount++;

    strcpy(vocabulary[vocabCount].human, "no");
    strcpy(vocabulary[vocabCount].alien, "nop");
    vocabCount++;

    // More words can be added here!
}

// Function to translate a single human word to alien language
void translateWord(char *input) {
    for (int i = 0; i < vocabCount; i++) {
        if (strcmp(vocabulary[i].human, input) == 0) {
            printf("%s ", vocabulary[i].alien);
            return;
        }
    }
    // If the word is not found in the vocabulary
    printf("[UNKNOWN] ");
}

// Function to handle translation of an entire sentence
void translateSentence(char *sentence) {
    // Tokenize the sentence by spaces
    char *word = strtok(sentence, " ");
    while (word != NULL) {
        translateWord(word);
        word = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function to run the Alien Language Translator
int main() {
    char input[MAX_INPUT_LENGTH];

    // Initialize vocabulary
    initializeVocabulary();

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type a sentence in English to translate it to Alien Language (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);

        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Alien Language Translator! Goodbye!\n");
            break;
        }

        // Translate the given sentence
        translateSentence(input);
    }

    return 0;
}