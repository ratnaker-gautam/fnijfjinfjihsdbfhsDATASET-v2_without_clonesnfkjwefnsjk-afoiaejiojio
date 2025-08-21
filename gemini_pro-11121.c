//GEMINI-pro DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of characters in a line
#define MAX_LINE_LENGTH 1024

// Define the maximum number of lines in a file
#define MAX_LINES 1000

// Define the maximum number of words in a line
#define MAX_WORDS 100

// Define the maximum number of characters in a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of characters in a filename
#define MAX_FILENAME_LENGTH 100

// Define the maximum number of files to be processed
#define MAX_FILES 10

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the structure of a line
typedef struct {
    char line[MAX_LINE_LENGTH];
    int word_count;
    Word words[MAX_WORDS];
} Line;

// Define the structure of a file
typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    int line_count;
    Line lines[MAX_LINES];
} File;

// Define the structure of a corpus
typedef struct {
    int file_count;
    File files[MAX_FILES];
} Corpus;

// Function to read a file into a corpus
int read_file(char *filename, Corpus *corpus) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    // Read the file line by line
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Process the line
        Line *line_ptr = &corpus->files[corpus->file_count].lines[line_count];
        strcpy(line_ptr->line, line);
        line_ptr->word_count = 0;

        // Tokenize the line into words
        char *word = strtok(line, " ");
        while (word != NULL) {
            // Process the word
            Word *word_ptr = &line_ptr->words[line_ptr->word_count];
            strcpy(word_ptr->word, word);
            word_ptr->count = 1;

            // Increment the word count
            line_ptr->word_count++;

            // Get the next word
            word = strtok(NULL, " ");
        }

        // Increment the line count
        line_count++;
    }

    // Close the file
    fclose(file);

    // Set the file count
    corpus->files[corpus->file_count].line_count = line_count;

    // Increment the file count
    corpus->file_count++;

    return 0;
}

// Function to write a corpus to a file
int write_corpus(char *filename, Corpus *corpus) {
    // Open the file
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return -1;
    }

    // Write the corpus to the file
    for (int i = 0; i < corpus->file_count; i++) {
        File *file_ptr = &corpus->files[i];

        fprintf(file, "File: %s\n", file_ptr->filename);
        fprintf(file, "Line count: %d\n", file_ptr->line_count);

        for (int j = 0; j < file_ptr->line_count; j++) {
            Line *line_ptr = &file_ptr->lines[j];

            fprintf(file, "Line: %s\n", line_ptr->line);
            fprintf(file, "Word count: %d\n", line_ptr->word_count);

            for (int k = 0; k < line_ptr->word_count; k++) {
                Word *word_ptr = &line_ptr->words[k];

                fprintf(file, "Word: %s\n", word_ptr->word);
                fprintf(file, "Count: %d\n", word_ptr->count);
            }
        }
    }

    // Close the file
    fclose(file);

    return 0;
}

// Function to main
int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    // Create a corpus
    Corpus corpus;
    corpus.file_count = 0;

    // Read the files into the corpus
    for (int i = 1; i < argc; i++) {
        read_file(argv[i], &corpus);
    }

    // Write the corpus to a file
    write_corpus("corpus.txt", &corpus);

    return 0;
}