//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 5

// Structure to hold the translation pairs
typedef struct {
    char *english;
    char *catLanguage;
} TranslationPair;

// Function prototypes
void initializeDictionary(TranslationPair *dictionary);
char *translateToCatLanguage(const char *input, TranslationPair *dictionary);
void freeDictionary(TranslationPair *dictionary);
void printInstructions();

// Main function
int main() {
    char input[MAX_LENGTH];
    TranslationPair dictionary[DICTIONARY_SIZE];

    // Initialize the translation dictionary
    initializeDictionary(dictionary);

    printInstructions();

    // Read input from user until "exit" is entered
    while (1) {
        printf("Enter text to translate (or 'exit' to quit): ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *translated = translateToCatLanguage(input, dictionary);
        if (translated != NULL) {
            printf("Cat Language Translation: %s\n", translated);
            free(translated);
        } else {
            printf("Translation not found for: '%s'\n", input);
        }
    }

    // Free the dictionary memory
    freeDictionary(dictionary);
    return 0;
}

// Function to initialize the translation dictionary
void initializeDictionary(TranslationPair *dictionary) {
    dictionary[0].english = "hello";
    dictionary[0].catLanguage = "meow meow";

    dictionary[1].english = "friend";
    dictionary[1].catLanguage = "purr purr";

    dictionary[2].english = "food";
    dictionary[2].catLanguage = "nom nom";

    dictionary[3].english = "play";
    dictionary[3].catLanguage = "paw paw";

    dictionary[4].english = "sleep";
    dictionary[4].catLanguage = "zzz";
}

// Function to translate English text to Cat Language
char *translateToCatLanguage(const char *input, TranslationPair *dictionary) {
    int i;
    for (i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(input, dictionary[i].english) == 0) {
            // Allocate memory for the translation
            char *translation = malloc(strlen(dictionary[i].catLanguage) + 1);
            if (translation == NULL) {
                fprintf(stderr, "Memory allocation failed!\n");
                exit(EXIT_FAILURE);
            }
            strcpy(translation, dictionary[i].catLanguage);
            return translation;
        }
    }
    return NULL; // No translation found
}

// Function to free the resources used by the dictionary
void freeDictionary(TranslationPair *dictionary) {
    // In this example, we have not dynamically allocated memory for dictionary strings,
    // so there is nothing to free here, but this function is here, so it can be extended in the future.
}

// Function to print instructions to user
void printInstructions() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("You can translate the following words from English to Cat Language:\n");
    printf("- hello\n");
    printf("- friend\n");
    printf("- food\n");
    printf("- play\n");
    printf("- sleep\n");
    printf("Type 'exit' to quit the program.\n\n");
}