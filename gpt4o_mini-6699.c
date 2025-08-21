//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of words in a sentence
#define MAX_WORDS 20
// Maximum length of each word
#define MAX_WORD_LENGTH 50
// Maximum length of the entire sentence
#define MAX_INPUT_LENGTH 100

// Function to translate an English word to Cat Language
const char* translate_to_cat(const char* word) {
    if (strcmp(word, "hello") == 0) return "meow";
    if (strcmp(word, "food") == 0) return "munch";
    if (strcmp(word, "dog") == 0) return "ruffmeow";
    if (strcmp(word, "friend") == 0) return "paw-pal";
    if (strcmp(word, "play") == 0) return "pounce";
    if (strcmp(word, "sleep") == 0) return "catnap";
    if (strcmp(word, "love") == 0) return "purr";
    if (strcmp(word, "come") == 0) return "slink";
    if (strcmp(word, "stay") == 0) return "laze";
    if (strcmp(word, "goodbye") == 0) return "paws out";

    // If the word is not in the dictionary, return it unchanged
    return word;
}

// Function to translate a full sentence from English to Cat Language
void translate_sentence(const char* sentence, char* translation) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int count = 0;

    // Tokenize the input sentence into words
    char* token = strtok(sentence, " ");
    while (token != NULL && count < MAX_WORDS) {
        strcpy(words[count++], token);
        token = strtok(NULL, " ");
    }
    
    // Use the cat language translator for each word
    translation[0] = '\0';  // Initialize the translation string
    for (int i = 0; i < count; i++) {
        const char* cat_word = translate_to_cat(words[i]);
        strcat(translation, cat_word);
        if (i < count - 1) {
            strcat(translation, " "); // add space between words
        }
    }
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    char translation[MAX_INPUT_LENGTH * 2]; // Allow extra room for translation

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit on user command
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Enjoy your day!\n");
            break;
        }

        // Translate the input sentence
        translate_sentence(input, translation);
        printf("In Cat Language: %s\n", translation);
    }

    return 0;
}