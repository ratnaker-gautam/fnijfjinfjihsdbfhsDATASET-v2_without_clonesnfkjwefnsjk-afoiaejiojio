//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 128

typedef struct {
    char *english;
    char *alien;
} Translation;

// Create an array for our alien translations
Translation dictionary[DICTIONARY_SIZE];
int dict_count = 0;

// Function to add translations to our dictionary
void add_translation(const char *eng, const char *ali) {
    if (dict_count < DICTIONARY_SIZE) {
        dictionary[dict_count].english = strdup(eng);
        dictionary[dict_count].alien = strdup(ali);
        dict_count++;
    }
}

// Function to search for translations
const char* translate(const char *word) {
    for (int i = 0; i < dict_count; i++) {
        if (strcmp(dictionary[i].english, word) == 0) {
            return dictionary[i].alien;
        }
    }
    return word; // Return the original word if not found
}

// Function to parse input string and translate each word
void translate_sentence(const char *input, char *output) {
    char *token;
    char temp_input[MAX_LENGTH];
    char temp_output[MAX_LENGTH] = "";

    strcpy(temp_input, input); // Copy input to a temporary variable

    token = strtok(temp_input, " ");
    while (token != NULL) {
        const char *translated_word = translate(token);
        strcat(temp_output, translated_word);
        strcat(temp_output, " ");
        token = strtok(NULL, " ");
    }

    strcpy(output, temp_output); // Copy translated sentence back to output
}

// Function to initialize the dictionary with some sample translations
void initialize_dictionary() {
    add_translation("hello", "breegli");
    add_translation("world", "farrum");
    add_translation("cat", "xarsh");
    add_translation("dog", "qirv");
    add_translation("friend", "plarnak");
    add_translation("house", "vozzla");
    add_translation("computer", "wintra");
    add_translation("program", "lankor");
    add_translation("language", "synthor");
    add_translation("love", "omquix");
    // Add more words as necessary
}

int main() {
    char input[MAX_LENGTH];
    char translation[MAX_LENGTH];

    // Initialize the alien language dictionary
    initialize_dictionary();

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("Enter a sentence in English: ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop
        }

        translate_sentence(input, translation);
        printf("Translated to Alien Language: %s\n", translation);
    }

    // Free allocated memory for translations
    for (int i = 0; i < dict_count; i++) {
        free(dictionary[i].english);
        free(dictionary[i].alien);
    }

    printf("Thank you for using the translator!\n");
    return 0;
}