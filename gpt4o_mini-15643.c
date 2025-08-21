//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

// Translation dictionary for English to Cat Language
const char *cat_dictionary[][2] = {
    {"hello", "meow"},
    {"goodbye", "purr"},
    {"please", "paw"},
    {"thank you", "mew"},
    {"yes", "meowmeow"},
    {"no", "hiss"},
    {"cat", "kitten"},
    {"dog", "bark"},
    {"friend", "feline"},
    {"food", "nibbles"},
    {"water", "wetpaw"},
};

// Function to translate a word from English to Cat Language
const char* translate(const char *word) {
    for (int i = 0; i < sizeof(cat_dictionary) / sizeof(cat_dictionary[0]); i++) {
        if (strcmp(word, cat_dictionary[i][0]) == 0) {
            return cat_dictionary[i][1];
        }
    }
    return word;  // Not found, return the original word
}

// Function to translate a line of text
void translate_line(char *line) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        // Remove punctuation for accurate translation
        char *cleaned_token = token;
        while (ispunct(*cleaned_token)) cleaned_token++;
        // Translate and print
        printf("%s ", translate(cleaned_token));
        token = strtok(NULL, " ");
    }
    printf("\n"); // Newline after each translated line
}

int main(int argc, char *argv[]) {
    // Check if file input is provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the input file
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    // Process each line of the file
    while (fgets(line, sizeof(line), file)) {
        translate_line(line);
    }

    // Close the file
    fclose(file);
    return EXIT_SUCCESS;
}