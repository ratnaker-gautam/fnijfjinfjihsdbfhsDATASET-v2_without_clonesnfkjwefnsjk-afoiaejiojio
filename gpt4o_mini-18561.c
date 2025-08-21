//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to translate English words to Cat Language
const char* translateToCat(const char* word) {
    // Simple translation rules for the Cat Language
    if (strcmp(word, "hello") == 0) return "meow";
    if (strcmp(word, "friend") == 0) return "purr";
    if (strcmp(word, "food") == 0) return "noms";
    if (strcmp(word, "walk") == 0) return "stroll";
    if (strcmp(word, "play") == 0) return "paw";
    if (strcmp(word, "sleep") == 0) return "zzz";
    if (strcmp(word, "love") == 0) return "snuggle";
    if (strcmp(word, "mouse") == 0) return "catch";
    // Return the original word if no translation is found
    return word;
}

void translateSentence(const char* sentence, char* translated) {
    char* token;
    char* str = strdup(sentence); // Duplicate string to avoid modifying original
    const char* delimiters = " ,.!?;:\n";
    
    // Initialize translated string
    translated[0] = '\0';

    // Tokenize the sentence
    token = strtok(str, delimiters);
    while (token != NULL) {
        const char* translatedWord = translateToCat(token);
        strcat(translated, translatedWord);
        strcat(translated, " "); // Append space after each translated word
        token = strtok(NULL, delimiters);
    }
    
    free(str); // Free the duplicated string
}

// Main function
int main() {
    char sentence[MAX_LENGTH];
    char translated[MAX_LENGTH];

    printf("Welcome to the English to Cat Language Translator!\n");
    printf("Enter a sentence in English (max %d characters) or type 'exit' to quit:\n", MAX_LENGTH - 1);

    while (1) {
        // Get user input
        printf("> ");
        if (fgets(sentence, sizeof(sentence), stdin) == NULL) {
            break; // Handle input error
        }

        // Remove newline character from input
        sentence[strcspn(sentence, "\n")] = 0;

        // Check for exit condition
        if (strcmp(sentence, "exit") == 0) {
            printf("Exiting the translator. Meow!\n");
            break;
        }

        // Translate the sentence
        translateSentence(sentence, translated);

        // Print the translated sentence
        printf("Translated to Cat Language: %s\n", translated);
    }

    return 0;
}