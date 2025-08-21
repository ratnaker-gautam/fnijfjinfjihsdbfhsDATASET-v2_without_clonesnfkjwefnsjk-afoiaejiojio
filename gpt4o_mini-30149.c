//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

// Function to initialize the translation map
void init_translation(char *map) {
    for (int i = 0; i < 26; i++) {
        map[i] = 'a' + (i + 3) % 26; // Shift letters by 3 for the alien language
    }
}

// Function to translate a given string to alien language
void translate_to_alien(char *input, char *output, char *map) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalpha(input[i])) {
            char base = islower(input[i]) ? 'a' : 'A';
            int index = tolower(input[i]) - 'a';
            output[i] = islower(input[i]) ? map[index] : toupper(map[index]);
        } else {
            output[i] = input[i]; // Keep non-alphabet characters unchanged
        }
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

// Function to take user input and print the translation
void user_input_translation(char *map) {
    char input[MAX_LEN];
    char output[MAX_LEN];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type a phrase in English (max %d characters), or type 'exit' to quit:\n", MAX_LEN - 1);
    
    while (1) {
        printf("> ");
        fgets(input, MAX_LEN, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        translate_to_alien(input, output, map);
        printf("In Alien Language: %s\n", output);
    }
}

int main() {
    char translation_map[26];
    
    // Initialize the translation map
    init_translation(translation_map);
    
    // Start the user input and translation process
    user_input_translation(translation_map);
    
    return 0;
}