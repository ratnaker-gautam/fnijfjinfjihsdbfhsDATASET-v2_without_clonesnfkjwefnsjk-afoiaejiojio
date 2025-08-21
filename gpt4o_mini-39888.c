//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void count_elements(FILE *file, long *word_count, long *line_count, long *char_count) {
    char ch;
    int in_word = 0;

    *word_count = 0;
    *line_count = 0;
    *char_count = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*char_count)++;

        if (ch == '\n') {
            (*line_count)++;
        }

        if (isspace(ch)) {
            in_word = 0;  // If it's a space character, we're not in a word
        } else {
            if (!in_word) {
                in_word = 1;  // We found the start of a new word
                (*word_count)++;
            }
        }
    }
}

void print_statistics(long word_count, long line_count, long char_count) {
    printf("=====================================\n");
    printf("         Word Count Statistics      \n");
    printf("=====================================\n");
    printf("Total Words:     %ld\n", word_count);
    printf("Total Lines:     %ld\n", line_count);
    printf("Total Characters: %ld\n", char_count);
    printf("=====================================\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    long word_count = 0;
    long line_count = 0;
    long char_count = 0;

    count_elements(file, &word_count, &line_count, &char_count);
    fclose(file);
    
    print_statistics(word_count, line_count, char_count);

    return EXIT_SUCCESS;
}