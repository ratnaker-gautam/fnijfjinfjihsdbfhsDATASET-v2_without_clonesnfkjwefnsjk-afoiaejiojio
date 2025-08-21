//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATION_LENGTH 200
#define MAX_INPUT_LENGTH 1000

// Function prototypes
char* translate_word(const char *word);
void translate_sentence(const char *input, char *output);
void to_lowercase(char *str);
int is_vowel(char ch);

int main() {
    char input[MAX_INPUT_LENGTH];
    char translation[MAX_TRANSLATION_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting translator. Goodbye!\n");
            break;
        }

        translate_sentence(input, translation);
        printf("Translated: %s\n", translation);
    }
    return 0;
}

// Function to translate a single word into alien language
char* translate_word(const char *word) {
    static char translated_word[MAX_WORD_LENGTH];
    int length = strlen(word);
    
    // Simple translation logic based on vowels
    if (is_vowel(word[0])) {
        sprintf(translated_word, "Z%sy$#", word);
    } else {
        sprintf(translated_word, "%s&kX", word);
    }

    return translated_word;
}

// Function to translate a whole sentence
void translate_sentence(const char *input, char *output) {
    char *word;
    char temp_input[MAX_INPUT_LENGTH];
    strcpy(temp_input, input);  // Create a copy of input to tokenize
    output[0] = '\0';  // Initialize the output string

    // Tokenize and translate each word
    word = strtok(temp_input, " ");
    while (word != NULL) {
        char *translated_word = translate_word(word);
        strcat(output, translated_word);
        strcat(output, " ");  // Add space between translated words
        word = strtok(NULL, " ");
    }
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to determine if a character is a vowel
int is_vowel(char ch) {
    ch = tolower(ch);
    return (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u');
}