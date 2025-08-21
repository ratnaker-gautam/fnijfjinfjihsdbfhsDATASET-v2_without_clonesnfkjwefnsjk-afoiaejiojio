//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINES 10000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Read a file into a 2D array of strings
char **read_file(char *filename, int *num_lines, int *num_words) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Get the number of lines in the file
    *num_lines = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        (*num_lines)++;
    }

    // Allocate memory for the 2D array of strings
    char **data = malloc(*num_lines * sizeof(char *));
    for (int i = 0; i < *num_lines; i++) {
        data[i] = malloc(MAX_WORD_LENGTH * sizeof(char));
    }

    // Read the file into the 2D array of strings
    rewind(fp);
    int line_index = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Get the number of words in the line
        *num_words = 0;
        char *word = strtok(line, " ");
        while (word != NULL) {
            (*num_words)++;
            word = strtok(NULL, " ");
        }

        // Store the words in the 2D array of strings
        word = strtok(line, " ");
        int word_index = 0;
        while (word != NULL) {
            strcpy(data[line_index][word_index], word);
            word_index++;
            word = strtok(NULL, " ");
        }

        line_index++;
    }

    // Close the file
    fclose(fp);

    return data;
}

// Free the memory allocated for the 2D array of strings
void free_data(char **data, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        free(data[i]);
    }
    free(data);
}

// Print the 2D array of strings
void print_data(char **data, int num_lines, int num_words) {
    for (int i = 0; i < num_lines; i++) {
        for (int j = 0; j < num_words; j++) {
            printf("%s ", data[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Read the file into a 2D array of strings
    int num_lines, num_words;
    char **data = read_file(argv[1], &num_lines, &num_words);
    if (data == NULL) {
        return 1;
    }

    // Print the 2D array of strings
    print_data(data, num_lines, num_words);

    // Free the memory allocated for the 2D array of strings
    free_data(data, num_lines);

    return 0;
}