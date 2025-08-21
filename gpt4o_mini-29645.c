//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256
#define MAX_WORDS 100
#define MAX_LENGTH 30

// Structure to hold the translation mapping
typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} Translation;

// Function to initialize translation table
void initialize_dictionary(Translation *dict, int *size) {
    strcpy(dict[0].english, "hello");
    strcpy(dict[0].alien, "zoramu");

    strcpy(dict[1].english, "world");
    strcpy(dict[1].alien, "frelli");

    strcpy(dict[2].english, "goodbye");
    strcpy(dict[2].alien, "gremok");

    strcpy(dict[3].english, "friend");
    strcpy(dict[3].alien, "klorishi");

    strcpy(dict[4].english, "alien");
    strcpy(dict[4].alien, "glorix");

    *size = 5; // Number of translations
}

// Function to translate English to Alien Language
void translate_to_alien(char *input, Translation *dict, int size) {
    char *token;
    char translated[MAX_INPUT] = "";
    
    // Tokenize input string and translate each word
    token = strtok(input, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < size; i++) {
            if (strcmp(token, dict[i].english) == 0) {
                strcat(translated, dict[i].alien);
                strcat(translated, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(translated, token);
            strcat(translated, " "); // Keep original if not found
        }
        token = strtok(NULL, " ");
    }
    
    printf("Alien Translation: %s\n", translated);
}

// Main Function
int main() {
    Translation dict[MAX_WORDS];
    int size = 0;
    char input[MAX_INPUT];

    // Initialize the translation dictionary
    initialize_dictionary(dict, &size);
    
    // Get user input
    printf("Enter a phrase in English:\n");
    fgets(input, MAX_INPUT, stdin);

    // Removing the newline character from input
    input[strcspn(input, "\n")] = 0;

    // Translate to Alien Language
    translate_to_alien(input, dict, size);
    
    return 0;
}