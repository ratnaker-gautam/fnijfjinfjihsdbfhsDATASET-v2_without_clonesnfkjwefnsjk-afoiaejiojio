//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: automated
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

    csv->data = NULL;
    csv->rows = 0;
    csv->cols = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        int len = strlen(line);
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        char *row = strdup(line);
        if (row == NULL) {
            csv_free(csv);
            fclose(fp);
            return NULL;
        }

        csv->data = realloc(csv->data, (csv->rows + 1) * sizeof(char *));
        if (csv->data == NULL) {
            free(row);
            csv_free(csv);
            fclose(fp);
            return NULL;
        }

        csv->data[csv->rows] = row;
        csv->rows++;

        char *token = strtok(line, ",");
        while (token != NULL) {
            csv->cols++;
            token = strtok(NULL, ",");
        }
    }

    fclose(fp);

    return csv;
}

void csv_free(csv_t *csv) {
    if (csv == NULL) {
        return;
    }

    for (int i = 0; i < csv->rows; i++) {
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

    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return EXIT_SUCCESS;
}