//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Define a struct to hold the translation pairs
typedef struct {
    char *english_word;
    char *alien_word;
} Translation;

// Function to translate English words to Alien Language
char* translate_to_alien(const char* input, Translation *dictionary, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(input, dictionary[i].english_word) == 0) {
            return dictionary[i].alien_word;
        }
    }
    return "UNKNOWN"; // Return UNKNOWN if no translation is found
}

// Function to read user input
void read_input(char *input) {
    printf("Enter an English word to translate to Alien Language (type 'exit' to quit): ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

// Function to initialize the translation dictionary
void initialize_dictionary(Translation *dictionary) {
    dictionary[0].english_word = "hello";
    dictionary[0].alien_word = "glapthorp";
    
    dictionary[1].english_word = "world";
    dictionary[1].alien_word = "snargl";

    dictionary[2].english_word = "cat";
    dictionary[2].alien_word = "flibble";

    dictionary[3].english_word = "dog";
    dictionary[3].alien_word = "snorfle";

    dictionary[4].english_word = "friend";
    dictionary[4].alien_word = "zoop";

    // Add more translations here
}

// Main function
int main() {
    Translation dictionary[10]; // Array of translations
    char input[MAX_LENGTH];
    char *translation;

    // Initialize the translation dictionary
    initialize_dictionary(dictionary);

    while (1) {
        read_input(input); // Read user input

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        // Translate the input
        translation = translate_to_alien(input, dictionary, 5); // Size of the dictionary
        printf("Alien Translation: %s\n", translation);
    }
    
    return 0;
}