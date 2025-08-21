//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int rows;
    int cols;
} csv_t;

csv_t *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    csv_t *csv = malloc(sizeof(csv_t));
    if (csv == NULL) {
        fclose(fp);
        return NULL;
    }

    char line[1024];
    int rows = 0;
    int cols = 0;
    while (fgets(line, sizeof(line), fp)) {
        rows++;
        char *p = line;
        while (*p != '\n' && *p != '\0') {
            if (*p == ',') {
                cols++;
            }
            p++;
        }
    }

    csv->data = malloc(sizeof(char *) * rows);
    if (csv->data == NULL) {
        free(csv);
        fclose(fp);
        return NULL;
    }

    rewind(fp);
    int row = 0;
    while (fgets(line, sizeof(line), fp)) {
        char *p = line;
        int col = 0;
        csv->data[row] = malloc(sizeof(char *) * cols);
        if (csv->data[row] == NULL) {
            for (int i = 0; i < row; i++) {
                free(csv->data[i]);
            }
            free(csv->data);
            free(csv);
            fclose(fp);
            return NULL;
        }

        while (*p != '\n' && *p != '\0') {
            if (*p == ',') {
                csv->data[row][col] = '\0';
                col++;
            } else {
                csv->data[row][col] = *p;
            }
            p++;
        }

        csv->data[row][col] = '\0';
        row++;
    }

    csv->rows = rows;
    csv->cols = cols;

    fclose(fp);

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
    if (csv == NULL) {
        printf("Error reading CSV file.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return EXIT_SUCCESS;
}