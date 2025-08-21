//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256
#define MAX_OUTPUT 256
#define MAX_WORDS 50
#define MAX_TRANSLATIONS 5

typedef struct {
    char *english;
    char *catLanguage[MAX_TRANSLATIONS];
} TranslationEntry;

TranslationEntry dictionary[] = {
    {"hello", {"meow", "mew", "purr", "hiss", "growl"}},
    {"food", {"nom", "munch", "crunch", "yummy", "tasty"}},
    {"friend", {"feline", "buddy", "pal", "companion", "mate"}},
    {"play", {"pounce", "swat", "chase", "tumble", "leap"}},
    {"sleep", {"curl", "nap", "doze", "rest", "dream"}}
};

int dictionarySize = sizeof(dictionary) / sizeof(dictionary[0]);

void translateToCat(const char *input, char *output) {
    char *token;
    char buffer[MAX_OUTPUT] = "";
    
    // Split the input into words
    token = strtok((char *)input, " ");
    
    while (token != NULL) {
        int found = 0;
        
        // Check dictionary for translations
        for (int i = 0; i < dictionarySize; i++) {
            if (strcasecmp(token, dictionary[i].english) == 0) {
                strcat(buffer, dictionary[i].catLanguage[rand() % MAX_TRANSLATIONS]);
                strcat(buffer, " ");
                found = 1;
                break;
            }
        }

        if (!found) {
            strcat(buffer, token); // Given English word remains the same if not found
            strcat(buffer, " ");
        }
        
        token = strtok(NULL, " ");
    }

    // Remove trailing space and finalize the output
    buffer[strcspn(buffer, " ")] = 0;
    strcpy(output, buffer);
}

void printInstructions() {
    printf("Welcome to the Futuristic C Cat Language Translator!\n");
    printf("Enter a sentence in English to be translated into Cat language.\n");
    printf("Simply type your sentence and press enter.\n");
    printf("Type 'exit' to end the program.\n");
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];

    printInstructions();

    while (1) {
        printf("\n> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove the trailing newline character

        if (strcasecmp(input, "exit") == 0) {
            printf("Goodbye! May your life be filled with catnip and sunshine!\n");
            break;
        }

        translateToCat(input, output);
        printf("In Cat Language: %s\n", output);
    }

    return 0;
}