//Falcon-180B DATASET v1.0 Category: Educational ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

// Struct to store each line
typedef struct {
    char line[MAX_LINE_LENGTH];
    int length;
} Line;

// Function to read file and store lines in an array of structs
int read_file(const char* filename, Line* lines, int max_num_lines) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return -1;
    }

    int num_lines = 0;
    while (num_lines < max_num_lines && fgets(lines[num_lines].line, MAX_LINE_LENGTH, file)!= NULL) {
        lines[num_lines].length = strlen(lines[num_lines].line);
        num_lines++;
    }

    fclose(file);
    return num_lines;
}

// Function to sort lines by length
void sort_lines(Line* lines, int num_lines) {
    for (int i = 0; i < num_lines - 1; i++) {
        for (int j = i + 1; j < num_lines; j++) {
            if (lines[i].length > lines[j].length) {
                Line temp = lines[i];
                lines[i] = lines[j];
                lines[j] = temp;
            }
        }
    }
}

// Function to print sorted lines
void print_lines(Line* lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        printf("%s (%d characters)\n", lines[i].line, lines[i].length);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <filename> <output_filename>\n", argv[0]);
        return -1;
    }

    Line lines[MAX_NUM_LINES];
    int num_lines = read_file(argv[1], lines, MAX_NUM_LINES);

    if (num_lines <= 0) {
        return -1;
    }

    sort_lines(lines, num_lines);
    print_lines(lines, num_lines);

    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file %s\n", argv[2]);
        return -1;
    }

    for (int i = 0; i < num_lines; i++) {
        fprintf(output_file, "%s\n", lines[i].line);
    }

    fclose(output_file);
    return 0;
}