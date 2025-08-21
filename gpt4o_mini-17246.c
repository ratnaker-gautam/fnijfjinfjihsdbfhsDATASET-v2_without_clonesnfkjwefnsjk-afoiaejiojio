//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to check if a character is a word delimiter
int is_delimiter(char c) {
    return isspace(c) || ispunct(c);
}

// Function to count the words in a file
int count_words_in_file(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int word_count = 0;
    int in_word = 0;

    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; line[i]; i++) {
            if (!is_delimiter(line[i])) {
                if (!in_word) {
                    in_word = 1; // We are in a word
                    word_count++;
                }
            } else {
                in_word = 0; // We are in a delimiter
            }
        }
    }

    return word_count;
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

    int total_words = count_words_in_file(file);
    fclose(file);

    printf("Total number of words in '%s': %d\n", argv[1], total_words);
    return EXIT_SUCCESS;
}