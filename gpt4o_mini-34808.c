//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define ALIEN_VOCABULARY_SIZE 10

// Structure to hold alien vocabulary
typedef struct {
    char *english;
    char *alien;
} AlienVocabulary;

// A set of predefined vocabulary words in English and their alien translations
AlienVocabulary vocabulary[ALIEN_VOCABULARY_SIZE] = {
    {"hello", "gleep"},
    {"goodbye", "zorb"},
    {"friend", "blorp"},
    {"yes", "wobble"},
    {"no", "fizzle"},
    {"please", "squee"},
    {"thank you", "glorp"},
    {"water", "drizz"},
    {"food", "munch"},
    {"help", "vree"},
};

// Function to translate English words to Alien language
char* translate_to_alien(const char *english_word) {
    for (int i = 0; i < ALIEN_VOCABULARY_SIZE; i++) {
        if (strcmp(english_word, vocabulary[i].english) == 0) {
            return vocabulary[i].alien;
        }
    }
    return NULL; // Return NULL if no translation is found
}

// Function to translate a full sentence
void translate_sentence_to_alien(const char *sentence) {
    char *word;
    char *sentence_copy = strdup(sentence); // Create a copy to tokenize
    const char delimiter[] = " "; // delimiter for tokenization
    int first = 1;

    // Tokenize the sentence and translate each word
    word = strtok(sentence_copy, delimiter);
    while (word != NULL) {
        char *alien_word = translate_to_alien(word);
        if (alien_word) {
            // If it's the first word, don't add a space
            if (first) {
                printf("%s", alien_word);
                first = 0;
            } else {
                printf(" %s", alien_word);
            }
        } else {
            // If there's no translation, keep the word as is
            if (first) {
                printf("%s", word);
                first = 0;
            } else {
                printf(" %s", word);
            }
        }
        word = strtok(NULL, delimiter);
    }

    free(sentence_copy); // Free the duplicate string
    printf("\n"); // New line after translation
}

// Main function - Entry point of the program
int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence to translate (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin); // Read input
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the translator! Goodbye!\n");
            break;
        }

        printf("Alien translation: ");
        translate_sentence_to_alien(input);
    }

    return 0;
}