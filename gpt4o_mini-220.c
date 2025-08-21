//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1000
#define MAX_WORD_SIZE 100
#define MAX_TRANSLATED_SIZE 5000

// Function to convert string to lower case
void to_lower_case(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to translate the given word into Cat Language
const char* translate_word(const char *word) {
    if (strcmp(word, "hello") == 0) {
        return "meow";
    } else if (strcmp(word, "cat") == 0) {
        return "purr";
    } else if (strcmp(word, "dog") == 0) {
        return "hiss";
    } else if (strcmp(word, "friend") == 0) {
        return "feline buddy";
    } else if (strcmp(word, "food") == 0) {
        return "treats";
    } else if (strcmp(word, "play") == 0) {
        return "pounce";
    } else if (strcmp(word, "sleep") == 0) {
        return "catnap";
    } else if (strcmp(word, "love") == 0) {
        return "cuddle";
    } else {
        return word; // Return the word unchanged if no translation found
    }
}

// Main translation function
void translate_sentence(const char *input, char *translated) {
    char word[MAX_WORD_SIZE];
    int index = 0;
    int word_length = 0;

    // Initialize the translated output
    translated[0] = '\0';

    for (int i = 0; input[i] != '\0'; i++) {
        if (isalpha(input[i])) {
            word[word_length++] = input[i];
        } else {
            if (word_length > 0) {
                word[word_length] = '\0'; // Null-terminate the word
                const char *translated_word = translate_word(word);
                strcat(translated, translated_word);
                strcat(translated, " "); // Add space between words
                word_length = 0; // Reset word length for the next word
            }
            // Add punctuation or spaces directly to the output
            strncat(translated, &input[i], 1);
            if (isspace(input[i])) {
                strcat(translated, " "); // Ensure space after punctuation
            }
        }
    }

    // Check if there's a word left at the end
    if (word_length > 0) {
        word[word_length] = '\0';
        const char *translated_word = translate_word(word);
        strcat(translated, translated_word);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char translated[MAX_TRANSLATED_SIZE];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence in English (or type 'exit' to quit):\n");

    while (1) {
        // Get user input
        printf("> ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Have a purr-fect day!\n");
            break;
        }

        // Convert input to lower case
        to_lower_case(input);

        // Translate the sentence
        translate_sentence(input, translated);

        // Display the translated sentence
        printf("Translated to Cat Language: %s\n", translated);
    }

    return 0;
}