//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define DICTIONARY_SIZE 10

typedef struct {
    char *english;
    char *catLang;
} Translation;

const Translation dictionary[DICTIONARY_SIZE] = {
    {"hello", "meow"},
    {"friend", "furry"},
    {"food", "fish"},
    {"cat", "purr"},
    {"dog", "bark"},
    {"happy", "playful"},
    {"sleep", "nap"},
    {"run", "chase"},
    {"play", "pounce"},
    {"love", "snuggle"}
};

// Function to check and translate a word
char* translate_word(const char *word) {
    for (size_t i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            return dictionary[i].catLang;
        }
    }
    return (char *)word;  // Return the word as is if not found
}

// Function to translate a line of text
void translate_line(const char *line, FILE *output_file) {
    char *token;
    char line_copy[MAX_LINE_LENGTH];
    strcpy(line_copy, line);

    token = strtok(line_copy, " ");
    while (token != NULL) {
        char *translated_word = translate_word(token);
        fprintf(output_file, "%s ", translated_word);
        token = strtok(NULL, " ");
    }
    fprintf(output_file, "\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    
    // Start reading lines from the input file
    while (fgets(line, sizeof(line), input_file)) {
        translate_line(line, output_file);
    }

    fclose(input_file);
    fclose(output_file);
    
    printf("Translation complete! Check the output file.\n");
    return EXIT_SUCCESS;
}