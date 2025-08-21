//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: peaceful
// In the tranquil realm of bytes,
// Where harmony whispers through wires,
// A feline translator, wise and serene,
// Embarks on a mission to bridge the gap.

#include <stdio.h>
#include <stdlib.h>

// A dictionary of feline utterances
char* cat_dictionary[] = {
    "Meow", "Purr", "Hiss", "Chirp", "Growl",
    "Trill", "Squeak", "Mew", "Yowl", "Chatter"
};

// A dictionary of human translations
char* human_dictionary[] = {
    "Hello", "Contentment", "Threat", "Curiosity", "Anger",
    "Greeting", "Mild Displeasure", "Greeting", "Loud Protest", "Annoyance"
};

// A function to translate from cat to human
char* translate_cat_to_human(char* cat_utterance) {
    for (int i = 0; i < sizeof(cat_dictionary) / sizeof(char*); i++) {
        if (strcmp(cat_utterance, cat_dictionary[i]) == 0) {
            return human_dictionary[i];
        }
    }
    return "Unknown"; // If not found, return "Unknown"
}

// A function to translate from human to cat
char* translate_human_to_cat(char* human_utterance) {
    for (int i = 0; i < sizeof(human_dictionary) / sizeof(char*); i++) {
        if (strcmp(human_utterance, human_dictionary[i]) == 0) {
            return cat_dictionary[i];
        }
    }
    return "Unknown"; // If not found, return "Unknown"
}

// A function to handle user input and output
void cat_translator() {
    char input_buffer[256];
    char translated_text[256];
    while (1) {
        printf("Enter a message (cat/human): ");
        fgets(input_buffer, sizeof(input_buffer), stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0'; // Remove newline character
        if (strcmp(input_buffer, "quit") == 0) {
            break; // User wants to quit
        }
        if (strstr(input_buffer, "to human") != NULL) {
            strcpy(translated_text, translate_cat_to_human(input_buffer + 9));
        } else if (strstr(input_buffer, "to cat") != NULL) {
            strcpy(translated_text, translate_human_to_cat(input_buffer + 7));
        } else {
            printf("Invalid input. Use 'to human' or 'to cat' after the message.\n");
            continue;
        }
        printf("Translated text: %s\n", translated_text);
    }
}

int main() {
    printf("Welcome to the Cat Language Translator.\n");
    printf("Type 'quit' to exit.\n");
    cat_translator();
    return 0;
}