//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Delimiter used to separate values in the CSV file
#define DELIMITER ","

// Maximum number of columns in the CSV file
#define MAX_COLUMNS 100

// Structure to represent a row in the CSV file
typedef struct {
    char *values[MAX_COLUMNS];
    int num_columns;
} csv_row;

// Function to read a line from the CSV file
char *read_line(FILE *fp) {
    char *line = NULL;
    size_t len = 0;
    getline(&line, &len, fp);
    return line;
}

// Function to split a line into columns
csv_row split_line(char *line) {
    csv_row row;
    row.num_columns = 0;

    char *value = strtok(line, DELIMITER);
    while (value != NULL) {
        row.values[row.num_columns++] = strdup(value);
        value = strtok(NULL, DELIMITER);
    }

    return row;
}

// Function to print a row
void print_row(csv_row row) {
    for (int i = 0; i < row.num_columns; i++) {
        printf("%s", row.values[i]);
        if (i < row.num_columns - 1) {
            printf(",");
        }
    }
    printf("\n");
}

// Function to read a CSV file
void read_csv(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char *line;
    while ((line = read_line(fp)) != NULL) {
        csv_row row = split_line(line);
        print_row(row);
        free(line);
        for (int i = 0; i < row.num_columns; i++) {
            free(row.values[i]);
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    read_csv(argv[1]);

    return EXIT_SUCCESS;
}