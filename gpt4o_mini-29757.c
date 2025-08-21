//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256
#define MAX_OUTPUT_SIZE 512

// Configurable settings
#define TRANSLATE_C_TO_CAT 1
#define TRANSLATE_CAT_TO_C 2
#define TRANSLATION_MODE TRANSLATE_C_TO_CAT

// Structure to hold translations
typedef struct {
    char *english;
    char *cat;
} Translation;

// Function to translate C-like syntax to Cat Language
void translate_C_to_Cat(const char *input, char *output) {
    Translation translations[] = {
        {"Hello", "Meow"},
        {"World", "Purr"},
        {"if", "pounce"},
        {"else", "whiskers"},
        {"for", "feline"},
        {"int", "paw"},
        {"return", "scratch"},
        {"printf", "meowPrint"},
        {"void", "emptyPaw"},
        {"main", "catnip"}
    };
  
    int translationCount = sizeof(translations) / sizeof(translations[0]);
    strcpy(output, input);

    for (int i = 0; i < translationCount; i++) {
        char *pos = strstr(output, translations[i].english);
        while (pos) {
            // Replace the found string
            char temp[MAX_OUTPUT_SIZE];
            strncpy(temp, output, pos - output);
            temp[pos - output] = '\0';
            strcat(temp, translations[i].cat);
            strcat(temp, pos + strlen(translations[i].english));
            strcpy(output, temp);
            pos = strstr(output, translations[i].english);
        }
    }
}

// Function to translate Cat Language to C-like syntax
void translate_Cat_to_C(const char *input, char *output) {
    Translation translations[] = {
        {"Meow", "Hello"},
        {"Purr", "World"},
        {"pounce", "if"},
        {"whiskers", "else"},
        {"feline", "for"},
        {"paw", "int"},
        {"scratch", "return"},
        {"meowPrint", "printf"},
        {"emptyPaw", "void"},
        {"catnip", "main"}
    };

    int translationCount = sizeof(translations) / sizeof(translations[0]);
    strcpy(output, input);

    for (int i = 0; i < translationCount; i++) {
        char *pos = strstr(output, translations[i].cat);
        while (pos) {
            // Replace the found string
            char temp[MAX_OUTPUT_SIZE];
            strncpy(temp, output, pos - output);
            temp[pos - output] = '\0';
            strcat(temp, translations[i].english);
            strcat(temp, pos + strlen(translations[i].cat));
            strcpy(output, temp);
            pos = strstr(output, translations[i].cat);
        }
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];

    printf("Welcome to the C-Cat Language Translator!\n");
    printf("Enter your code (max %d characters):\n", MAX_INPUT_SIZE - 1);
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove the newline character

    #if TRANSLATION_MODE == TRANSLATE_C_TO_CAT
        translate_C_to_Cat(input, output);
        printf("Translated to Cat Language:\n%s\n", output);
    #elif TRANSLATION_MODE == TRANSLATE_CAT_TO_C
        translate_Cat_to_C(input, output);
        printf("Translated to C Language:\n%s\n", output);
    #else
        printf("Unknown translation mode.\n");
    #endif

    return 0;
}