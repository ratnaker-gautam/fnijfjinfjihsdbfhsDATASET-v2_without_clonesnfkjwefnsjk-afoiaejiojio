//Falcon-180B DATASET v1.0 Category: File handling ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

// Function to read a file into a buffer
void read_file(FILE *file, char *buffer) {
    char line[MAX_LINE_LENGTH];
    int length = 0;

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Append the line to the buffer
        strcat(buffer, line);
        // Update the length of the buffer
        length += strlen(line);
    }

    // Add a null terminator to the end of the buffer
    buffer[length] = '\0';
}

// Function to write a buffer to a file
void write_file(FILE *file, char *buffer) {
    fprintf(file, "%s", buffer);
}

// Function to reverse the lines in a buffer
void reverse_lines(char *buffer) {
    char reversed_buffer[MAX_LINE_LENGTH];
    char *start = buffer;
    char *end = buffer + strlen(buffer);

    // Reverse the lines in the buffer
    while (start < end) {
        char *newline = strchr(start, '\n');
        if (newline == NULL) {
            newline = end;
        }
        strncpy(reversed_buffer, start, newline - start);
        reversed_buffer[newline - start] = '\0';
        start = newline + 1;
        fprintf(stdout, "%s", reversed_buffer);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    // Open the input file
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", argv[1]);
        return 1;
    }

    // Read the contents of the input file into a buffer
    char buffer[MAX_FILE_NAME_LENGTH];
    read_file(input_file, buffer);

    // Reverse the lines in the buffer
    reverse_lines(buffer);

    // Open the output file
    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", argv[2]);
        return 1;
    }

    // Write the reversed buffer to the output file
    write_file(output_file, buffer);

    // Close the files
    fclose(input_file);
    fclose(output_file);

    return 0;
}