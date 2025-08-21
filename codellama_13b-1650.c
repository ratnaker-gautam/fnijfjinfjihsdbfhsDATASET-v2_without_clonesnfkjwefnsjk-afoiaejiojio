//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: intelligent
/*
 * Building a CSV Reader in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 10

typedef struct {
    char *data[MAX_COLUMNS];
    int num_columns;
} CSVRow;

CSVRow *read_csv(char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    CSVRow *row = malloc(sizeof(CSVRow));
    if (!row) {
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }

    row->num_columns = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        while (token) {
            if (row->num_columns >= MAX_COLUMNS) {
                perror("Too many columns");
                break;
            }
            row->data[row->num_columns++] = token;
            token = strtok(NULL, ",");
        }
    }

    fclose(file);
    return row;
}

int main() {
    CSVRow *row = read_csv("example.csv");
    if (!row) {
        perror("Failed to read CSV file");
        return 1;
    }

    for (int i = 0; i < row->num_columns; i++) {
        printf("%s\n", row->data[i]);
    }

    free(row);
    return 0;
}