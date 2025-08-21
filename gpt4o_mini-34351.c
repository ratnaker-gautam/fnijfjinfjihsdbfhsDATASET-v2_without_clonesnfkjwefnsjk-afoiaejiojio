//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function declarations
void meowify(const char *input, char *output);
void to_uppercase(char *str);
void add_feline_touch(char *str);
void print_cat_translation(const char *translation);

// Main program
int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("You type in English, and we 'meowify' it for you!\n");
    printf("Please enter a sentence (or type 'exit' to leave):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Purrfectly fine! See you next time!\n");
            break;
        }

        meowify(input, output);
        print_cat_translation(output);
    }

    return 0;
}

// Function to "meowify" the text
void meowify(const char *input, char *output) {
    int i, j = 0;

    // Translating to Cat Language by replacing certain words and adjusting the grammar
    for (i = 0; input[i] != '\0'; ++i) {
        if (strncmp(&input[i], "hello", 5) == 0) {
            output[j++] = 'm';
            output[j++] = 'e';
            output[j++] = 'o';
            output[j++] = 'w';
            i += 4; // move past 'hello'
        } else if (strncmp(&input[i], "cat", 3) == 0) {
            output[j++] = 'm';
            output[j++] = 'e';
            output[j++] = 'o';
            output[j++] = 'w';
            output[j++] = '!';
            i += 2; // move past 'cat'
        } else {
            output[j++] = input[i]; // keep the original character
        }
    }
    
    output[j] = '\0';
    
    // Adding some special feline touches
    add_feline_touch(output);
}

// Function to convert a string to uppercase (for drama!)
void to_uppercase(char *str) {
    while (*str) {
        *str = toupper((unsigned char) *str);
        str++;
    }
}

// Adding some silly cat touches to the output
void add_feline_touch(char *str) {
    int len = strlen(str);
    // Making the translation more fun (you can also add random meows)
    if (len > 0) {
        strcat(str, " MEOW!");
    }
    // Transforming it into a dramatic uppercase
    to_uppercase(str);
}

// Function to print the cat's translation
void print_cat_translation(const char *translation) {
    printf("Cat Language Translation: %s\n", translation);
    printf("Paw-some! Let's meow together!\n\n");
}