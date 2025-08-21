//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void count_words_lines_characters(FILE *file, long *words, long *lines, long *characters) {
    int c, prev_char = ' ';
    *words = *lines = *characters = 0;
    
    while ((c = fgetc(file)) != EOF) {
        (*characters)++;
        
        if (c == '\n') {
            (*lines)++;
        }

        // Check for word boundaries
        if (isspace(c) || c == '\n' || c == '\t') {
            if (!isspace(prev_char) && prev_char != '\n') {
                (*words)++;
            }
        }
        prev_char = c;
    }

    // Check for last word if file does not end in a space
    if (!isspace(prev_char) && prev_char != '\n') {
        (*words)++;
    }
}

void print_usage() {
    printf("Usage: wcount <filename>\n");
    printf("Counts lines, words, and characters in a text file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    long words, lines, characters;
    count_words_lines_characters(file, &words, &lines, &characters);
    
    fclose(file);
    
    printf("File: %s\n", argv[1]);
    printf("Lines: %ld\n", lines);
    printf("Words: %ld\n", words);
    printf("Characters: %ld\n", characters);

    return EXIT_SUCCESS;
}