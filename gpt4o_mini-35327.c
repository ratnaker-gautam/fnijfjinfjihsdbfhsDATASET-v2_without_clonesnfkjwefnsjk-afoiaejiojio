//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Function prototypes
void count_words(const char *filename);
void show_count(int lines, int words, int characters);

int main(int argc, char *argv[]) {
    // A whimsical introduction to our Count Tool
    printf("Welcome to the Magical Word Count Tool!\n");
    printf("Let us embark on a fantastical journey through words...\n");

    // Check if the file name is passed
    if (argc < 2) {
        printf("Oops! Looks like you forgot to provide a file name.\n");
        printf("Usage: %s <file-name>\n", argv[0]);
        return 1;
    }

    // Attempting to count words
    count_words(argv[1]);

    return 0;
}

// The enchanted function that brings back word counts!
void count_words(const char *filename) {
    FILE *file;
    int c, prev_char = ' ', lines = 0, words = 0, characters = 0;

    // Open the file for reading
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ah! The file could not be found. Please check the name and try again.\n");
        return;
    }

    // Read until the end of the file
    while ((c = fgetc(file)) != EOF) {
        characters++; // Count each character
        if (c == '\n') {
            lines++; // Count lines
        }
        
        // Count words if there is a transition from space to non-space
        if (isspace(c) && !isspace(prev_char)) {
            words++;
        }

        prev_char = c; // Keep the last character to check transitions
    }

    // If there was no trailing space, count last word
    if (!isspace(prev_char)) {
        words++;
    }

    fclose(file); // Close the file

    // Celebrate the word count results!
    show_count(lines, words, characters);
}

// Function to display the fabulous counts
void show_count(int lines, int words, int characters) {
    printf("Huzzah! Here's the count:\n");
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
    printf("Thank you for counting with us! Until next time...\n");
}