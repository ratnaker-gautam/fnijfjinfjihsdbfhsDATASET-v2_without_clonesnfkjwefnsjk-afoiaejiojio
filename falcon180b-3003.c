//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_CELL_SIZE 1000

typedef struct {
    char **data;
    int rows;
    int cols;
} csv_t;

csv_t *csv_open(const char *filename) {
    FILE *fp;
    char line[MAX_CELL_SIZE];
    csv_t *csv;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    csv = malloc(sizeof(csv_t));
    csv->data = NULL;
    csv->rows = 0;
    csv->cols = 0;

    while (fgets(line, MAX_CELL_SIZE, fp)!= NULL) {
        csv_parse_line(line, csv);
    }

    fclose(fp);
    return csv;
}

void csv_parse_line(const char *line, csv_t *csv) {
    char *token;
    int i, j;

    token = strtok(line, ",");
    while (token!= NULL) {
        i = csv->rows;
        j = csv->cols;
        csv->data = realloc(csv->data, (i + 1) * sizeof(char *));
        csv->data[i] = malloc((j + 1) * sizeof(char));
        strcpy(csv->data[i], token);
        csv->cols++;
        csv->rows++;
        token = strtok(NULL, ",");
    }
}

void csv_print(const csv_t *csv) {
    int i, j;

    for (i = 0; i < csv->rows; i++) {
        for (j = 0; j < csv->cols; j++) {
            printf("%s\t", csv->data[i][j]);
        }
        printf("\n");
    }
}

void csv_destroy(csv_t *csv) {
    int i;

    for (i = 0; i < csv->rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv;

    csv = csv_open("example.csv");
    if (csv == NULL) {
        return 1;
    }

    csv_print(csv);

    csv_destroy(csv);

    return 0;
}