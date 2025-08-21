//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define DELIMITER ","

typedef struct {
    char **data;
    int rows;
    int cols;
} CSV;

CSV *csv_open(const char *filename) {
    FILE *fp;
    CSV *csv;
    char line[1024];
    char *token;

    csv = (CSV *)malloc(sizeof(CSV));
    if (csv == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return NULL;
    }

    csv->data = (char **)malloc(MAX_ROWS * sizeof(char *));
    if (csv->data == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        free(csv);
        return NULL;
    }

    csv->rows = 0;
    csv->cols = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: File not found.\n");
        csv_close(csv);
        return NULL;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        csv_parse_line(csv, line);
    }

    fclose(fp);

    return csv;
}

void csv_close(CSV *csv) {
    int i;

    for (i = 0; i < csv->rows; i++) {
        free(csv->data[i]);
    }

    free(csv->data);
    free(csv);
}

void csv_parse_line(CSV *csv, const char *line) {
    char *token;
    int cols = 0;

    if (csv->rows == MAX_ROWS) {
        fprintf(stderr, "Error: Maximum number of rows exceeded.\n");
        return;
    }

    csv->data[csv->rows] = (char *)malloc((strlen(line) + 1) * sizeof(char));
    if (csv->data[csv->rows] == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return;
    }

    strcpy(csv->data[csv->rows], line);

    token = strtok(csv->data[csv->rows], DELIMITER);
    while (token!= NULL) {
        cols++;
        if (cols > csv->cols) {
            csv->cols = cols;
        }
        token = strtok(NULL, DELIMITER);
    }

    csv->rows++;
}

int csv_get_rows(CSV *csv) {
    return csv->rows;
}

int csv_get_cols(CSV *csv) {
    return csv->cols;
}

char **csv_get_data(CSV *csv) {
    return csv->data;
}

int main() {
    CSV *csv;
    int rows, cols;
    char **data;
    int i, j;

    csv = csv_open("example.csv");
    if (csv == NULL) {
        return 1;
    }

    rows = csv_get_rows(csv);
    cols = csv_get_cols(csv);

    data = csv_get_data(csv);

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%s ", data[i][j]);
        }
        printf("\n");
    }

    csv_close(csv);

    return 0;
}