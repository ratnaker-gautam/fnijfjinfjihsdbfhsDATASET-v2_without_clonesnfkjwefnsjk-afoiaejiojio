//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Function to check if a character is part of a word
bool is_word_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Function to translate a single word from English to Cat Language
void translate_word(char *word, char *translated) {
    if (strcmp(word, "hello") == 0) {
        strcpy(translated, "meow");
    } else if (strcmp(word, "friend") == 0) {
        strcpy(translated, "feline");
    } else if (strcmp(word, "dog") == 0) {
        strcpy(translated, "no-cat");
    } else if (strcmp(word, "cat") == 0) {
        strcpy(translated, "pussycat");
    } else {
        // If the word doesn't exist, repeat it with a meow suffix
        sprintf(translated, "%s-meow", word);
    }
}

// Function to parse a sentence into words and translate each one
void translate_sentence(char *sentence, char *translated_sentence) {
    char *words[MAX_WORDS];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    
    // Tokenizing the sentence by spaces
    char *token = strtok(sentence, " ");
    while (token != NULL && word_count < MAX_WORDS) {
        strcpy(word, token);
        char translation[MAX_WORD_LENGTH];
        translate_word(word, translation);
        
        // Add the translated word to the translated_sentence
        if (word_count > 0) {
            strcat(translated_sentence, " ");
        }
        strcat(translated_sentence, translation);
        
        token = strtok(NULL, " ");
        word_count++;
    }
}

// Function to handle input and output for the translation
void translate_input() {
    char sentence[BUFFER_SIZE];
    char translated_sentence[BUFFER_SIZE] = "";

    printf("Enter a sentence in English (or 'exit' to quit):\n");

    while (true) {
        // Clear the translated sentence
        memset(translated_sentence, 0, sizeof(translated_sentence));
        
        // Get user input
        fgets(sentence, BUFFER_SIZE, stdin);
        sentence[strcspn(sentence, "\n")] = 0; // Remove the trailing newline

        // Exit condition
        if (strcmp(sentence, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        // Translate the sentence
        translate_sentence(sentence, translated_sentence);

        // Output the translated sentence
        printf("Translated to Cat Language: %s\n", translated_sentence);
    }
}

// Main function to start translation
int main() {
    translate_input();
    return 0;
}