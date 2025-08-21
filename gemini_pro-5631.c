//GEMINI-pro DATASET v1.0 Category: File handling ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a line in the file
#define MAX_LINE_SIZE 1024

// Define the maximum number of lines in the file
#define MAX_NUM_LINES 1000

// Define the maximum length of a word in the file
#define MAX_WORD_LENGTH 32

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the structure of a line
typedef struct {
    char line[MAX_LINE_SIZE];
    int num_words;
    Word words[MAX_NUM_LINES];
} Line;

// Define the structure of a file
typedef struct {
    char filename[MAX_LINE_SIZE];
    int num_lines;
    Line lines[MAX_NUM_LINES];
} File;

// Function to read a file into a data structure
File* read_file(char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Create a new file data structure
    File *file = malloc(sizeof(File));
    if (file == NULL) {
        perror("Error allocating memory for file");
        fclose(fp);
        return NULL;
    }

    // Read the file line by line
    char line[MAX_LINE_SIZE];
    int num_lines = 0;
    while (fgets(line, MAX_LINE_SIZE, fp) != NULL) {
        // Create a new line data structure
        Line *line_data = malloc(sizeof(Line));
        if (line_data == NULL) {
            perror("Error allocating memory for line");
            fclose(fp);
            free(file);
            return NULL;
        }

        // Copy the line into the line data structure
        strcpy(line_data->line, line);

        // Tokenize the line into words
        char *words[MAX_NUM_LINES];
        int num_words = 0;
        char *word = strtok(line, " ");
        while (word != NULL) {
            // Copy the word into the words array
            words[num_words] = malloc(strlen(word) + 1);
            strcpy(words[num_words], word);

            // Increment the number of words
            num_words++;

            // Get the next word
            word = strtok(NULL, " ");
        }

        // Copy the words into the line data structure
        line_data->num_words = num_words;
        for (int i = 0; i < num_words; i++) {
            strcpy(line_data->words[i].word, words[i]);
            line_data->words[i].count = 1;
        }

        // Increment the number of lines
        num_lines++;

        // Add the line data structure to the file data structure
        file->lines[num_lines] = *line_data;
    }

    // Close the file
    fclose(fp);

    // Set the number of lines in the file data structure
    file->num_lines = num_lines;

    // Return the file data structure
    return file;
}

// Function to print a file data structure
void print_file(File *file) {
    // Print the file name
    printf("File: %s\n", file->filename);

    // Print the number of lines in the file
    printf("Number of lines: %d\n", file->num_lines);

    // Print the lines in the file
    for (int i = 0; i < file->num_lines; i++) {
        // Print the line number
        printf("Line %d: %s", i + 1, file->lines[i].line);

        // Print the number of words in the line
        printf("Number of words: %d\n", file->lines[i].num_words);

        // Print the words in the line
        for (int j = 0; j < file->lines[i].num_words; j++) {
            printf("Word %d: %s (%d)\n", j + 1, file->lines[i].words[j].word, file->lines[i].words[j].count);
        }
    }
}

// Function to free the memory allocated for a file data structure
void free_file(File *file) {
    // Free the memory allocated for the lines in the file
    for (int i = 0; i < file->num_lines; i++) {
        // Free the memory allocated for the words in the line
        for (int j = 0; j < file->lines[i].num_words; j++) {
            free(file->lines[i].words[j].word);
        }

        // Free the memory allocated for the line
        free(&file->lines[i]);
    }

    // Free the memory allocated for the file
    free(file);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Read the file into a data structure
    File *file = read_file(argv[1]);
    if (file == NULL) {
        return 1;
    }

    // Print the file data structure
    print_file(file);

    // Free the memory allocated for the file data structure
    free_file(file);

    return 0;
}