//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

typedef struct {
    char **data;
    int rows;
    int cols;
} csv_t;

csv_t *csv_open(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: unable to open file '%s'\n", filename);
        return NULL;
    }

    csv_t *csv = (csv_t *) malloc(sizeof(csv_t));
    if (csv == NULL) {
        fprintf(stderr, "Error: unable to allocate memory for CSV structure\n");
        fclose(fp);
        return NULL;
    }

    csv->data = NULL;
    csv->rows = 0;
    csv->cols = 0;

    char line[BUFFER_SIZE];
    while (fgets(line, BUFFER_SIZE, fp)!= NULL) {
        char *token = strtok(line, ",");
        int cols = 0;
        while (token!= NULL) {
            cols++;
            token = strtok(NULL, ",");
        }
        if (cols > csv->cols) {
            csv->cols = cols;
        }
        csv->rows++;
    }

    csv->data = (char **) malloc(csv->rows * sizeof(char *));
    if (csv->data == NULL) {
        fprintf(stderr, "Error: unable to allocate memory for CSV data\n");
        free(csv);
        fclose(fp);
        return NULL;
    }

    rewind(fp);
    return csv;
}

void csv_close(csv_t *csv) {
    if (csv == NULL) {
        return;
    }

    for (int i = 0; i < csv->rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

void csv_print(const csv_t *csv) {
    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s ", csv->data[i]);
        }
        printf("\n");
    }
}

int main() {
    csv_t *csv = csv_open("example.csv");
    if (csv == NULL) {
        return 1;
    }

    csv_print(csv);

    csv_close(csv);

    return 0;
}