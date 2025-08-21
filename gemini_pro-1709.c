//GEMINI-pro DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 100

// Structure to store a line of text
typedef struct {
    char *text;
    int length;
} Line;

// Function to read a file into an array of lines
int read_file(const char *filename, Line lines[MAX_NUM_LINES]) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    int num_lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        lines[num_lines].text = strdup(line);
        lines[num_lines].length = strlen(line);
        num_lines++;
    }

    fclose(fp);

    return num_lines;
}

// Function to write an array of lines to a file
int write_file(const char *filename, const Line lines[], int num_lines) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }

    for (int i = 0; i < num_lines; i++) {
        fputs(lines[i].text, fp);
    }

    fclose(fp);

    return 0;
}

// Function to print an array of lines
void print_lines(const Line lines[], int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        printf("%s", lines[i].text);
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return -1;
    }

    // Read the file into an array of lines
    Line lines[MAX_NUM_LINES];
    int num_lines = read_file(argv[1], lines);
    if (num_lines < 0) {
        printf("Error reading file\n");
        return -1;
    }

    // Print the array of lines
    print_lines(lines, num_lines);

    // Write the array of lines to a new file
    int status = write_file("output.txt", lines, num_lines);
    if (status != 0) {
        printf("Error writing file\n");
        return -1;
    }

    // Free the memory allocated for the lines
    for (int i = 0; i < num_lines; i++) {
        free(lines[i].text);
    }

    return 0;
}