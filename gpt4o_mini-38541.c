//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LENGTH 20

const char *alienDict[][2] = {
    {"hello", "blorp"},
    {"world", "zarg"},
    {"goodbye", "flib"},
    {"friend", "glar"},
    {"alien", "snik"},
    {"language", "zibb"},
    {"computer", "nork"},
    {"program", "florp"},
    {"retro", "vort"},
    {"style", "klik"},
    {"code", "flox"},
    {"example", "tralk"},
    {"love", "squoosh"},
    {"earth", "xplor"},
    {"human", "drozz"},
    {"peace", "quibb"},
    {"hello world", "blorp zarg"}
};

// Function to convert a string to lowercase
void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to translate a word into the alien language
const char* translate(const char *word) {
    for (int i = 0; i < sizeof(alienDict) / sizeof(alienDict[0]); i++) {
        if (strcmp(word, alienDict[i][0]) == 0) {
            return alienDict[i][1];
        }
    }
    return word;  // Return original word if no translation is found
}

// Function to translate a sentence into the alien language
void translateSentence(char *sentence) {
    char *words[MAX_WORDS];
    char *token = strtok(sentence, " ");
    int wordCount = 0;

    while (token != NULL && wordCount < MAX_WORDS) {
        words[wordCount++] = token;
        token = strtok(NULL, " ");
    }

    printf("Translation: ");
    for (int i = 0; i < wordCount; i++) {
        printf("%s ", translate(words[i]));
    }

    printf("\n");
}

// Main function
int main() {
    char input[255];

    printf("=== Alien Language Translator ===\n");
    printf("Enter a sentence in English to translate (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Until next time, humankid!\n");
            break;
        }

        // Convert to lowercase for consistent translation
        toLower(input);
        
        translateSentence(input);
    }

    return 0;
}