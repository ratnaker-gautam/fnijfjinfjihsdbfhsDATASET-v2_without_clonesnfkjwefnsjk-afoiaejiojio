//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int num_rows;
    int num_cols;
    char **data;
} csv_t;

csv_t *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    int num_rows = 0;
    int num_cols = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *ptr = line;
        while (*ptr != '\0') {
            if (*ptr == ',') {
                num_cols++;
            }
            ptr++;
        }
        num_rows++;
    }

    csv_t *csv = malloc(sizeof(csv_t));
    csv->num_rows = num_rows;
    csv->num_cols = num_cols;
    csv->data = malloc(sizeof(char *) * num_rows);

    rewind(fp);

    int row = 0;
    int col = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *ptr = line;
        csv->data[row] = malloc(sizeof(char) * strlen(line));
        while (*ptr != '\0') {
            if (*ptr == ',') {
                csv->data[row][col] = '\0';
                col++;
            } else {
                csv->data[row][col] = *ptr;
            }
            ptr++;
        }
        csv->data[row][col] = '\0';
        row++;
        col = 0;
    }

    fclose(fp);

    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (csv == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return EXIT_SUCCESS;
}