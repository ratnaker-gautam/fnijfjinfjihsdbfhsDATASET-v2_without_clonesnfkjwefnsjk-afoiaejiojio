//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_OUTPUT 300

// Alien language mapping structure
typedef struct {
    char english[20];
    char alien[20];
} Translation;

// List of translations
Translation dictionary[] = {
    {"hello", "Xorbt"},
    {"world", "Zlaga"},
    {"friend", "Ulgro"},
    {"cat", "Nexil"},
    {"dog", "Jopra"},
    {"love", "Kirtal"},
    {"food", "Plash"},
    {"water", "Zyfr"},
    {"yes", "Jebni"},
    {"no", "Gilpt"},
    {"please", "Slink"},
    {"thank you", "Frawjx"},
    {"goodbye", "Tromar"},
    {"help", "Snorla"},
    {"happy", "Jitlo"},
    {"sad", "Krova"},
    {"home", "Vlist"},
    {"school", "Drunth"},
    {"work", "Tynex"},
    {"play", "Nuxil"},
    {"peace", "Glipra"},
    {"star", "Quiltar"},
    {"moon", "Wystar"},
    {"sun", "Trex"},
    {"sky", "Blynx"},
    {"beautiful", "Yowlith"}
};

#define DICTIONARY_SIZE (sizeof(dictionary) / sizeof(dictionary[0]))

// Function to translate English phrase to Alien language
void translateToAlien(const char *input, char *output) {
    char *token;
    char translatedWord[MAX_OUTPUT];
    output[0] = '\0'; // Initialize output as empty

    // Tokenize the input string by space
    token = strtok((char *)input, " ");
    
    while (token != NULL) {
        int found = 0;
        
        // Search for the word in the dictionary
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                strcat(output, dictionary[i].alien);
                strcat(output, " "); // Append space after each word
                found = 1;
                break;
            }
        }

        // If the word is not found in the dictionary, add it as is
        if (!found) {
            strcat(output, token);
            strcat(output, " "); // Append space after each unknown word
        }

        // Get the next token
        token = strtok(NULL, " ");
    }
}

// Function to clean the output string
void cleanOutput(char *output) {
    int len = strlen(output);
    if (len > 0) {
        output[len - 1] = '\0'; // Remove the last space
    }
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type your English phrase below (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit on 'exit'
        }

        translateToAlien(input, output);
        cleanOutput(output);
        
        printf("Translated: %s\n", output);
    }

    printf("Thank you for using the translator. Goodbye!\n");
    return 0;
}