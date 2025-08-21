//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define MAX_TRANSLATION_LENGTH 512

// Declare Alien Language Mapping
typedef struct {
    char *earthWord;
    char *alienWord;
} Translation;

// Create a set of translations from Earth to Alien
Translation translations[] = {
    {"hello", "blargh"},
    {"world", "zog"},
    {"goodbye", "zibb"},
    {"friend", "fronkle"},
    {"cat", "meowzilly"},
    {"dog", "woofzop"},
    {"love", "fizzl"},
    {"computer", "glarnk"},
    {"language", "whirble"},
    {"translate", "floog"},
    {"alien", "vork"},
    {"earth", "bloop"},
    {"music", "twaff"},
    {"science", "zizzle"},
    {"program", "flork"},
};

// Function to translate a single word from Earth to Alien
char* translateWord(const char* word) {
    for (int i = 0; i < sizeof(translations) / sizeof(Translation); i++) {
        if (strcmp(word, translations[i].earthWord) == 0) {
            return translations[i].alienWord;
        }
    }
    return word; // Return the original word if no translation found
}

// Function to process the input string and translate
void translateInput(const char* input, char* output) {
    char *token;
    char buffer[MAX_INPUT_LENGTH];

    strcpy(buffer, input);
    output[0] = '\0'; // Initialize output

    token = strtok(buffer, " ");
    while (token != NULL) {
        char *translation = translateWord(token);
        strcat(output, translation);
        strcat(output, " "); // Add space between words
        token = strtok(NULL, " ");
    }

    // Remove trailing space
    if (output[0] != '\0') {
        output[strlen(output) - 1] = '\0';
    }
}

// Main function to run the translator
int main() {
    char input[MAX_INPUT_LENGTH];
    char translation[MAX_TRANSLATION_LENGTH];

    printf("☠️ SHOCKING ALIEN LANGUAGE TRANSLATOR ☠️\n");
    printf("Enter a phrase in Earth language (or 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove newline character at the end
        strtok(input, "\n");

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Perform translation!
        translateInput(input, translation);
        
        // Output shocking translation
        printf("🌌 Alien Translation: %s 🌌\n", translation);
    }

    printf("👽 Thanks for using the Shocking Alien Language Translator! 👽\n");
    return 0;
}