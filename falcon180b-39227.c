//Falcon-180B DATASET v1.0 Category: File handling ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_LINES 1000

// Function to read a line from a file
char* read_line(FILE* file) {
    char* line = malloc(MAX_LINE_LENGTH * sizeof(char));
    fgets(line, MAX_LINE_LENGTH, file);
    return line;
}

// Function to count the number of lines in a file
int count_lines(FILE* file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to write lines to a file
void write_lines(FILE* file, char** lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        fprintf(file, "%s", lines[i]);
    }
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    int num_lines = count_lines(input_file);
    char** lines = malloc(num_lines * sizeof(char*));
    for (int i = 0; i < num_lines; i++) {
        lines[i] = read_line(input_file);
    }

    for (int i = 0; i < num_lines; i++) {
        char* reversed_line = malloc(MAX_LINE_LENGTH * sizeof(char));
        int j = strlen(lines[i]) - 1;
        for (int k = 0; k < strlen(lines[i]); k++) {
            reversed_line[k] = lines[i][j - k];
        }
        lines[i] = reversed_line;
    }

    write_lines(output_file, lines, num_lines);

    fclose(input_file);
    fclose(output_file);

    printf("Successfully reversed lines in input file and saved to output file.\n");
    return 0;
}