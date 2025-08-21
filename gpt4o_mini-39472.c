//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024

// Function to count words in the given string
int count_words(const char *str) {
    int in_word = 0;
    int word_count = 0;

    while (*str) {
        // Check if the current character is a space or special character
        if (isspace(*str)) {
            in_word = 0; // We are not in a word
        } else if (!in_word) {
            in_word = 1; // We just found a word
            word_count++; // Increment the word count
        }
        str++;
    }
    return word_count;
}

// Function to count lines in the given file
int count_lines(FILE *file) {
    int line_count = 0;
    char buffer[MAX_BUFFER];

    while (fgets(buffer, MAX_BUFFER, file)) {
        line_count++;
    }
    return line_count;
}

// Function to count characters in the given string
int count_characters(const char *str) {
    return strlen(str);
}

// Function to display the results
void display_results(int lines, int words, int characters) {
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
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

    int total_lines = count_lines(file);
    rewind(file); // Reset file pointer to beginning

    char buffer[MAX_BUFFER];
    int total_words = 0;
    int total_characters = 0;

    // Counting words and characters
    while (fgets(buffer, MAX_BUFFER, file)) {
        total_words += count_words(buffer);
        total_characters += count_characters(buffer);
    }

    fclose(file); // Close the file

    // Display the results
    display_results(total_lines, total_words, total_characters);

    return EXIT_SUCCESS;
}