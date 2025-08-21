//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: thoughtful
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
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Count the number of rows and columns
    int num_rows = 0;
    int num_cols = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        num_rows++;
        num_cols = 0;
        char *p = line;
        while (*p != '\0') {
            if (*p == ',') {
                num_cols++;
            }
            p++;
        }
        if (*p == '\n') {
            num_cols++;
        }
    }

    // Allocate memory for the CSV data
    csv_t *csv = malloc(sizeof(csv_t));
    if (csv == NULL) {
        fprintf(stderr, "Error allocating memory for CSV data\n");
        fclose(fp);
        return NULL;
    }
    csv->num_rows = num_rows;
    csv->num_cols = num_cols;
    csv->data = malloc(sizeof(char *) * num_rows);
    if (csv->data == NULL) {
        fprintf(stderr, "Error allocating memory for CSV data\n");
        free(csv);
        fclose(fp);
        return NULL;
    }

    // Read the CSV data
    fseek(fp, 0, SEEK_SET);
    for (int i = 0; i < num_rows; i++) {
        csv->data[i] = malloc(sizeof(char) * 1024);
        if (csv->data[i] == NULL) {
            fprintf(stderr, "Error allocating memory for CSV data\n");
            for (int j = 0; j < i; j++) {
                free(csv->data[j]);
            }
            free(csv->data);
            free(csv);
            fclose(fp);
            return NULL;
        }
        fgets(csv->data[i], sizeof(char) * 1024, fp);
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
        return EXIT_FAILURE;
    }

    // Print the CSV data
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return EXIT_SUCCESS;
}