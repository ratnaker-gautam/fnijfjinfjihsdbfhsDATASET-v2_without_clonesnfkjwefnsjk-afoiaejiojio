//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Function declarations */
int is_word_char(char c);
int count_words(const char *filename);
void print_word_count(const char *filename, int count);

int main(int argc, char *argv[]) {
    /* Command line argument handling */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Filename passed as argument */
    const char *filename = argv[1];
    
    int word_count = count_words(filename);

    /* Print the word count */
    print_word_count(filename, word_count);

    return EXIT_SUCCESS;
}

/* A function to determine if a character is a word character */
int is_word_char(char c) {
    return isalpha(c) || c == '\'';  // Include apostrophes for words like "it's"
}

/* Function to count the number of words in a file */
int count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    int state = 0; // 0: outside word, 1: inside word
    int word_count = 0;
    char c;

    /* Read through the file character by character */
    while ((c = fgetc(file)) != EOF) {
        if (is_word_char(c)) {
            if (state == 0) {
                // We found the start of a new word
                state = 1;
                word_count++;
            }
        } else {
            // We are now outside of a word
            state = 0;
        }
    }

    /* Close the file */
    fclose(file);
    return word_count;
}

/* Function to print the count of words */
void print_word_count(const char *filename, int count) {
    if (count < 0) {
        fprintf(stderr, "Could not count words in the file: %s\n", filename);
    } else {
        printf("The file '%s' contains %d word%s.\n", filename, count, (count == 1 ? "" : "s"));
    }
}