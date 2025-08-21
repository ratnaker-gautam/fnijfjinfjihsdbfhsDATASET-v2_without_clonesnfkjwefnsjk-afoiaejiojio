//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define CAT_WORDS 10

// Holds English to Cat Language translation mappings
const char* englishWords[CAT_WORDS] = {
    "hello", "food", "cat", "play", "sleep", "love", "human", "jump", "chase", "meow"
};

const char* catWords[CAT_WORDS] = {
    "mewow", "nom nom", "feline", "paw-yay", "snoozle", "purrfect", "hissmaan", "leap", "pounce", "meow"
};

// Function prototypes
void translateToCat(const char* input);
void toLowerCase(char* str);
void displayTranslatedPhrase(const char* translated);

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a phrase in English to get it translated to Cat Language.\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("\nEnter phrase: ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove the newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Have a purrfect day!\n");
            break;
        }

        translateToCat(input);
    }

    return 0;
}

void translateToCat(const char* input) {
    char translated[MAX_INPUT] = "";
    char temp[MAX_INPUT];
    strcpy(temp, input);
    
    // Convert input to lowercase for matching
    toLowerCase(temp);

    // Check and replace words
    char* token = strtok(temp, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < CAT_WORDS; i++) {
            if (strcmp(token, englishWords[i]) == 0) {
                strcat(translated, catWords[i]);
                strcat(translated, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(translated, token);
            strcat(translated, " ");
        }
        token = strtok(NULL, " ");
    }

    displayTranslatedPhrase(translated);
}

void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void displayTranslatedPhrase(const char* translated) {
    printf("Cat Language Translation: %s\n", translated);
}