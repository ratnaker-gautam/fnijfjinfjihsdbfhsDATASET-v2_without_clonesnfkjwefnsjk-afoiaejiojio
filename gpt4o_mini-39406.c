//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void count_words_lines_chars(FILE *file, long *word_count, long *line_count, long *char_count) {
    int c, prev_char = ' ';
    *word_count = *line_count = *char_count = 0;

    while ((c = fgetc(file)) != EOF) {
        (*char_count)++;
        
        if (c == '\n') {
            (*line_count)++;
        }
        
        if (isspace(c)) {
            if (!isspace(prev_char)) {
                (*word_count)++;
            }
        }
        
        prev_char = c;
    }
    
    // If the last character is not a whitespace, count the last word
    if (!isspace(prev_char) && prev_char != '\n' && prev_char != EOF) {
        (*word_count)++;
    }
}

void display_counts(char *filename, long words, long lines, long chars) {
    printf("File: %s\n", filename);
    printf("Words: %ld\n", words);
    printf("Lines: %ld\n", lines);
    printf("Characters: %ld\n", chars);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    long word_count, line_count, char_count;
    count_words_lines_chars(file, &word_count, &line_count, &char_count);
    fclose(file);

    display_counts(argv[1], word_count, line_count, char_count);

    return EXIT_SUCCESS;
}