//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

typedef struct {
    char *english;
    char *cat;
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int dictionary_size = 0;

// Function to add a translation to the dictionary
void add_translation(const char *english, const char *cat) {
    if (dictionary_size < MAX_TRANSLATIONS) {
        dictionary[dictionary_size].english = strdup(english);
        dictionary[dictionary_size].cat = strdup(cat);
        dictionary_size++;
    } else {
        printf("Dictionary is full, can't add more translations.\n");
    }
}

// Function to translate a single word
const char* translate_word(const char *word) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(dictionary[i].english, word) == 0) {
            return dictionary[i].cat;
        }
    }
    return NULL; // Returning NULL if no translation found
}

// Function to translate a full sentence
void translate_sentence(const char *sentence) {
    char *token;
    char *sentence_copy = strdup(sentence); // Working on a copy to tokenize

    token = strtok(sentence_copy, " ");
    while (token != NULL) {
        const char *translation = translate_word(token);
        if (translation) {
            printf("%s ", translation);
        } else {
            printf("%s ", token); // Print original word if no translation found
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
    free(sentence_copy); // Clean up the copied string
}

// Function to initialize the translation dictionary
void init_dictionary() {
    add_translation("hello", "meow");
    add_translation("world", "purr");
    add_translation("cat", "feline");
    add_translation("dog", "woof");
    add_translation("friend", "pawd");
    add_translation("love", "purrs");
    add_translation("food", "mewlicious");
    add_translation("sleep", "napnap");
    add_translation("play", "chase");
    add_translation("home", "cattopia");
}

// Main function
int main() {
    char input[256];

    init_dictionary();

    printf("Welcome to Cat Language Translator!\n");
    printf("Type a sentence in English, and I will translate it to Cat Language.\n");
    printf("Type 'exit' to leave the program.\n");

    while (1) {
        printf("Input: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        printf("Translation: ");
        translate_sentence(input);
    }

    // Free allocated memory for translations
    for (int i = 0; i < dictionary_size; i++) {
        free(dictionary[i].english);
        free(dictionary[i].cat);
    }

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}