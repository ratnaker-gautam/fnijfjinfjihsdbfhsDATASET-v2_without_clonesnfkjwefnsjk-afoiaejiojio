//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for maximum line length and maximum number of lines
#define MAX_LINE_LENGTH 256
#define MAX_LINES 100

// Function to read lines from a text file
int read_lines(const char *filename, char lines[MAX_LINES][MAX_LINE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    int count = 0;
    while (count < MAX_LINES && fgets(lines[count], MAX_LINE_LENGTH, file)) {
        // Remove the newline character
        lines[count][strcspn(lines[count], "\n")] = '\0';
        count++;
    }

    fclose(file);
    return count;
}

// Function to count words in a given line
int count_words(const char *line) {
    int count = 0;
    char *token;
    char *line_copy = strdup(line); // Duplicate line for tokenization
    token = strtok(line_copy, " ");

    while (token) {
        count++;
        token = strtok(NULL, " ");
    }

    free(line_copy); // Free the duplicated string
    return count;
}

// Function to count characters in a given line
int count_characters(const char *line) {
    return strlen(line);
}

// Function to analyze text data
void analyze_text(char lines[MAX_LINES][MAX_LINE_LENGTH], int total_lines) {
    int total_words = 0;
    int total_characters = 0;

    printf("Text Analysis Results:\n");
    printf("----------------------\n");
    for (int i = 0; i < total_lines; i++) {
        int word_count = count_words(lines[i]);
        int char_count = count_characters(lines[i]);
        total_words += word_count;
        total_characters += char_count;

        printf("Line %d: %d words, %d characters\n", i + 1, word_count, char_count);
    }

    printf("\nTotal: %d lines, %d words, %d characters\n", total_lines, total_words, total_characters);
}

// Function to extract unique words from the text
void extract_unique_words(char lines[MAX_LINES][MAX_LINE_LENGTH], int total_lines) {
    char *unique_words[MAX_LINES * MAX_LINE_LENGTH];
    int unique_count = 0;

    for (int i = 0; i < total_lines; i++) {
        char *token;
        char *line_copy = strdup(lines[i]);
        token = strtok(line_copy, " ");
        
        while (token) {
            int found = 0;
            // Check if the word is already in the unique list
            for (int j = 0; j < unique_count; j++) {
                if (strcmp(unique_words[j], token) == 0) {
                    found = 1;
                    break;
                }
            }

            // If not found, add it to the unique list
            if (!found) {
                unique_words[unique_count++] = strdup(token);
            }
            token = strtok(NULL, " ");
        }
        free(line_copy);
    }

    printf("\nUnique Words:\n");
    for (int i = 0; i < unique_count; i++) {
        printf("%s\n", unique_words[i]);
        free(unique_words[i]); // Free the duplicated strings
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int total_lines = read_lines(argv[1], lines);
    
    if (total_lines < 0) {
        return 1;
    }

    analyze_text(lines, total_lines);
    extract_unique_words(lines, total_lines);

    return 0;
}