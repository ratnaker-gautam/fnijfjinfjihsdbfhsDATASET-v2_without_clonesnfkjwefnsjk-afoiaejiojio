//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_BUFFER 1024

// Function to count words in a buffer
int count_words(const char *buffer) {
    int in_word = 0, word_count = 0;
    while (*buffer) {
        if (isspace((unsigned char)*buffer)) {
            in_word = 0;
        } else if (in_word == 0) {
            in_word = 1;
            word_count++;
        }
        buffer++;
    }
    return word_count;
}

// Function to count lines in a file
int count_lines(FILE *file) {
    int lines = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            lines++;
        }
    }
    // Close the file and rewind for later use
    rewind(file);
    return lines;
}

// Function to count characters in a file
int count_characters(FILE *file) {
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    return (int)size;
}

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <filename>\n", prog_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char buffer[MAX_BUFFER];
    int total_words = 0, total_lines = 0, total_characters = 0;

    // Count lines first
    total_lines = count_lines(file);

    // Count characters
    total_characters = count_characters(file);
    
    // Now read the file line by line to count words
    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        total_words += count_words(buffer);
    }

    fclose(file);

    // Printing the results
    printf("File: %s\n", argv[1]);
    printf("Lines: %d\n", total_lines);
    printf("Words: %d\n", total_words);
    printf("Characters: %d\n", total_characters);

    return EXIT_SUCCESS;
}