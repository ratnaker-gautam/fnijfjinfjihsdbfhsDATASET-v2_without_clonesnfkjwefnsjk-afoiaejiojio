//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} csv_t;

csv_t *csv_read(char *filename) {
    FILE *fp;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    csv_t *csv = malloc(sizeof(csv_t));
    if (csv == NULL) {
        perror("Error allocating memory for CSV");
        fclose(fp);
        return NULL;
    }

    csv->num_rows = 0;
    csv->num_cols = 0;
    csv->data = NULL;

    while ((read = getline(&line, &len, fp)) != -1) {
        char *row = strdup(line);
        if (row == NULL) {
            perror("Error allocating memory for row");
            fclose(fp);
            csv_free(csv);
            return NULL;
        }

        char *col = strtok(row, ",");
        while (col != NULL) {
            csv->num_cols++;
            col = strtok(NULL, ",");
        }

        csv->num_rows++;
        csv->data = realloc(csv->data, csv->num_rows * sizeof(char *));
        if (csv->data == NULL) {
            perror("Error allocating memory for data");
            fclose(fp);
            csv_free(csv);
            return NULL;
        }

        csv->data[csv->num_rows - 1] = row;
    }

    fclose(fp);
    free(line);

    return csv;
}

void csv_free(csv_t *csv) {
    if (csv == NULL) {
        return;
    }

    for (int i = 0; i < csv->num_rows; i++) {
        free(csv->data[i]);
    }

    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (csv == NULL) {
        return 1;
    }

    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return 0;
}