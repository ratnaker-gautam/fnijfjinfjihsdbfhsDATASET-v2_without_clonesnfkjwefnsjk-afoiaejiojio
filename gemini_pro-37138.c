//GEMINI-pro DATASET v1.0 Category: File handling ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a line in the input file
#define MAX_LINE_LENGTH 1024
// Define the maximum number of lines in the input file
#define MAX_LINES 1000

// Create a structure to store the data from each line of the input file
typedef struct {
    char *line;
    int line_number;
    int num_words;
    int num_chars;
} line_data;

// Create an array to store the data from all lines of the input file
line_data lines[MAX_LINES];

// Function to read the input file and store the data in the lines array
int read_input_file(char *filename) {
    // Open the input file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening input file");
        return -1;
    }
    
    // Read each line of the input file
    int line_number = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        
        // Store the line in the lines array
        lines[line_number].line = strdup(line);
        lines[line_number].line_number = line_number;
        
        // Calculate the number of words and characters in the line
        lines[line_number].num_words = 0;
        lines[line_number].num_chars = 0;
        for (int i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                lines[line_number].num_words++;
            }
            else {
                lines[line_number].num_chars++;
            }
        }
        
        // Increment the line number
        line_number++;
    }
    
    // Close the input file
    fclose(file);
    
    // Return the number of lines read
    return line_number;
}

// Main function
int main(int argc, char *argv[]) {
    
    // Check if an input file was provided
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    
    // Read the input file and store the data in the lines array
    int num_lines = read_input_file(argv[1]);
    if (num_lines == -1) {
        return 1;
    }
    
    // Print the data from the lines array
    printf("Line Number | Line | Number of Words | Number of Characters\n");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < num_lines; i++) {
        printf("%d | %s | %d | %d\n", lines[i].line_number, lines[i].line, lines[i].num_words, lines[i].num_chars);
    }
    
    // Free the memory allocated for the lines array
    for (int i = 0; i < num_lines; i++) {
        free(lines[i].line);
    }
    
    return 0;
}