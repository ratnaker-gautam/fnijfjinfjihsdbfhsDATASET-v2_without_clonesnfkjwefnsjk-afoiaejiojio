//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    int ch, in_word = 0, word_count = 0, char_count = 0;
    
    printf("Embarking on a word count journey in '%s'...\n", filename);
    while ((ch = fgetc(file)) != EOF) {
        char_count++; // Count characters for curiosity
        
        // Check if the character is a space, newline, or tab
        if (isspace(ch)) {
            if (in_word) {
                in_word = 0; // End of a word
                word_count++;
            }
        } else {
            in_word = 1; // Inside a word
        }
    }
    
    // If we ended while still in a word, count that last word
    if (in_word) {
        word_count++;
    }

    printf("Total words found: %d\n", word_count);
    printf("Characters processed: %d\n", char_count);
    
    fclose(file);
}

void display_help() {
    printf("Welcome to the Curious C Word Count Tool!\n");
    printf("Usage: ./word_count <filename>\n");
    printf("This tool will analyze the provided text file and display the number of words and characters.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_help();
        return 1;
    }

    count_words(argv[1]);
    return 0;
}