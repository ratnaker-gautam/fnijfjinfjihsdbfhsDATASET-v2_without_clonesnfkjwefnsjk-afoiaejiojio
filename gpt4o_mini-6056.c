//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define MAX_WORD_SIZE 50
#define MAX_C_WORDS 100

typedef struct {
    char english[MAX_WORD_SIZE];
    char catLang[MAX_WORD_SIZE];
} DictionaryEntry;

DictionaryEntry dictionary[MAX_C_WORDS];
int dictionarySize = 0;

// Function to initialize the dictionary with some English to Cat Language translations
void initDictionary() {
    strcpy(dictionary[dictionarySize].english, "hello");
    strcpy(dictionary[dictionarySize].catLang, "meow");
    dictionarySize++;

    strcpy(dictionary[dictionarySize].english, "goodbye");
    strcpy(dictionary[dictionarySize].catLang, "purr");
    dictionarySize++;

    strcpy(dictionary[dictionarySize].english, "food");
    strcpy(dictionary[dictionarySize].catLang, "munch");
    dictionarySize++;

    strcpy(dictionary[dictionarySize].english, "friend");
    strcpy(dictionary[dictionarySize].catLang, "whiskers");
    dictionarySize++;
    
    strcpy(dictionary[dictionarySize].english, "sleep");
    strcpy(dictionary[dictionarySize].catLang, "nap-time");
    dictionarySize++;
}

// Function to convert an English word to Cat Language
const char* translateToCatLanguage(const char* word) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcasecmp(dictionary[i].english, word) == 0) {
            return dictionary[i].catLang;
        }
    }
    return NULL; // If word not found, return NULL
}

// Function to translate a sentence from English to Cat Language
void translateSentence(const char* sentence) {
    char* token;
    char* sentenceCopy = strdup(sentence); // Create a copy to avoid modifying the original sentence
    const char delimiter[2] = " ";
    token = strtok(sentenceCopy, delimiter); // Get the first word

    printf("Cat Language Translation: ");
    
    while (token != NULL) {
        const char* translation = translateToCatLanguage(token);
        if (translation) {
            printf("%s ", translation); // If translation found, print it
        } else {
            printf("%s ", token); // If no translation found, print the original word
        }
        token = strtok(NULL, delimiter); // Get the next word
    }
    
    free(sentenceCopy); // Free the duplicated sentence
    printf("\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    
    // Initialize the dictionary
    initDictionary();
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (or type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_SIZE, stdin); // Get user input
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break; // Exit the loop
        }

        translateSentence(input); // Translate the user's input
    }

    return 0; // Program executed successfully
}