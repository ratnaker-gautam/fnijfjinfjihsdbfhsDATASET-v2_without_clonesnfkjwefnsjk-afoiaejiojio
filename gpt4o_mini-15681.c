//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

void extract_metadata(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Oops! Can't seem to find the file %s. Make sure it exists!\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0, word_count = 0, char_count = 0;
    int longest_word_length = 0;

    printf("Yay! Let's start extracting some metadata from %s...\n", filename);
    while (fgets(line, sizeof(line), file)) {
        line_count++;
        char *token = strtok(line, " \t\n");
        
        while (token != NULL) {
            word_count++;
            char_count += strlen(token);
            if (strlen(token) > longest_word_length) {
                longest_word_length = strlen(token);
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
    
    printf("\nHere's what I've found for you:\n");
    printf("Total Lines: %d\n", line_count);
    printf("Total Words: %d\n", word_count);
    printf("Total Characters: %d\n", char_count);
    printf("Length of the Longest Word: %d\n", longest_word_length);
    
    if (line_count > 0) {
        printf("Metadata extraction is complete! What a ride!\n");
    }
}

int main() {
    char filename[MAX_WORD_LENGTH];

    printf("Welcome to the Metadata Extractor! 🚀\n");
    printf("Please enter the name of the text file (with extension) you'd like to analyze: ");
    
    if (fgets(filename, sizeof(filename), stdin)) {
        // Remove the newline character from the filename
        size_t len = strlen(filename);
        if (len > 0 && filename[len - 1] == '\n') {
            filename[len - 1] = '\0';
        }
        
        extract_metadata(filename);
    } else {
        fprintf(stderr, "Hmm, I didn't catch that. Please try again!\n");
    }

    return 0;
}