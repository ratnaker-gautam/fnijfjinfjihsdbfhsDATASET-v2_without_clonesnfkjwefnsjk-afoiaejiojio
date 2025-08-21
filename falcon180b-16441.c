//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 10000

// Function to read a line from the file
char* read_line(FILE* file) {
    char* line = malloc(MAX_LINE_LENGTH * sizeof(char));
    fgets(line, MAX_LINE_LENGTH, file);
    return line;
}

// Function to count the number of lines in the file
int count_lines(FILE* file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to print the lines of the file
void print_lines(FILE* file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        printf("%s", line);
    }
}

// Main function to read and print the contents of the file
int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    int num_lines = count_lines(file);
    printf("Number of lines: %d\n", num_lines);

    char* line = read_line(file);
    while (line!= NULL) {
        printf("Line: %s", line);
        free(line);
        line = read_line(file);
    }

    fclose(file);
    return 0;
}