//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold phrases and their translations
typedef struct {
    char *english;
    char *catLanguage;
} Translation;

// Function to find a translation
char* translateToCatLanguage(const char* phrase, Translation* translations, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phrase, translations[i].english) == 0) {
            return translations[i].catLanguage;
        }
    }
    return "Unknown Phrase!";
}

// Main function
int main() {
    // Array of translations
    Translation translations[] = {
        {"Hello", "Meow Meow!"},
        {"Goodbye", "Purr Purr."},
        {"How are you?", "Hiss Hiss Meow?"},
        {"I love you", "Meow Purr Meow."},
        {"Food", "Hiss Purr!"}, 
        {"Play", "Meow Purr Meow!"},
        {"Sleep", "Purr..."},
        {"Where is the mouse?", "Meow? Hiss!"},
        {"Let's go", "Meow Purr!"},
        {"Thank you", "Meow Purr?"},
    };

    int transCount = sizeof(translations)/sizeof(translations[0]);

    char input[100];
    printf("Welcome to the Cat Language Translator!\n");
    
    while (1) {
        printf("Please enter a phrase in English (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting Cat Language Translator. Goodbye!\n");
            break;
        }

        // Translate the phrase
        char* translation = translateToCatLanguage(input, translations, transCount);
        printf("In Cat Language, that is: %s\n\n", translation);
    }

    return 0;
}