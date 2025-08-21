//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum lengths for words and sentences
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 200
#define DICTIONARY_SIZE 10

// Structure to hold the word translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

// Function to initialize the translation dictionary
void initializeDictionary(Translation dictionary[]) {
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "greeza");

    strcpy(dictionary[1].english, "world");
    strcpy(dictionary[1].alien, "flugnoo");

    strcpy(dictionary[2].english, "alien");
    strcpy(dictionary[2].alien, "zorg");

    strcpy(dictionary[3].english, "language");
    strcpy(dictionary[3].alien, "bleep");

    strcpy(dictionary[4].english, "code");
    strcpy(dictionary[4].alien, "womp");

    strcpy(dictionary[5].english, "science");
    strcpy(dictionary[5].alien, "squibb");

    strcpy(dictionary[6].english, "program");
    strcpy(dictionary[6].alien, "blorpt");

    strcpy(dictionary[7].english, "computer");
    strcpy(dictionary[7].alien, "zapzap");

    strcpy(dictionary[8].english, "data");
    strcpy(dictionary[8].alien, "creeb");

    strcpy(dictionary[9].english, "translate");
    strcpy(dictionary[9].alien, "flicknik");
}

// Function to translate a sentence from English to Alien
void translateSentence(char *input, Translation dictionary[], char *output) {
    char *token;
    char tempSentence[MAX_SENTENCE_LENGTH];
    strcpy(tempSentence, input);
    output[0] = '\0'; // Initialize the output

    token = strtok(tempSentence, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                strcat(output, dictionary[i].alien);
                strcat(output, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(output, token);
            strcat(output, " "); // Keep the original word if not found
        }

        token = strtok(NULL, " ");
    }
    output[strlen(output) - 1] = '\0'; // Remove the trailing space
}

// Main function
int main() {
    Translation dictionary[DICTIONARY_SIZE];
    char input[MAX_SENTENCE_LENGTH];
    char output[MAX_SENTENCE_LENGTH];

    // Initialize the dictionary
    initializeDictionary(dictionary);

    // User input
    printf("Enter a sentence in English (max %d characters): \n", MAX_SENTENCE_LENGTH - 1);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    // Translate the input sentence to Alien language
    translateSentence(input, dictionary, output);

    // Output the result
    printf("Translated sentence in Alien language:\n%s\n", output);

    return 0;
}