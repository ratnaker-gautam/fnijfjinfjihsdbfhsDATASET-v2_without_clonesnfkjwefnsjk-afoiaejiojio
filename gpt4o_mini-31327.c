//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a line
int count_words(const char *line) {
    int in_word = 0;
    int word_count = 0;
    char current_char;

    // Iterate through each character of the line
    while ((current_char = *line++) != '\0') {
        // Check if the character is a space or punctuation
        if (isspace(current_char) || ispunct(current_char)) {
            if (in_word) {
                in_word = 0; // End of a word
            }
        } else {
            if (!in_word) {
                in_word = 1; // Start of a new word
                word_count++;
            }
        }
    }
    return word_count; // Return the total word count
}

// Function to handle file reading and counting
void count_words_in_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    
    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        total_words += count_words(line);
    }
    
    fclose(file);
    printf("Total word count in '%s': %d\n", filename, total_words);
}

// Main function to interact with the user
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Loop through each file passed as argument
    for (int i = 1; i < argc; i++) {
        printf("Processing file: %s\n", argv[i]);
        count_words_in_file(argv[i]);
    }

    return 0;
}