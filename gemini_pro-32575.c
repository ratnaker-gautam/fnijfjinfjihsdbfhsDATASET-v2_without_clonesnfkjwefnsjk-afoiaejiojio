//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: happy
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

    char *line = NULL;
    size_t line_len = 0;
    while (getline(&line, &line_len, fp) != -1) {
        csv->rows++;

        char *data = strtok(line, ",");
        while (data != NULL) {
            csv->cols++;
            csv->data = realloc(csv->data, csv->rows * csv->cols * sizeof(char *));
            if (csv->data == NULL) {
                fclose(fp);
                free(line);
                return NULL;
            }
            csv->data[csv->rows * csv->cols - csv->cols + csv->cols - 1] = strdup(data);
            data = strtok(NULL, ",");
        }
    }

    free(line);
    fclose(fp);

    return csv;
}

void csv_free(csv_t *csv) {
    if (csv == NULL) {
        return;
    }

    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            free(csv->data[i * csv->cols + j]);
        }
    }

    free(csv->data);
    free(csv);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    csv_t *csv = csv_read(argv[1]);
    if (csv == NULL) {
        printf("Error: failed to read CSV file.\n");
        return 1;
    }

    printf("CSV file '%s' has %d rows and %d columns.\n", argv[1], csv->rows, csv->cols);

    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s,", csv->data[i * csv->cols + j]);
        }
        printf("\n");
    }

    csv_free(csv);

    return 0;
}