//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Futuristic Cat Language Translator
#define MAX_INPUT_LENGTH 256
#define MAX_CATSPEAK_LENGTH 512

// Struct for Cat Vocabulary
typedef struct {
    char *english;
    char *catLanguage;
} CatDictionary;

// Cat phrases in human and cat language
CatDictionary catDict[] = {
    {"hello", "meow"},
    {"friend", "purr"},
    {"food", "mowmow"},
    {"fun", "hiss"},
    {"play", "paw"},
    {"sleep", "zzzz"},
    {"goodbye", "meowp"},
    {"yes", "purrpurr"},
    {"no", "hisss"},
    {"love", "purrrrr"}
};

int catDictSize = sizeof(catDict) / sizeof(catDict[0]);

// Function to convert input string to lowercase
void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++){
        str[i] = tolower(str[i]);
    }
}

// Function to translate an English phrase to Cat Language
void translateToCat(char *input, char *output) {
    char *token = strtok(input, " ");
    int first = 1;

    strcpy(output, "Cat says: ");

    while (token != NULL) {
        int found = 0;

        for (int i = 0; i < catDictSize; i++) {
            if (strcmp(token, catDict[i].english) == 0) {
                found = 1;
                if (!first) strcat(output, " ");
                strcat(output, catDict[i].catLanguage);
                first = 0;
                break;
            }
        }

        if (!found) {
            if (!first) strcat(output, " ");
            strcat(output, token); // Leave unknown words as is
        }

        token = strtok(NULL, " ");
    }
}

// Function to display the translator interface
void displayInterface() {
    printf("=== Futuristic Cat Language Translator ===\n");
    printf("Enter an English phrase to translate it to Cat Language.\n");
    printf("Type 'exit' to quit the translator.\n");
    printf("===========================================\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_CATSPEAK_LENGTH];

    displayInterface();

    while (1) {
        printf("You: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Robot Cat: Goodbye, human!\n");
            break; // Exit the loop on "exit" command
        }

        toLowerCase(input);
        
        translateToCat(input, output);
        printf("%s\n", output); // Display translated phrase
    }

    return 0;
}