//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void describe_program() {
    printf("--------------------------------------------------\n");
    printf("Welcome to the Text Processor\n");
    printf("This program reads a text file and analyzes it.\n");
    printf("It counts the number of vowels, consonants, words, and lines.\n");
    printf("--------------------------------------------------\n");
}

void process_text(FILE *file, int *vowel_count, int *consonant_count, int *word_count, int *line_count) {
    char ch;
    *vowel_count = 0;
    *consonant_count = 0;
    *word_count = 0;
    *line_count = 0;
    int in_word = 0;

    while ((ch = fgetc(file)) != EOF) {
        ch = tolower(ch);
        if (isalpha(ch)) {
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                (*vowel_count)++;
            } else {
                (*consonant_count)++;
            }
            in_word = 1;  // In a word
        } else if (isspace(ch)) {
            if (in_word) {
                (*word_count)++;
                in_word = 0;  // Out of a word
            }
            if (ch == '\n') {
                (*line_count)++;
            }
        }
    }
    // Check if we ended in a word
    if (in_word) {
        (*word_count)++;
    }
    // Ensure to count the last line if it doesn't end with a newline
    if (ftell(file) > 0 && (ftell(file) == 1 || ftell(file) != line_count)) {
        (*line_count)++;
    }
}

void print_results(int vowel_count, int consonant_count, int word_count, int line_count) {
    printf("--------------------------------------------------\n");
    printf("Analysis results:\n");
    printf("Vowels: %d\n", vowel_count);
    printf("Consonants: %d\n", consonant_count);
    printf("Words: %d\n", word_count);
    printf("Lines: %d\n", line_count);
    printf("--------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    describe_program();
    
    if (argc < 2) {
        printf("Error: No input file specified.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    int vowel_count, consonant_count, word_count, line_count;
    process_text(file, &vowel_count, &consonant_count, &word_count, &line_count);

    print_results(vowel_count, consonant_count, word_count, line_count);

    fclose(file);
    return 0;
}