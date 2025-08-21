//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_CHARS_PER_LINE 10000

// Function to read text from a file and store it in an array of strings
char **read_text_from_file(char *filename, int *num_lines) {
    // Open the file for reading
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s", filename);
        exit(1);
    }

    // Get the number of lines in the file
    *num_lines = 0;
    char line[MAX_CHARS_PER_LINE];
    while (fgets(line, MAX_CHARS_PER_LINE, fp) != NULL) {
        (*num_lines)++;
    }

    // Allocate memory for the array of strings
    char **lines = malloc(*num_lines * sizeof(char *));
    if (lines == NULL) {
        printf("Error allocating memory for lines");
        exit(1);
    }

    // Read the lines from the file and store them in the array
    rewind(fp);
    int i = 0;
    while (fgets(line, MAX_CHARS_PER_LINE, fp) != NULL) {
        // Allocate memory for the line
        lines[i] = malloc(strlen(line) + 1);
        if (lines[i] == NULL) {
            printf("Error allocating memory for line %d", i);
            exit(1);
        }

        // Copy the line into the array
        strcpy(lines[i], line);

        // Increment the line count
        i++;
    }

    // Close the file
    fclose(fp);

    // Return the array of strings
    return lines;
}

// Function to free the memory allocated for the array of strings
void free_text(char **lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        free(lines[i]);
    }
    free(lines);
}

// Function to summarize a text
char *summarize_text(char **lines, int num_lines) {
    // Create a string to store the summary
    char *summary = malloc(MAX_CHARS_PER_LINE);
    if (summary == NULL) {
        printf("Error allocating memory for summary");
        exit(1);
    }

    // Loop through the lines and add the first sentence of each line to the summary
    int i = 0;
    char *line;
    while (i < num_lines) {
        line = lines[i];
        int j = 0;
        while (j < strlen(line) && line[j] != '.') {
            j++;
        }
        if (j < strlen(line)) {
            strncat(summary, line, j + 1);
            strcat(summary, " ");
        }
        i++;
    }

    // Return the summary
    return summary;
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user provided a filename
    if (argc < 2) {
        printf("Usage: %s filename", argv[0]);
        exit(1);
    }

    // Read the text from the file
    int num_lines;
    char **lines = read_text_from_file(argv[1], &num_lines);

    // Summarize the text
    char *summary = summarize_text(lines, num_lines);

    // Print the summary
    printf("%s\n", summary);

    // Free the memory allocated for the text and the summary
    free_text(lines, num_lines);
    free(summary);

    return 0;
}