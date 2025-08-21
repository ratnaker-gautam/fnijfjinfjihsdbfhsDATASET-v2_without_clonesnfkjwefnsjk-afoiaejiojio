//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count words, lines, and characters in a file
void extract_metadata(const char *filename, int *line_count, int *word_count, int *char_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Oh no! Could not open the file %s. Please check if the file exists.\n", filename);
        exit(EXIT_FAILURE);
    }

    char c;
    int in_word = 0;
    
    *line_count = 0;
    *word_count = 0;
    *char_count = 0;

    while ((c = fgetc(file)) != EOF) {
        (*char_count)++;

        if (c == '\n') {
            (*line_count)++;
        }
        
        if (c == ' ' || c == '\n' || c == '\t') {
            if (in_word) {
                in_word = 0;
                (*word_count)++;
            }
        } else {
            in_word = 1;
        }
    }
    
    // Account for last word if the file does not end with a delimiter
    if (in_word) {
        (*word_count)++;
    }

    // If the file has no lines, but had characters, account for that
    if (*char_count > 0 && *line_count == 0) {
        (*line_count)++;
    }

    fclose(file);
}

void print_metadata(const char *filename) {
    int lines, words, chars;
    extract_metadata(filename, &lines, &words, &chars);

    printf("🌟 Metadata for the file: %s 🌟\n", filename);
    printf("---------------------------------------------------\n");
    printf("Total lines:   %d\n", lines);
    printf("Total words:   %d\n", words);
    printf("Total chars:   %d\n", chars);
    printf("---------------------------------------------------\n");
    printf("📚 Isn't that fun? Happy coding! 🎉\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("😊 Welcome to the Metadata Extractor! 😊\n");
        printf("Please provide exactly one filename as an argument.\n");
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    print_metadata(argv[1]);

    return EXIT_SUCCESS;
}