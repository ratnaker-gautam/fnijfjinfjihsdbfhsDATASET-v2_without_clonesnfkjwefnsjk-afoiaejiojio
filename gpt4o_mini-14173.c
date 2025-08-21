//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

// Function prototypes
void to_cat_language(char *input, char *output);
void translate_word(char *word, char *output);
void trim_newline(char *str);

int main() {
    char input[MAX_INPUT_SIZE];
    char translated[MAX_INPUT_SIZE];
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence to translate it into Cat Language:\n");
    fgets(input, sizeof(input), stdin);

    trim_newline(input);

    to_cat_language(input, translated);
    
    printf("Translated Cat Language: %s\n", translated);
    return 0;
}

// Function to translate entire input to Cat Language
void to_cat_language(char *input, char *output) {
    char *word;
    char temp_output[MAX_INPUT_SIZE] = "";
    
    // Tokenize the input string into words
    word = strtok(input, " ");
    
    while (word != NULL) {
        char cat_word[MAX_WORD_LENGTH];
        translate_word(word, cat_word);
        
        // Concatenate translated word to output
        strcat(temp_output, cat_word);
        strcat(temp_output, " ");  // Add space between words
        
        // Get the next word
        word = strtok(NULL, " ");
    }
    
    // Remove trailing space
    if (strlen(temp_output) > 0) {
        temp_output[strlen(temp_output) - 1] = '\0';
    }
    
    strcpy(output, temp_output);
}

// Function to translate individual words to Cat Language
void translate_word(char *word, char *output) {
    // Basic translations based on made-up "cat sounds"
    if (strcasecmp(word, "hello") == 0) {
        strcpy(output, "meow");
    } else if (strcasecmp(word, "friend") == 0) {
        strcpy(output, "purr");
    } else if (strcasecmp(word, "food") == 0) {
        strcpy(output, "munch meow");
    } else if (strcasecmp(word, "play") == 0) {
        strcpy(output, "chase purr");
    } else if (strcasecmp(word, "sleep") == 0) {
        strcpy(output, "snore purrr");
    } else if (strcasecmp(word, "cat") == 0) {
        strcpy(output, "feline");
    } else if (strcasecmp(word, "love") == 0) {
        strcpy(output, "meowpurr");
    } else {
        // Default translation for unknown words
        strcpy(output, "hiss");
    }
}

// Function to trim newline character from input string
void trim_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}