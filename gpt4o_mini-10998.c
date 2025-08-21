//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 1024
#define DICTIONARY_SIZE 100

typedef struct {
    char *english;
    char *catLanguage;
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE];
int dictionaryCount = 0;

// Function to initialize the dictionary with English words and their Cat Language equivalents
void initializeDictionary() {
    dictionary[dictionaryCount++] = (DictionaryEntry){"hello", "miau"};
    dictionary[dictionaryCount++] = (DictionaryEntry){"friend", "frrr"};
    dictionary[dictionaryCount++] = (DictionaryEntry){"food", "munch"};
    dictionary[dictionaryCount++] = (DictionaryEntry){"cat", "purr"};
    dictionary[dictionaryCount++] = (DictionaryEntry){"dog", "bark"};
    dictionary[dictionaryCount++] = (DictionaryEntry){"play", "whisker"};
    dictionary[dictionaryCount++] = (DictionaryEntry){"love", "paw"};
    dictionary[dictionaryCount++] = (DictionaryEntry){"home", "nest"};
    // Add more mappings as needed
}

// Function to translate a single English word to Cat Language
char* translateToCatLanguage(char *word) {
    for(int i = 0; i < dictionaryCount; i++) {
        if(strcmp(dictionary[i].english, word) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    return word; // Return the word unchanged if no translation is found.
}

// Function to translate a sentence from English to Cat Language
void translateSentence(char *input, char *output) {
    char *word = strtok(input, " ");
    while(word != NULL) {
        char *translatedWord = translateToCatLanguage(word);
        strcat(output, translatedWord);
        strcat(output, " "); // Adding space after each translated word
        word = strtok(NULL, " ");
    }
    // Remove the trailing space
    if (strlen(output) > 0) {
        output[strlen(output) - 1] = '\0';
    }
}

// Function to read a line of input from the user
void readInput(char *input) {
    printf("Enter the sentence to translate (in English): ");
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character from input
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT * 2] = ""; // Output may be larger than input due to translation

    initializeDictionary(); // Set up our dictionary

    readInput(input); // Get input from user

    translateSentence(input, output); // Translate it

    printf("Translation to Cat Language: %s\n", output); // Print the result

    return 0;
}