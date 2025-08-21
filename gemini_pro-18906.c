//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} csv_t;

csv_t *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    int num_rows = 0;
    int num_cols = 0;
    while (fgets(line, sizeof(line), fp)) {
        num_rows++;
        char *p = strtok(line, ",");
        while (p != NULL) {
            num_cols++;
            p = strtok(NULL, ",");
        }
    }

    csv_t *csv = malloc(sizeof(csv_t));
    csv->data = malloc(sizeof(char *) * num_rows);
    for (int i = 0; i < num_rows; i++) {
        csv->data[i] = malloc(sizeof(char) * num_cols);
    }

    fseek(fp, 0, SEEK_SET);
    int row = 0;
    int col = 0;
    while (fgets(line, sizeof(line), fp)) {
        char *p = strtok(line, ",");
        while (p != NULL) {
            strcpy(csv->data[row][col], p);
            col++;
            p = strtok(NULL, ",");
        }
        row++;
        col = 0;
    }

    fclose(fp);

    csv->num_rows = num_rows;
    csv->num_cols = num_cols;

    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    csv_t *csv = csv_read(argv[1]);
    if (csv == NULL) {
        fprintf(stderr, "Error reading CSV file\n");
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