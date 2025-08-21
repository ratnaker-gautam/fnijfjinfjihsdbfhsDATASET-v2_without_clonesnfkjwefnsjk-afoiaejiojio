//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define ALIEN_WORDS 20

// Alien translation mappings
char *english_words[ALIEN_WORDS] = {
    "hello", "world", "data", "cyber", "punk", 
    "dark", "machine", "rise", "fall", "neon", 
    "city", "trust", "fire", "ghost", "signal", 
    "hack", "soul", "void", "synth", "echo"
};

char *alien_words[ALIEN_WORDS] = {
    "xilto", "draxon", "glith", "zerk", "plank",
    "kral", "nith", "jyth", "zeeg", "kolu",
    "tezar", "fron", "kith", "qor", "dren",
    "vex", "zuna", "xen", "plix", "blorton"
};

// Function to convert a string to lowercase
void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to translate English to Alien language
char* translate_to_alien(const char *input) {
    static char output[BUFFER_SIZE];
    char word[50];
    int j = 0;

    strcpy(output, ""); // Initialize output

    // Split the input sentence into words
    for (int i = 0; i <= strlen(input); i++) {
        if (isspace(input[i]) || input[i] == '\0') {
            word[j] = '\0'; // Null terminate the word
            j = 0;

            // Translate the word
            int translated = 0;
            for (int k = 0; k < ALIEN_WORDS; k++) {
                if (strcmp(word, english_words[k]) == 0) {
                    strcat(output, alien_words[k]);
                    strcat(output, " ");
                    translated = 1;
                    break;
                }
            }

            // If the word is not found in the dictionary, just add it as it is
            if (!translated) {
                strcat(output, word);
                strcat(output, " ");
            }
        } else {
            word[j++] = input[i]; // Build the word
        }
    }

    return output;
}

// Function to read user input
void get_user_input(char *buffer) {
    printf("Enter text to translate to Alien Language (type 'exit' to quit):\n");
    fgets(buffer, BUFFER_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int main() {
    char user_input[BUFFER_SIZE];

    printf("Welcome to the Cyberpunk Alien Language Translator!\n");
    printf("Initiating translation protocols...\n\n");

    while (1) {
        get_user_input(user_input);

        // Exit condition
        if (strcmp(user_input, "exit") == 0) {
            printf("Exiting the translation program. Disconnecting...\n");
            break;
        }

        char *translated_output = translate_to_alien(user_input);
        printf("Translated Output: %s\n\n", translated_output);
    }

    return 0;
}