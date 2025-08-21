//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to read a line from the CSV file and store it in a buffer
void read_line(FILE *file, char *buffer, int max_length) {
    char c;
    int i = 0;
    while ((c = fgetc(file))!= EOF && i < max_length - 1) {
        if (c == '\n') {
            buffer[i] = '\0';
            break;
        } else {
            buffer[i++] = c;
        }
    }
    if (i == max_length - 1) {
        buffer[i] = '\0';
        fprintf(stderr, "Warning: Line truncated.\n");
    }
}

// Function to parse a line of CSV data into an array of strings
int parse_line(char *line, char **data) {
    int num_fields = 0;
    char *token = strtok(line, ",");
    while (token!= NULL) {
        data[num_fields++] = token;
        token = strtok(NULL, ",");
    }
    return num_fields;
}

// Function to read a CSV file and print its contents
void read_csv_file(char *filename) {
    FILE *file;
    char buffer[MAX_LINE_LENGTH];
    char *data[MAX_LINE_LENGTH / 2]; // Assume each field is at most half the line length
    int num_fields;

    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", filename);
        exit(1);
    }

    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        read_line(file, buffer, MAX_LINE_LENGTH);
        num_fields = parse_line(buffer, data);
        for (int i = 0; i < num_fields; i++) {
            printf("%s\t", data[i]);
        }
        printf("\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Error: Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_csv_file(argv[1]);

    return 0;
}