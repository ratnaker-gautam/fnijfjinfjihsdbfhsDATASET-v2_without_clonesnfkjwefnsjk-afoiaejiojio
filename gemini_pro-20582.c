//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int nrows;
    int ncols;
    char **data;
} csv_t;

csv_t *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    int nrows = 0;
    int ncols = 0;
    char **data = NULL;

    while (fgets(line, sizeof(line), fp)) {
        nrows++;

        char *ptr = line;
        while (*ptr != '\0') {
            if (*ptr == ',') {
                ncols++;
            }
            ptr++;
        }
    }

    data = malloc(sizeof(char *) * nrows);
    for (int i = 0; i < nrows; i++) {
        data[i] = malloc(sizeof(char) * ncols);
    }

    rewind(fp);

    int row = 0;
    int col = 0;
    while (fgets(line, sizeof(line), fp)) {
        char *ptr = line;
        while (*ptr != '\0') {
            if (*ptr == ',') {
                data[row][col] = '\0';
                col++;
            } else {
                data[row][col] = *ptr;
            }
            ptr++;
        }
        data[row][col] = '\0';
        row++;
        col = 0;
    }

    fclose(fp);

    csv_t *csv = malloc(sizeof(csv_t));
    csv->nrows = nrows;
    csv->ncols = ncols;
    csv->data = data;

    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->nrows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (csv == NULL) {
        fprintf(stderr, "Error reading CSV file\n");
        return EXIT_FAILURE;
    }

    printf("Number of rows: %d\n", csv->nrows);
    printf("Number of columns: %d\n", csv->ncols);

    for (int i = 0; i < csv->nrows; i++) {
        for (int j = 0; j < csv->ncols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return EXIT_SUCCESS;
}