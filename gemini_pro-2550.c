//GEMINI-pro DATASET v1.0 Category: File handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100

int read_file(char *filename, char *lines[MAX_LINES], int *num_lines);
int write_file(char *filename, char *lines[], int num_lines);

int main() {
    char *filename = "test.txt";
    char *lines[MAX_LINES];
    int num_lines;

    // Read the file
    if (read_file(filename, lines, &num_lines) != 0) {
        return 1;
    }

    // Process the lines
    // ...

    // Write the file
    if (write_file(filename, lines, num_lines) != 0) {
        return 1;
    }

    return 0;
}

int read_file(char *filename, char *lines[MAX_LINES], int *num_lines) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    *num_lines = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        lines[*num_lines] = strdup(line);
        (*num_lines)++;
    }

    fclose(fp);

    return 0;
}

int write_file(char *filename, char *lines[], int num_lines) {
    FILE *fp;

    fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }

    for (int i = 0; i < num_lines; i++) {
        fprintf(fp, "%s", lines[i]);
    }

    fclose(fp);

    return 0;
}