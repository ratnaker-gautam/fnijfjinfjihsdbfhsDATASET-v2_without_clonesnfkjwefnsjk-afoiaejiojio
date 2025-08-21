//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 256

// Function to convert a single word to cat language
char* wordToCatLanguage(char* word) {
    static char catWord[MAX_WORD_LENGTH];

    // Basic rules for cat language translation
    if (strcmp(word, "hello") == 0) {
        strcpy(catWord, "meow");
    } else if (strcmp(word, "goodbye") == 0) {
        strcpy(catWord, "purr");
    } else if (strcmp(word, "friend") == 0) {
        strcpy(catWord, "feline buddy");
    } else if (strcmp(word, "food") == 0) {
        strcpy(catWord, "noms");
    } else if (strcmp(word, "play") == 0) {
        strcpy(catWord, "paw");
    } else if (strcmp(word, "sleep") == 0) {
        strcpy(catWord, "nap");
    } else {
        // Default transformation: add "meow" as a suffix
        snprintf(catWord, sizeof(catWord), "%s-meow", word);
    }

    return catWord;
}

// Function to translate an entire sentence to cat language
void translateSentence(char* sentence) {
    char* word;
    char catLanguage[MAX_SENTENCE_LENGTH];
    char* token;

    // Reset the cat language buffer
    catLanguage[0] = '\0';

    // Tokenize the input sentence
    token = strtok(sentence, " ");
    while (token != NULL) {
        // Convert each word and append to catLanguage
        strcat(catLanguage, wordToCatLanguage(token));
        strcat(catLanguage, " "); // Adding space between words
        token = strtok(NULL, " ");
    }

    // Print the translated cat language sentence
    printf("Cat Language Translation: %s\n", catLanguage);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (or type 'exit' to quit): \n");

    while (1) {
        // Get user input
        printf("> ");
        fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

        // Remove newline character at the end of the sentence
        sentence[strcspn(sentence, "\n")] = 0;
        
        // Check for exit condition
        if (strcmp(sentence, "exit") == 0) {
            break;
        }

        // Translate the sentence to cat language
        translateSentence(sentence);
    }

    printf("Thank you for using the Cat Language Translator. Goodbye!\n");
    return 0;
}