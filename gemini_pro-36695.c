//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t columns;
    size_t rows;
    char **data;
} csv_t;

csv_t *csv_open(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    csv_t *csv = malloc(sizeof(csv_t));
    if (csv == NULL) {
        fclose(fp);
        return NULL;
    }

    csv->columns = 0;
    csv->rows = 0;
    csv->data = NULL;

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, ",");
        while (token) {
            csv->columns++;
            token = strtok(NULL, ",");
        }
    }

    csv->data = malloc(sizeof(char *) * csv->rows);
    for (size_t i = 0; i < csv->rows; i++) {
        csv->data[i] = malloc(sizeof(char) * csv->columns);
    }

    fseek(fp, 0, SEEK_SET);
    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, ",");
        size_t column = 0;
        while (token) {
            strcpy(csv->data[csv->rows][column], token);
            column++;
            token = strtok(NULL, ",");
        }
        csv->rows++;
    }

    fclose(fp);

    return csv;
}

void csv_close(csv_t *csv) {
    for (size_t i = 0; i < csv->rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    csv_t *csv = csv_open(argv[1]);
    if (csv == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < csv->rows; i++) {
        for (size_t j = 0; j < csv->columns; j++) {
            printf("%s,", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_close(csv);

    return EXIT_SUCCESS;
}