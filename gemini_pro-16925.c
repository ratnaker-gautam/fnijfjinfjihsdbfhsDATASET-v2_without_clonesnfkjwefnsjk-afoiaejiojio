//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: beginner-friendly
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
    while (fgets(line, sizeof(line), fp)) {
        // Count the number of columns in the line
        int cols = 0;
        char *p = line;
        while (*p != '\0') {
            if (*p == ',') {
                cols++;
            }
            p++;
        }

        // Allocate memory for the data in the row
        char **data = malloc((cols + 1) * sizeof(char *));
        if (data == NULL) {
            csv_free(csv);
            fclose(fp);
            return NULL;
        }

        // Parse the line and store the data in the row
        char *token;
        p = line;
        int i = 0;
        while (*p != '\0' && i < cols) {
            if (*p == ',') {
                *p = '\0';
                data[i++] = strdup(token);
                token = p + 1;
                p++;
            } else {
                p++;
            }
        }
        data[i++] = strdup(token);
        data[i] = NULL;

        // Add the row to the csv
        csv->data = realloc(csv->data, (csv->rows + 1) * sizeof(char **));
        if (csv->data == NULL) {
            csv_free(csv);
            fclose(fp);
            return NULL;
        }
        csv->data[csv->rows++] = data;
        csv->cols = cols + 1;
    }

    fclose(fp);
    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            free(csv->data[i][j]);
        }
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

void csv_print(csv_t *csv) {
    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s,", csv->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (csv == NULL) {
        printf("Error reading CSV file\n");
        return 1;
    }

    csv_print(csv);
    csv_free(csv);
    return 0;
}