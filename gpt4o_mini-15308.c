//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count the characters, words, and lines in a given text
void count_text(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int c, lines = 0, words = 0, characters = 0;
    int in_word = 0; // Flag to indicate if we are in a word

    // Open the file for reading
    if (filename != NULL) {
        file = fopen(filename, "r");
        if (file == NULL) {
            perror("Error opening file");
            return;
        }
    } else {
        file = stdin; // Read from standard input if no file is given
    }

    // Read each line from the file until end of file
    while (fgets(line, sizeof(line), file)) {
        lines++; // Increment line count
        
        // Process each character in the line
        for (int i = 0; line[i] != '\0'; i++) {
            c = line[i];
            characters++; // Count every character
            
            // Check for word boundaries
            if (isspace(c) || ispunct(c)) {
                if (in_word) {
                    in_word = 0; // End of a word
                }
            } else {
                if (!in_word) {
                    in_word = 1; // Start of a new word
                    words++; // Increment word count
                }
            }
        }
    }

    // Close the file if it was opened
    if (file != stdin) {
        fclose(file);
    }

    // Display the counts
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
}

int main(int argc, char *argv[]) {
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [file]\n", argv[0]);
        return 1; // Exit if too many arguments are provided
    }

    const char *filename = (argc == 2) ? argv[1] : NULL;

    count_text(filename); // Call function to count text

    return 0; // Successful termination
}