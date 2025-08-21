//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_CELL_SIZE 1024

typedef struct {
    char **data;
    int rows;
    int cols;
} CSV;

CSV *csv_open(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", filename);
        return NULL;
    }

    CSV *csv = (CSV *) malloc(sizeof(CSV));
    csv->data = NULL;
    csv->rows = 0;
    csv->cols = 0;

    char line[MAX_CELL_SIZE];
    while (fgets(line, MAX_CELL_SIZE, fp)!= NULL) {
        if (csv->rows >= MAX_ROWS) {
            fprintf(stderr, "Error: Maximum number of rows exceeded.\n");
            csv_close(csv);
            return NULL;
        }

        char *token = strtok(line, ",");
        while (token!= NULL) {
            if (csv->cols >= MAX_COLS) {
                fprintf(stderr, "Error: Maximum number of columns exceeded.\n");
                csv_close(csv);
                return NULL;
            }

            int len = strlen(token);
            if (len >= MAX_CELL_SIZE) {
                fprintf(stderr, "Error: Cell size exceeded.\n");
                csv_close(csv);
                return NULL;
            }

            csv->data[csv->rows] = (char *) malloc(len + 1);
            strcpy(csv->data[csv->rows], token);
            csv->cols++;

            token = strtok(NULL, ",");
            csv->rows++;
        }
    }

    csv->data = (char **) realloc(csv->data, csv->rows * sizeof(char *));
    fclose(fp);

    return csv;
}

void csv_close(CSV *csv) {
    if (csv == NULL) {
        return;
    }

    for (int i = 0; i < csv->rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

void csv_print(CSV *csv) {
    if (csv == NULL) {
        return;
    }

    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s ", csv->data[i]);
        }
        printf("\n");
    }
}

int main() {
    CSV *csv = csv_open("example.csv");
    if (csv == NULL) {
        return 1;
    }

    csv_print(csv);

    csv_close(csv);

    return 0;
}