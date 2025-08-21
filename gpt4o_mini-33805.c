//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to translate English words to Cat Language
const char* translateToCatLanguage(const char *word) {
    if (strcmp(word, "hello") == 0) {
        return "meowlo";
    } else if (strcmp(word, "goodbye") == 0) {
        return "meowdy";
    } else if (strcmp(word, "friend") == 0) {
        return "pawnd";
    } else if (strcmp(word, "food") == 0) {
        return "paw-licious";
    } else if (strcmp(word, "play") == 0) {
        return "paw-lay";
    } else if (strcmp(word, "sleep") == 0) {
        return "purrsleep";
    } else if (strcmp(word, "love") == 0) {
        return "pawlove";
    } else if (strcmp(word, "cat") == 0) {
        return "feline";
    } else {
        return "unknown";
    }
}

void printInstructions() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a word in English (type 'exit' to quit):\n");
}

int main() {
    char input[100];

    printInstructions();

    while (1) {
        printf("Enter word: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if it exists
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        const char* translation = translateToCatLanguage(input);
        if (strcmp(translation, "unknown") == 0) {
            printf("Translation not found for '%s'. Try another word!\n", input);
        } else {
            printf("In Cat Language, '%s' is '%s'.\n", input, translation);
        }
    }

    return 0;
}