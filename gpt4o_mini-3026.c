//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define MAX_WORD_SIZE 100

// Structure to hold Cat words and their English translations
typedef struct {
    char cat_word[MAX_WORD_SIZE];
    char english_word[MAX_WORD_SIZE];
} Translation;

// Function to convert a given cat word to its English equivalent
const char* translate(const char* cat_word, Translation* dictionary, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(cat_word, dictionary[i].cat_word) == 0) {
            return dictionary[i].english_word;
        }
    }
    return "Translation not found!";
}

// Function to read inputs from the user
void read_input(char* input, size_t size) {
    printf("Enter a Cat phrase: ");
    if (fgets(input, size, stdin) != NULL) {
        input[strcspn(input, "\n")] = 0;  // Remove newline character
    }
}

// Function to tokenize the input string
void tokenize_input(const char* input, char tokens[][MAX_WORD_SIZE], int* token_count) {
    char* token;
    char* input_copy = strdup(input);
    token = strtok(input_copy, " ");

    while (token != NULL) {
        strcpy(tokens[*token_count], token);
        (*token_count)++;
        token = strtok(NULL, " ");
    }

    free(input_copy); // Free the duplicated string
}

// Function to display the translations of the input
void display_translations(char tokens[][MAX_WORD_SIZE], int token_count, Translation* dictionary, int dict_size) {
    printf("Translations:\n");
    for (int i = 0; i < token_count; i++) {
        const char* translation = translate(tokens[i], dictionary, dict_size);
        printf("Cat word: '%s' => English: '%s'\n", tokens[i], translation);
    }
}

int main() {
    Translation dictionary[] = {
        {"meow", "hello"},
        {"purr", "I am happy"},
        {"hiss", "stay away"},
        {"paw", "hand"},
        {"scratch", "to annoy"},
        {"nip", "to make fight"},
        {"flea", "small insect"},
        {"treat", "reward"},
        {"nap", "sleep"},
        {"play", "fun"},
        {"whiskers", "sensitive hair"},
        {"tail", "back part"},
        {"fish", "dinner"},
        {"jump", "hop"},
        {"chase", "run after"},
        {"pounce", "attack suddenly"},
        {"snuggle", "cuddle"},
        {"meatball", "favorite food"},
        {"bowl", "food container"},
        {"litter", "toilet area"}
    };

    // Size of the dictionary
    int dict_size = sizeof(dictionary) / sizeof(dictionary[0]);
    char input[MAX_INPUT_SIZE];
    char tokens[MAX_INPUT_SIZE / MAX_WORD_SIZE][MAX_WORD_SIZE];
    int token_count = 0;

    read_input(input, sizeof(input));
    tokenize_input(input, tokens, &token_count);
    display_translations(tokens, token_count, dictionary, dict_size);

    return 0;
}