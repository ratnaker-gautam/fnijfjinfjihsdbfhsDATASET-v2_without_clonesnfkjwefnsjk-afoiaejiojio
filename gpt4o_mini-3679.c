//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100
#define DICTIONARY_SIZE 10

// Function prototypes
void translate_to_cat_language(char *input, char *output);
void print_dictionary();

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    print_dictionary();
    
    printf("Please enter a phrase to translate to Cat Language:\n");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // Translate the input string
    translate_to_cat_language(input, output);
    
    printf("Translated to Cat Language:\n%s\n", output);
    return 0;
}

// Function to translate English to Cat Language
void translate_to_cat_language(char *input, char *output) {
    char *dictionary[DICTIONARY_SIZE][2] = {
        {"hello", "meow"},
        {"friend", "feline"},
        {"happy", "purr"},
        {"food", "munchies"},
        {"cat", "kitten"},
        {"dog", "barky"},
        {"yes", "pawsitive"},
        {"no", "furry-nah"},
        {"love", "whisker"},
        {"bye", "paw-see-ya"},
    };

    // Store output string
    strcpy(output, input);

    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        char *eng_word = dictionary[i][0];
        char *cat_word = dictionary[i][1];

        // Replace occurrences of english words with cat words
        char *pos = strstr(output, eng_word);
        while (pos != NULL) {
            // Create temporary output with the change
            char temp[MAX_LENGTH];
            strncpy(temp, output, pos - output);
            temp[pos - output] = '\0';

            // Adding cat word
            strcat(temp, cat_word);
            strcat(temp, pos + strlen(eng_word));

            // Update output to newly created temp
            strcpy(output, temp);

            // Search for next occurrence
            pos = strstr(output, eng_word);
        }
    }
}

// Function to print the translation dictionary for reference
void print_dictionary() {
    printf("Translation Dictionary:\n");
    printf("-----------------------\n");
    printf("English       Cat Language\n");
    printf("-----------------------\n");
    
    char *dictionary[DICTIONARY_SIZE][2] = {
        {"hello", "meow"},
        {"friend", "feline"},
        {"happy", "purr"},
        {"food", "munchies"},
        {"cat", "kitten"},
        {"dog", "barky"},
        {"yes", "pawsitive"},
        {"no", "furry-nah"},
        {"love", "whisker"},
        {"bye", "paw-see-ya"},
    };

    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        printf("%-10s    %s\n", dictionary[i][0], dictionary[i][1]);
    }

    printf("-----------------------\n");
}