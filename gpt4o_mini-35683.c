//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 32
#define CAT_LANG_WORDS 10

// Translation table for Cat Language
const char *cat_language[CAT_LANG_WORDS][2] = {
    {"hello", "meow"},
    {"friend", "purr"},
    {"food", "munch"},
    {"water", "splash"},
    {"sleep", "zzz"},
    {"play", "paw"},
    {"angry", "hiss"},
    {"happy", "tail_wave"},
    {"run", "zoom"},
    {"yes", "purrs"}
};

// Function to translate words to Cat Language
void translate_to_cat_language(char *input, char *output) {
    char *token = strtok(input, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < CAT_LANG_WORDS; i++) {
            if (strcmp(token, cat_language[i][0]) == 0) {
                strcat(output, cat_language[i][1]);
                strcat(output, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(output, token);
            strcat(output, " "); // Keep the original word if not translated
        }
        token = strtok(NULL, " ");
    }
}

// Function to read user input
void get_user_input(char *input) {
    printf("Enter a sentence to translate to Cat Language (type 'exit' to quit): ");
    fgets(input, MAX_LINE_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

// Main function
int main() {
    char user_input[MAX_LINE_LENGTH];
    char translated_output[MAX_LINE_LENGTH];

    printf("Welcome to the Cat Language Translator! 🐱\n");
    
    while (1) {
        translated_output[0] = '\0'; // Clear previous output
        get_user_input(user_input);

        if (strcmp(user_input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator! Goodbye! 😻\n");
            break; // Exit the loop
        }

        translate_to_cat_language(user_input, translated_output);
        printf("Cat Language Translation: %s\n", translated_output);
    }

    return 0;
}