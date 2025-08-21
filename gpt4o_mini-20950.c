//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

// A structure to hold Cat sound translations
typedef struct {
    char* english;
    char* catLanguage;
} Translation;

Translation translations[MAX_TRANSLATIONS];
int translationCount = 0;

// Function to initialize translations
void initTranslations() {
    translations[translationCount++] = (Translation){"hello", "meow"};
    translations[translationCount++] = (Translation){"cat", "meow-meow"};
    translations[translationCount++] = (Translation){"dog", "ruff-ruff"};
    translations[translationCount++] = (Translation){"food", "purr"};
    translations[translationCount++] = (Translation){"sleep", "zzzzz"};
    translations[translationCount++] = (Translation){"play", "mew-mew"};
    translations[translationCount++] = (Translation){"yes", "mew"};
    translations[translationCount++] = (Translation){"no", "hiss"};
}

// Function to translate a single word
const char* translateWord(const char* word) {
    for (int i = 0; i < translationCount; i++) {
        if (strcasecmp(translations[i].english, word) == 0) {
            return translations[i].catLanguage;
        }
    }
    return word; // If no translation found, return the original word
}

// Function to split input into words
void splitInput(const char* input, char words[MAX_INPUT_LENGTH][MAX_WORD_LENGTH], int* wordCount) {
    *wordCount = 0;
    char* token = strtok((char*)input, " ");
    while (token != NULL) {
        strncpy(words[*wordCount], token, MAX_WORD_LENGTH);
        words[*wordCount][MAX_WORD_LENGTH - 1] = '\0'; // Ensuring null termination
        (*wordCount)++;
        token = strtok(NULL, " ");
    }
}

// Main translation function
void translateInput(const char* input) {
    char words[MAX_INPUT_LENGTH][MAX_WORD_LENGTH];
    int wordCount = 0;

    splitInput(input, words, &wordCount);

    printf("Cat Language Translation:\n");
    for (int i = 0; i < wordCount; i++) {
        const char* translation = translateWord(words[i]);
        printf("%s ", translation);
    }
    printf("\n");
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];

    // Initialize translations
    initTranslations();

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type your sentence in English, and I'll translate it to cat language.\n");
    printf("Type 'exit' to exit the program.\n");

    while (1) {
        printf("> ");
        if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
            // Remove newline character
            input[strcspn(input, "\n")] = 0;

            if (strcasecmp(input, "exit") == 0) {
                break;
            }

            translateInput(input);
        } else {
            perror("Error reading input");
            break;
        }
    }

    printf("Thank you for using the Cat Language Translator! Meow!\n");
    return 0;
}