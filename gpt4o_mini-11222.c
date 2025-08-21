//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TRANSLATIONS 10
#define BUFFER_SIZE 100

// Function prototypes
void display_menu();
void translate_to_cat_language(const char *input, char *output);
void clear_buffer();

int main() {
    char input[BUFFER_SIZE];
    char translation[BUFFER_SIZE];
    char choice;
    
    printf("Welcome to the Cat Language Translator!\n");
    
    do {
        display_menu();
        
        printf("Enter a phrase in English: ");
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        
        if (strcmp(input, "exit") == 0) {
            break; // Exit the translator
        }

        translate_to_cat_language(input, translation);
        printf("In Cat Language: %s\n", translation);
        
        printf("Would you like to translate another phrase? (y/n): ");
        choice = getchar();
        clear_buffer(); // Clear the input buffer for next iteration

    } while (choice == 'y' || choice == 'Y');
    
    printf("Thank you for using the Cat Language Translator! Meow!\n");
    
    return 0;
}

void display_menu() {
    printf("---------------------------------------------------\n");
    printf("Cat Language Translator Menu\n");
    printf("1. Translate a phrase to Cat Language\n");
    printf("2. Type 'exit' to quit\n");
    printf("---------------------------------------------------\n");
}

void translate_to_cat_language(const char *input, char *output) {
    // Simple translation logic; can be expanded with more phrases and translations
    strcpy(output, "");
    int i = 0;
    char *words[MAX_TRANSLATIONS];

    // Tokenize input into words
    char *token = strtok(input, " ");
    while (token != NULL && i < MAX_TRANSLATIONS) {
        words[i++] = token;
        token = strtok(NULL, " ");
    }

    // Translate each word into Cat Language
    for (int j = 0; j < i; j++) {
        if (strcmp(words[j], "cat") == 0) {
            strcat(output, "meow ");
        } else if (strcmp(words[j], "hello") == 0) {
            strcat(output, "purr ");
        } else if (strcmp(words[j], "friend") == 0) {
            strcat(output, "hiss ");
        } else if (strcmp(words[j], "food") == 0) {
            strcat(output, "nom-nom ");
        } else if (strcmp(words[j], "love") == 0) {
            strcat(output, "purr-purr ");
        } else {
            // If a word does not exist in our vocabulary, just repeat it in Cat Language style
            strcat(output, "meow-");
            strcat(output, words[j]);
            strcat(output, " ");
        }
    }
    
    // Trim trailing space
    output[strcspn(output, " ")] = 0;
}

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}