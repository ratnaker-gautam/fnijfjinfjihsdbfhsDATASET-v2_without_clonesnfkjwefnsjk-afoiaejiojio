//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define NUM_RULES 5

// Structure to hold translation rules
typedef struct {
    char original;
    char translation;
} TranslationRule;

// Function to initialize translation rules
void initRules(TranslationRule *rules) {
    rules[0] = (TranslationRule) {'a', 'm'};
    rules[1] = (TranslationRule) {'e', 'n'};
    rules[2] = (TranslationRule) {'i', 'p'};
    rules[3] = (TranslationRule) {'o', 'q'};
    rules[4] = (TranslationRule) {'u', 'r'};
}

// Function to translate a phrase to Cat Language
void translateToCatLanguage(const char *input, char *output, TranslationRule *rules) {
    int i, j;
    int len = strlen(input);
    
    for (i = 0; i < len; i++) {
        char current = input[i];
        char translatedChar = current;

        // Check each rule for translation
        for (j = 0; j < NUM_RULES; j++) {
            if (current == rules[j].original) {
                translatedChar = rules[j].translation;
                break;
            }
        }

        // Add translated character to output
        output[i] = translatedChar;
    }
    output[len] = '\0'; // Null-terminate the output string
}

int main() {
    TranslationRule rules[NUM_RULES];
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    // Initialize translation rules
    initRules(rules);

    // User input
    printf("Enter a phrase to translate to Cat Language: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Translate to Cat Language
    translateToCatLanguage(input, output, rules);

    // Output the translated phrase
    printf("Cat Language Translation: %s\n", output);

    // Adding some fun! Let's meow
    printf("Here's a cat soundboard:\n");
    printf("Meow! Meow! \n");

    return 0;
}