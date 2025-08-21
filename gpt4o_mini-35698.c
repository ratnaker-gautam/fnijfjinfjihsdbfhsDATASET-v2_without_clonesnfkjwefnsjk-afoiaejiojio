//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_TRANSLATIONS 10

// Define a structure to hold the translation pairs
typedef struct {
    char english[MAX_INPUT];
    char cat_language[MAX_INPUT];
} Translation;

// Initialize translations
Translation translations[MAX_TRANSLATIONS];

// Function to convert strings to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load translations into the array
void load_translations() {
    strcpy(translations[0].english, "hello");
    strcpy(translations[0].cat_language, "meow");
    
    strcpy(translations[1].english, "goodbye");
    strcpy(translations[1].cat_language, "purr");
    
    strcpy(translations[2].english, "food");
    strcpy(translations[2].cat_language, "munch");
    
    strcpy(translations[3].english, "play");
    strcpy(translations[3].cat_language, "pounce");
    
    strcpy(translations[4].english, "sleep");
    strcpy(translations[4].cat_language, "nap");
    
    // Add more translations as needed
    strcpy(translations[5].english, "love");
    strcpy(translations[5].cat_language, "snuggle");
    
    strcpy(translations[6].english, "friend");
    strcpy(translations[6].cat_language, "furry buddy");
    
    strcpy(translations[7].english, "fast");
    strcpy(translations[7].cat_language, "zoomy");
    
    strcpy(translations[8].english, "quiet");
    strcpy(translations[8].cat_language, "shush");
    
    strcpy(translations[9].english, "happy");
    strcpy(translations[9].cat_language, "purring joy");
}

// Function to translate input
void translate_to_cat_language(char *input) {
    to_lowercase(input);
    int found = 0;

    for (int i = 0; i < MAX_TRANSLATIONS; i++) {
        if (strcmp(input, translations[i].english) == 0) {
            printf("Translation: %s\n", translations[i].cat_language);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No translation found for: %s\n", input);
    }
}

// Function to print a welcome message
void print_welcome_message() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a word or phrase in English below. Type 'exit' to quit.\n");
}

int main() {
    char input[MAX_INPUT];

    // Load translation pairs
    load_translations();

    // Print welcome message
    print_welcome_message();

    // Main loop for user input
    while (1) {
        printf("You: ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Meow & goodbye!\n");
            break;
        }

        // Translate input to Cat Language
        translate_to_cat_language(input);
    }

    return 0;
}