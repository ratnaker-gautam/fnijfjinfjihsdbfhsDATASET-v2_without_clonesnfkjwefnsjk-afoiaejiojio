//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_WORD 20
#define MAX_TRANSLATE_WORDS 50

// Function declarations
void translateToCatLanguage(char *input, char *output);
void convertWord(char *word, char *translatedWord);

int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type your message in English and I will translate it to Cat Language.\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("\nEnter your phrase: ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Meow meow!\n");
            break;
        }

        // Translate input to Cat Language
        translateToCatLanguage(input, output);
        printf("Cat Language: %s\n", output);
    }

    return 0;
}

void translateToCatLanguage(char *input, char *output) {
    char *word;
    char translatedWords[MAX_TRANSLATE_WORDS][MAX_WORD];
    int count = 0;

    // Tokenize the input string into words
    word = strtok(input, " ");
    while (word != NULL) {
        char translatedWord[MAX_WORD];
        convertWord(word, translatedWord);
        strcpy(translatedWords[count++], translatedWord);
        word = strtok(NULL, " ");
    }

    // Combine translated words into the output string
    output[0] = '\0'; // Initialize output as an empty string
    for (int i = 0; i < count; i++) {
        strcat(output, translatedWords[i]);
        if (i < count - 1) {
            strcat(output, " ");
        }
    }
}

void convertWord(char *word, char *translatedWord) {
    // Define a simple translation to Cat Language
    int len = strlen(word);
    int i;
    strcpy(translatedWord, "meow");
    
    // Loop through each character in the word
    for (i = 0; i < len; i++) {
        if (isalpha(word[i])) {
            // For every alphabet, we append a "ow" to create a cat-like version
            // If the character is uppercase, maintain the casing for the first letter
            if (i == 0 && isupper(word[i])) {
                translatedWord[0] = toupper('m');
                strcat(translatedWord, "eow");
            } else {
                strcat(translatedWord, "meow");
            }
        }
    }
}