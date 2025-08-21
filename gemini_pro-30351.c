//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rows;
    int cols;
    char **data;
} csv_t;

csv_t *csv_read(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return NULL;
    }

    int rows = 0;
    int cols = 0;
    char line[1024];

    // Read the first line to get the number of columns
    if (fgets(line, sizeof(line), f)) {
        char *token = strtok(line, ",");
        while (token) {
            cols++;
            token = strtok(NULL, ",");
        }
    }

    // Read the rest of the lines to get the number of rows
    while (fgets(line, sizeof(line), f)) {
        rows++;
    }

    // Allocate memory for the CSV data
    csv_t *csv = malloc(sizeof(csv_t));
    csv->rows = rows;
    csv->cols = cols;
    csv->data = malloc(sizeof(char *) * rows);

    // Read the CSV data
    fseek(f, 0, SEEK_SET);
    for (int i = 0; i < rows; i++) {
        csv->data[i] = malloc(sizeof(char) * 1024);
        fgets(csv->data[i], sizeof(csv->data[i]), f);
    }

    fclose(f);

    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (!csv) {
        return 1;
    }

    // Print the CSV data
    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return 0;
}