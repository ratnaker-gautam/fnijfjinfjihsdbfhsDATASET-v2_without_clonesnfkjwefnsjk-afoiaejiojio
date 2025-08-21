//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: satisfied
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

    // Read the first line to get the number of columns
    char *line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, fp);
    if (read == -1) {
        free(csv);
        fclose(fp);
        return NULL;
    }

    csv->cols = 0;
    char *ptr = strtok(line, ",");
    while (ptr != NULL) {
        csv->cols++;
        ptr = strtok(NULL, ",");
    }

    // Allocate memory for the data
    csv->rows = 0;
    csv->data = malloc(sizeof(char *) * csv->cols);
    if (csv->data == NULL) {
        free(csv);
        fclose(fp);
        return NULL;
    }
    for (int i = 0; i < csv->cols; i++) {
        csv->data[i] = malloc(sizeof(char) * 1024);
        if (csv->data[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(csv->data[j]);
            }
            free(csv->data);
            free(csv);
            fclose(fp);
            return NULL;
        }
    }

    // Read the rest of the lines and fill in the data
    while ((read = getline(&line, &len, fp)) != -1) {
        csv->rows++;

        ptr = strtok(line, ",");
        for (int i = 0; i < csv->cols; i++) {
            strcpy(csv->data[i], ptr);
            ptr = strtok(NULL, ",");
        }
    }

    fclose(fp);
    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->cols; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (csv == NULL) {
        printf("Error reading CSV file\n");
        return EXIT_FAILURE;
    }

    // Print the CSV data
    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s", csv->data[j]);
            if (j < csv->cols - 1) {
                printf(",");
            }
        }
        printf("\n");
    }

    csv_free(csv);
    return EXIT_SUCCESS;
}