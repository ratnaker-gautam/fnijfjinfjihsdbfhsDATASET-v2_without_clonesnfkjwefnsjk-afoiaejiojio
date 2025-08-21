//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PHRASE_LENGTH 256
#define MAX_TRANSLATION_LENGTH (MAX_PHRASE_LENGTH * 3)

void to_cat_language(const char *input, char *output) {
    int j = 0;
    
    for (int i = 0; input[i] != '\0'; i++) {
        char c = input[i];

        // Simple transformations to the "Cat Language"
        if (isalpha(c)) {
            // Example translations
            if (c == 'a' || c == 'A') {
                output[j++] = 'm';
                output[j++] = 'e';
                output[j++] = 'o';
                output[j++] = 'w';
            } else if (c == 'e' || c == 'E') {
                output[j++] = 'm';
                output[j++] = 'e';
                output[j++] = 'o';
                output[j++] = 'w';
            } else {
                output[j++] = c;
            }
        } else {
            output[j++] = c; // keep non-alpha characters the same
        }
    }

    // Append 'meow' to the end of the output
    output[j++] = ' ';
    output[j++] = 'm';
    output[j++] = 'e';
    output[j++] = 'o';
    output[j++] = 'w';
    output[j] = '\0'; // Null-terminate the translated output
}

void print_instructions() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter an English phrase to translate into Cat Language.\n");
    printf("Type 'exit' to quit the program.\n");
    printf("--------------------------------------------------\n");
}

int main() {
    char input[MAX_PHRASE_LENGTH];
    char translation[MAX_TRANSLATION_LENGTH];

    print_instructions();

    while (1) {
        printf("Enter phrase: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the trailing newline, if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Goodbye!\n");
            break;
        }

        to_cat_language(input, translation);

        printf("Cat Language Translation: %s\n", translation);
    }

    return 0;
}