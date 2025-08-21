//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

// Function prototypes
void translate_to_cat_language(char *input, char *output);
void to_uppercase(char *str);
void replace_vowels(char *word);
void concatenate_with_meow(char *word, char *output);

int main() {
    char input[MAX_INPUT_LENGTH];
    char translated_output[MAX_INPUT_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove newline characters
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        translate_to_cat_language(input, translated_output);
        printf("Translated to Cat Language:\n%s\n", translated_output);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}

void translate_to_cat_language(char *input, char *output) {
    char *words[MAX_WORDS];
    char *token;
    int word_count = 0;

    // Tokenize the input string into words
    token = strtok(input, " ");
    while (token != NULL && word_count < MAX_WORDS) {
        words[word_count++] = token;
        token = strtok(NULL, " ");
    }

    output[0] = '\0';  // Initialize output string

    for (int i = 0; i < word_count; i++) {
        char translated_word[MAX_WORD_LENGTH] = "";
        replace_vowels(words[i]);  // Replace vowels with 'meow'
        concatenate_with_meow(words[i], translated_word);
        
        // Convert word to uppercase
        to_uppercase(translated_word);
        
        // Append to the output string
        strcat(output, translated_word);
        if (i < word_count - 1) {
            strcat(output, " ");  // Add space between words
        }
    }
}

void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void replace_vowels(char *word) {
    for (int i = 0; word[i]; i++) {
        switch (tolower(word[i])) {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                word[i] = 'm';  // Replace vowels with 'm' as a placeholder
                break;
            default:
                break;
        }
    }
}

void concatenate_with_meow(char *word, char *output) {
    sprintf(output, "%smeow", word);
}