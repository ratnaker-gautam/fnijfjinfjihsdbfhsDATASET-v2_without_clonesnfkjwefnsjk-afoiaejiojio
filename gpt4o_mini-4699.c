//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_WORDS 100
#define ALIEN_WORD_MAX 50

// Define the alien lexicon
const char *alienDictionary[][2] = {
    {"hello", "glorp"},
    {"world", "zarn"},
    {"cat", "blip"},
    {"dog", "vrang"},
    {"food", "glonk"},
    {"drink", "zibble"},
    {"friend", "squee"},
    {"space", "woop"},
    {"star", "krel"},
    {"love", "fizzle"},
    {"time", "snarf"},
    {"light", "twinkle"},
    {"dark", "gloom"},
    {"travel", "sportal"},
    {"earth", "glax"},
    {"computer", "frink"},
    {"data", "norp"},
    {"machine", "vagol"},
    {"language", "zooba"},
    {"translate", "gloober"},
    {NULL, NULL} // End marker
};

// Function to translate a word to alien language
const char *translateToAlien(const char *word) {
    for (int i = 0; alienDictionary[i][0] != NULL; i++) {
        if (strcmp(word, alienDictionary[i][0]) == 0) {
            return alienDictionary[i][1]; // Return the alien word
        }
    }
    return word; // If not found, return the original word
}

// Function to tokenize and translate a sentence
void translateSentence(const char *sentence) {
    char *token;
    char *inputCopy = strdup(sentence);
    const char *alienTranslation[MAX_WORDS];
    int i = 0;

    // Tokenizing the input sentence
    token = strtok(inputCopy, " ");
    while (token != NULL && i < MAX_WORDS) {
        alienTranslation[i++] = translateToAlien(token);
        token = strtok(NULL, " ");
    }
    
    // Output the translated sentence in alien language
    printf("Alien Translation: ");
    for (int j = 0; j < i; j++) {
        printf("%s ", alienTranslation[j]);
    }
    printf("\n");

    free(inputCopy);
}

// Function to run the alien language translator
void runTranslator() {
    char input[MAX_INPUT];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence to be translated (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove the newline character from input
        input[strcspn(input, "\n")] = '\0';
        
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Alien Language Translator! Farewell.\n");
            break;
        }

        translateSentence(input);
    }
}

int main() {
    runTranslator();
    return 0;
}